#pragma once

#include <string>
#include <vector>

#include <eopdata.h>

class eop_downloader {
public:
    eop_downloader() = default;

    /**
     * @brief Download the latest EOP 14 C04 data series
     * @param local_path Path where to save the downloaded file
     * @return true if download successful, false otherwise
     */
    bool download_EOP_14_C04(const std::string& local_path = "EOP_14_C04_IAU2000A.txt");
    
    /**
     * @brief Get the last error message
     * @return Last error description
     */
    std::string get_last_error() const { return last_error_; }
    
    /**
     * @brief Get size of last downloaded file in bytes
     * @return Size in bytes
     */
    size_t get_downloaded_size() const { return downloaded_size_; }
    
    /**
     * @brief Parse downloaded EOP 14 C04 data file
     * @param file_path Path to the data file
     * @return Vector of parsed EOP data points
     */
    static std::vector<EOPData> parse_EOP_14_C04(const std::string& file_path);
    
    /**
     * @brief Validate parsed EOP data
     * @param data Data to validate
     * @return true if data appears valid
     */
    static bool validate_data(const std::vector<EOPData>& data);
    
    /**
     * @brief Check if a local EOP data file exists
     * @param path Path to check
     * @return true if file exists and is readable
     */
    static bool data_file_exists(const std::string& path);

private:
    std::string last_error_;
    size_t downloaded_size_ = 0;
};
