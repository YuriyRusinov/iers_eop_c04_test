#pragma once

#include <string>
#include <vector>
#include <variant>

#include "eopdbresult.h"

#include "eopdatabase.h"

class EOPPgDatabase : public EOPDatabase {
public:
    EOPPgDatabase();
    EOPPgDatabase( const EOPPgDatabase& ) = delete;
    EOPPgDatabase& operator=( const EOPPgDatabase& ) = delete;
    virtual ~EOPPgDatabase();

    virtual bool connect( string _ipServer = string(),
                          string _database = string(),
                          string _user = string(),
                          string _password = string(), 
                          int _port = 5432,
                          bool reconnect = false ) const override;

    virtual bool connect( bool reconnect = false ) const override;
    virtual void disconnect( bool reconnect = false ) const override;
    virtual bool connected() const override;

    virtual DbResult * execute( const char* query ) const override;
    virtual DbResult * execSQL( const char * sql, ...) const override;

    virtual DbResult * execPrepared(
                                    const char* stmtName, 
                                    int nParams, 
                                    const char * const * paramValues, 
                                    const int * paramLengths, 
                                    const int * paramFormats, 
                                    int resultFormat
                                   ) const override;


    virtual DbResult * execParams(
                                    const char* command, 
                                    int nParams, 
                                    const int * paramTypes, 
                                    const char * const * paramValues, 
                                    const int * paramLengths, 
                                    const int * paramFormats, 
                                    int resultFormat
                                   ) const override;
    virtual string   escapeAsciiString(const char * fromString) const override;
    virtual string   escapeBinaryString(const unsigned char * fromString) const override;

    virtual bool begin() const override;
    virtual bool commit() const override;
    virtual bool rollback() const override;

private:
    mutable pqxx::connection* _dbConnection;
    mutable pqxx::work* _dbWork;
    int* const _prepCounter;
};
