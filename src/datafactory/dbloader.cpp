#include <eopdata.h>
#include <eopdatabase.h>
#include <eopdbresult.h>
#include "dbloader.h"

EOPDbLoader::EOPDbLoader(std::shared_ptr<EOPDatabase> dbEop)
    : m_dbEop( dbEop ) {}

int EOPDbLoader::loadEOPSeries( std::vector<EOPData>& eopC04 )
{
    std::string sql = "select * from selectEOP();";
    std::shared_ptr< DbResult > dbRes = m_dbEop->execute( sql );
    int n = dbRes->getRowCount();
    eopC04.clear();
    for(int i=0; i<n; i++) {
        EOPData w (dbRes->getCellAsInt(i, 0),
                   dbRes->getCellAsDouble(i, 2),
                   dbRes->getCellAsDouble(i, 3),
                   dbRes->getCellAsDouble(i, 4),
                   dbRes->getCellAsDouble(i, 5),
                   dbRes->getCellAsDouble(i, 6),
                   dbRes->getCellAsDouble(i, 7),
                   dbRes->getCellAsDouble(i, 8),
                   dbRes->getCellAsDouble(i, 9),
                   dbRes->getCellAsDouble(i, 10),
                   dbRes->getCellAsDouble(i, 11),
                   dbRes->getCellAsDouble(i, 12),
                   dbRes->getCellAsDouble(i, 13),
                   dbRes->getCellAsDouble(i, 14)
                );
        eopC04.push_back(w);
    }
    return 0;
}
