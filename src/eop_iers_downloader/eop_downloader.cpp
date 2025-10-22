#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
#include <curl/curl.h>

#include "eop_downloader.hpp"

// Custom deleter for CURL handle
struct CurlDeleter {
    void operator()(CURL* curl) const {
        if (curl) {
            curl_easy_cleanup(curl);
        }
    }
};

using CurlHandle = std::unique_ptr<CURL, CurlDeleter>;

// Memory buffer for storing downloaded data
struct MemoryBuffer {
    std::vector<char> data;
};

// Write callback function - MUST BE INCLUDED
static size_t write_callback(char* ptr, size_t size, size_t nmemb, void* userdata) {
    MemoryBuffer* buffer = static_cast<MemoryBuffer*>(userdata);
    size_t total_size = size * nmemb;
    
    // Append the data to our buffer
    buffer->data.insert(buffer->data.end(), ptr, ptr + total_size);
    return total_size;
}

bool eop_downloader::download_EOP_14_C04(const std::string& local_path)
{
    // RAII handle - automatically cleans up
    CurlHandle curl(curl_easy_init());
    if (!curl) {
        last_error_ = "Failed to initialize CURL";
        return false;
    }

    MemoryBuffer buffer;
    const std::string url = "https://datacenter.iers.org/data/latestVersion/EOP_14_C04_IAU2000A_one_file_1962-now.txt";

    // Configure CURL options
    curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, write_callback);  // WRITE CALLBACK
    curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &buffer);             // BUFFER DATA
    curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, "IERS_downloader/1.0");
    curl_easy_setopt(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl.get(), CURLOPT_SSL_VERIFYPEER, 0L);  // For simplicity
    curl_easy_setopt(curl.get(), CURLOPT_SSL_VERIFYHOST, 0L);

    std::cout << "Downloading from: " << url << std::endl;

    // Perform download
    CURLcode res = curl_easy_perform(curl.get());
    if (res != CURLE_OK) {
        last_error_ = "CURL Error: " + std::string(curl_easy_strerror(res));
        return false;
    }

    // Save the downloaded data to file
    downloaded_size_ = buffer.data.size();
    
    std::ofstream file(local_path, std::ios::binary);
    if (!file.is_open()) {
        last_error_ = "Cannot open file for writing: " + local_path;
        return false;
    }
    
    file.write(buffer.data.data(), buffer.data.size());
    if (!file.good()) {
        last_error_ = "Failed to write data to file: " + local_path;
        return false;
    }
    
    file.close();

    std::cout << "Download successful: " << downloaded_size_ << " bytes" << std::endl;
    return true;
}

std::vector<EOPData> eop_downloader::parse_EOP_14_C04(const std::string& file_path) {
    std::ifstream fC04( file_path.c_str() );
    std::string fstr;
    for (int i=0; i<14; i++) {
        std::getline( fC04, fstr );
    }
    std::getline( fC04, fstr );
    std::vector< EOPData > eop_iers_c04;
    for(int i=0; !fC04.eof(); i++) {
        std::stringstream eopStr(fstr);
        EOPData eop;
        eopStr >> eop;
        eop_iers_c04.push_back( eop );
        std::getline( fC04, fstr );
    }
    return eop_iers_c04;
}

bool eop_downloader::validate_data(const std::vector<EOPData>& data) {
    if( data.empty() ) {
        std::cerr << "Validation failed: No EOP data records found" << std::endl;
        return false;
    }
    std::cout << "Validating " << data.size() << " EOP records..." << std::endl;

    // Statistical counters
    size_t valid_records = 0;
    size_t questionable_records = 0;
    
    // Range checks for each record
    for (size_t i = 0; i < data.size(); ++i) {
        const auto& record = data[i];
        bool record_valid = true;
        bool record_questionable = false;

        // Critical checks - if any fail, the entire dataset is invalid
        if (record.date_utc.year < 1962 || record.date_utc.year > 2100) {
            std::cerr << "CRITICAL: Invalid year " << record.date_utc.year << " at record " << i + 1 << std::endl;
            return false;
        }
        
        if (record.mjd < 37665.0) {
            std::cerr << "CRITICAL: MJD before EOP C04 start date at record " << i + 1 << std::endl;
            return false;
        }

        // Warning checks - questionable but not necessarily invalid
        if (std::abs(record.x_pole) > 0.8 || std::abs(record.y_pole) > 0.8) {
            std::cerr << "WARNING: Large pole coordinate at record " << i + 1 
                      << " (x=" << record.x_pole << ", y=" << record.y_pole << ")" << std::endl;
            record_questionable = true;
        }
        
        if (std::abs(record.ut1_utc) > 0.9) {
            std::cerr << "WARNING: Large UT1-UTC value at record " << i + 1 
                      << " (value=" << record.ut1_utc << "s)" << std::endl;
            record_questionable = true;
        }

        if (record_valid) {
            valid_records++;
            if (record_questionable) {
                questionable_records++;
            }
        }
    }

    // Temporal consistency check
    for (size_t i = 1; i < data.size(); ++i) {
        double day_gap = data[i].mjd - data[i-1].mjd;
        if (day_gap <= 0.0) {
            std::cerr << "CRITICAL: Non-increasing MJD sequence at record " << i + 1 << std::endl;
            return false;
        }
        
        // Check for data gaps (more than 2 days between records)
        if (day_gap > 2.0) {
            std::cerr << "WARNING: Data gap of " << day_gap << " days between records " 
                      << i << " and " << i + 1 << std::endl;
        }
    }

    // Final assessment
    double valid_percentage = (static_cast<double>(valid_records) / data.size()) * 100.0;
    double questionable_percentage = (static_cast<double>(questionable_records) / data.size()) * 100.0;
    
    std::cout << "Validation summary:" << std::endl;
    std::cout << "  Total records: " << data.size() << std::endl;
    std::cout << "  Valid records: " << valid_records << " (" << valid_percentage << "%)" << std::endl;
    std::cout << "  Questionable records: " << questionable_records << " (" << questionable_percentage << "%)" << std::endl;
    std::cout << "  Time span: " << data.back().mjd - data[0].mjd << " days" << std::endl;

    // Consider dataset valid if at least 95% of records pass basic checks
    if (valid_percentage >= 95.0) {
        std::cout << "VALIDATION PASSED: Dataset meets quality standards" << std::endl;
        return true;
    } else {
        std::cerr << "VALIDATION FAILED: Too many invalid records (" << valid_percentage << "% valid)" << std::endl;
        return false;
    }
}
