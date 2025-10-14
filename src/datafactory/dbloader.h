#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

class EOPData;
class EOPDatabase;

class EOPDbLoader {
public:
    explicit EOPDbLoader(std::shared_ptr<EOPDatabase> dbEop);
    //
    // read EOP (IERS) C04 from database
    //
    int loadEOPSeries( std::vector<EOPData>& eopC04 );

private:
    std::shared_ptr< EOPDatabase > m_dbEop;
};
