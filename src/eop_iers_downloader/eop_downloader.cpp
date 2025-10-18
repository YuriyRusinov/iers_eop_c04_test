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
