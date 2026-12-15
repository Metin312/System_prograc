#include "Database.hpp"

Database::Database(const std::string& connectionString)
    : conn(connectionString)
{
}

bool Database::isConnected() const
{
    return conn.is_open();
}
