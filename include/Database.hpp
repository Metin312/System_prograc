#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>

class Database {
private:
    pqxx::connection conn;

public:
    Database(const std::string& connectionString);
    bool isConnected() const;
};

#endif
