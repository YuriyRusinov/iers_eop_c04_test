#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <eopdata.h>
#include "dbwriter.h"
#include <eopdatabase.h>
#include <eopdbresult.h>

EOPDbWriter::EOPDbWriter( std::shared_ptr< EOPDatabase > _db )
    : m_db(_db)
{

}

int EOPDbWriter::writeEOPSeries(std::vector<EOPData>& eopC04 ) {
    int res = 0;
    size_t n = eopC04.size();
    std::cout << std::endl;
    for(unsigned int i=0; i<n; i++) {
        int wRes = writeEOPDb(eopC04[i]);
        std::cout << "Insert EOP to database, iteration " << std::setw(5) << i+1 << " of " << std::setw(5) << n << '\r';
        if( wRes < 0 )
            std::cerr << "Error insert, code = " << wRes << " iteration " << i+1 << std::endl;
    }
    std::cout << std::endl;

    return res;
}

int EOPDbWriter::writeEOPDb( EOPData& eop ) {
    std::stringstream sqlStr;
    sqlStr << "select insertEOP2000(\'" << eop.date_utc.year << '-' << std::setw(2) << std::setfill('0') << eop.date_utc.month << '-' << std::setw(2) << std::setfill('0') << eop.date_utc.day << "\'::date,"
        << eop.mjd << ',' << eop.x_pole << ',' << eop.y_pole << ',' << std::fixed << std::setprecision(8) << eop.ut1_utc << ',' << std::setprecision(8) << eop.lod << ',' 
        << eop.dX_iau2000a << ',' << eop.dY_iau2000a << ',';
    if(eop.err_x_pole.has_value())
        sqlStr << std::fixed << std::setprecision(6) << eop.err_x_pole.value() << ',';
    else
        sqlStr << std::string("NULL") << ',';

    if(eop.err_y_pole.has_value())
        sqlStr << std::fixed << std::setprecision(6)<< eop.err_y_pole.value() << ',';
    else
        sqlStr << std::string("NULL") << ',';

    if(eop.err_ut1_utc.has_value())
        sqlStr << std::fixed << std::setprecision(7) << eop.err_ut1_utc.value() << ',';
    else
        sqlStr << std::string("NULL") << ',';

    if(eop.err_lod.has_value())
        sqlStr << std::fixed << std::setprecision(7) << ( eop.err_lod.value() ) << ',';
    else
        sqlStr << std::string("NULL") << ',';

    if( eop.err_dX.has_value() )
        sqlStr << std::fixed << std::setprecision(6) << ( eop.err_dX.value() ) << ',';
    else
        sqlStr << std::string("NULL") << ',';

    if( eop.err_dY.has_value() )
        sqlStr << std::fixed << std::setprecision(6) << eop.err_dY.value();
    else
        sqlStr << std::string("NULL");
    sqlStr << ");";
    int res=0;
    std::shared_ptr< DbResult > dbRes = m_db->execute( sqlStr.str() );
    if( dbRes->getRowCount() != 1 ) {
        std::cerr << __FUNCTION__ << " Cannot execute query " << sqlStr.str() << std::endl;
        return -1;
    }
    int id_eop = dbRes->getCellAsInt(0, 0);
    eop.id = id_eop;
    dbRes.reset();
    return 0;
}
