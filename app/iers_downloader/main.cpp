#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/filesystem.hpp>

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <memory>

#include <eop_downloader.hpp>

int main(int argc, char* argv[])
{
    std::cout << "Download time series EOP (IERS) C04 from official site. Usage:" << argv[0] << std::endl;
    std::cout << argc << std::endl;
    std::string c04_fileName = "./EOP_14_C04_IAU2000A_one_file_1962-now.txt";
    if( argc < 2 ) {
        std::cout << "Input local filename for download (" << c04_fileName << ")" << std::endl;
        std::string fstr;
        std::getline(std::cin, fstr);
        if(!fstr.empty())
            c04_fileName = fstr;
        std::cout << c04_fileName << std::endl;
    }
    else
        c04_fileName = argv[1];
    std::unique_ptr<eop_downloader> pEOPd = std::make_unique<eop_downloader>();
    bool isDownloaded = pEOPd->download_EOP_14_C04( c04_fileName );
    std::cout << (isDownloaded ? "C04 was downloaded" : "C04 was not downloaded") << std::endl;
    if(!isDownloaded)
        std::cerr << "Error is " << pEOPd->get_last_error() << std::endl;
    return 0;
}
