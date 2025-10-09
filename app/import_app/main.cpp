#include <iostream>
#include <fstream>
#include <string>
#include <memory>

#include <pqxx/pqxx>
#include <eopdatabase.h>
#include <eoppgdatabase.h>

int main (int argc, char * argv[])
{
    if( argc < 2 ) {
        std::cerr << " Usage " << argv[0] << " <connection config file>" << std::endl;
        return 1;
    }
    std::string connection_string;
    std::ifstream config_file(argv[1]);
    if( config_file.is_open() ) {
        std::getline(config_file, connection_string); // Read the connection string
        config_file.close();
    } else {
        std::cerr << "Error: Unable to open config file " << argv[1] << std::endl;
        return 1;
    }
    std::cout << "connection string " << connection_string << std::endl;
    std::shared_ptr<EOPDatabase> db ( new EOPPgDatabase() );
    if( db->connectStr( connection_string ) ) {
        std::cout << "DB connection is OK" << std::endl;
    }
    else {
        std::cerr << "DB connection is not OK" << std::endl;
    }
    std::cout << "Libpqxx test application " << argv[0] << std::endl;
    return 0;
}
