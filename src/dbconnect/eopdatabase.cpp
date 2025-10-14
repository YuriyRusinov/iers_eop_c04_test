#include <iostream>
#include "eopdatabase.h"

EOPDatabase::EOPDatabase() :
    m_ipServer( std::string("localhost") ),
    m_port( 5432 ),
    m_database( std::string("template1") ),
    m_user( std::string("postgres") ),
    m_password( std::string() )
{

}

EOPDatabase::~EOPDatabase() {
    std::cout << __PRETTY_FUNCTION__ << std::endl;
}

std::shared_ptr< DbResult > EOPDatabase::execute( const string & query) const {
    return execute( query.c_str() );
}
