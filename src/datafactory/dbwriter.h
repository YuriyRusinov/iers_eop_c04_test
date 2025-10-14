#pragma once

#include <memory>
#include <vector>

class EOPData;
class EOPDatabase;

class EOPDbWriter {
public:
    explicit EOPDbWriter( std::shared_ptr< EOPDatabase > _db );
    //
    // write EOP (IERS) C04 into database
    // result id in vector;
    //
    int writeEOPSeries(std::vector<EOPData>& eopC04 );

private:
    std::shared_ptr< EOPDatabase > m_db;
    int writeEOPDb( EOPData& eop );

};
