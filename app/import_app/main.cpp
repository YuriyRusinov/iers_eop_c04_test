#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <memory>

#include <pqxx/pqxx>
#include <eopdatabase.h>
#include <eoppgdatabase.h>
#include <eopdata.h>
#include <dbwriter.h>
#include <dbloader.h>

int main (int argc, char * argv[])
{
    if( argc < 3 ) {
        std::cerr << " Usage " << argv[0] << " <connection config file>" << " EOP (IERS) C04 input file "<< std::endl;
        return 0;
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
        return 1;
    }
    std::cout << "Libpqxx test application " << argv[0] << std::endl;
    std::ifstream fC04( argv[2] );
    if( !fC04.is_open() ) {
        std::cerr << " Cannot find EOP file " << argv[2] << std::endl;
        return 1;
    }
    std::string fstr;
    for (int i=0; i<14; i++) {
        std::getline( fC04, fstr );
    }
    std::ofstream fC04D( "eop_iers_c04.txt" );
    std::getline( fC04, fstr );
    std::vector< EOPData > eop_iers_c04;
    for(int i=0; !fC04.eof(); i++) {
        std::stringstream eopStr(fstr);
        EOPData eop;
        eopStr >> eop;
        fC04D << eop << std::endl;
        eop_iers_c04.push_back( eop );
        std::getline( fC04, fstr );
    }
    std::shared_ptr<EOPDbWriter> dbW = std::make_shared<EOPDbWriter>(db);
    dbW->writeEOPSeries( eop_iers_c04 );
    std::shared_ptr<EOPDbLoader> dbL = std::make_shared<EOPDbLoader>(db);
    std::vector< EOPData > eop_iers_c04_db;
    dbL->loadEOPSeries( eop_iers_c04_db );
    std::ofstream fC04DB( "eop_iers_c04_db.txt" );
    for(int i=0; i<eop_iers_c04_db.size(); i++)
        fC04DB << eop_iers_c04_db[i] << std::endl;
    return 0;
}
