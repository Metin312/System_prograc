#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include "Database.hpp"

using namespace std;

string getEnv(const char* name)
{
    const char* value = getenv(name);

    if (value == nullptr || *value == '\0') {
        throw runtime_error(
            string("Missing environment variable: ") + name
        );
    }

    return string(value);
}

string escapeValue(const string& value)
{
    string result = "'";

    for (char ch : value) {
        if (ch == '\'' || ch == '\\') {
            result += '\\';
        }

        result += ch;
    }

    result += "'";
    return result;
}

int main()
{
    try {
        string host = getEnv("DB_HOST");
        string user = getEnv("POSTGRES_USER");
        string password = getEnv("POSTGRES_PASSWORD");
        string dbname = getEnv("POSTGRES_DB");

        string connectionString =
            "host=" + escapeValue(host) +
            " port=5432" +
            " user=" + escapeValue(user) +
            " password=" + escapeValue(password) +
            " dbname=" + escapeValue(dbname) +
            " connect_timeout=5";

        Database db(connectionString);

        if (!db.isConnected()) {
            throw runtime_error("Database connection failed.");
        }

       
        cout << "  Student Information System  " << endl;
       

      
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
