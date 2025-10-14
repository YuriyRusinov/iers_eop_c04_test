#pragma once

#include <map>
#include <memory>
#include <string>

class EOPDatabase;

class eopDbLoader {
public:
    explicit eopDbLoader(std::shared_ptr<EOPDatabase> dbEop);

private:
    std::shared_ptr< EOPDatabase > m_dbEop;
};
