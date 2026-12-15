#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>
#include <vector>
#include "Student.hpp"

using std::string;
using std::vector;

class Database {
private:
    pqxx::connection conn;

public:
    Database(const string& connectionString);

    bool isConnected() const;

    void addStudent(const Student& student);

    vector<Student> listStudents();

    bool updateStudent(int id, const string& field,
                       const string& value);

    bool deleteStudent(int id);
};

#endif
