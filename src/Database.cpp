#include "Database.hpp"
#include <stdexcept>

using namespace std;

Database::Database(const string& connectionString)
    : conn(connectionString)
{
}

bool Database::isConnected() const
{
    return conn.is_open();
}

void Database::addStudent(const Student& student)
{
    pqxx::work txn(conn);

    txn.exec_params(
        "INSERT INTO stu "
        "(id, stu_name, stu_surname, stu_department, stu_email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.getId(),
        student.getName(),
        student.getSurname(),
        student.getDepartment(),
        student.getEmail()
    );

    txn.commit();
}

vector<Student> Database::listStudents()
{
    pqxx::work txn(conn);

    pqxx::result result = txn.exec(
        "SELECT id, stu_name, stu_surname, "
        "stu_department, stu_email FROM stu ORDER BY id"
    );

    vector<Student> students;

    for (const auto& row : result) {
        students.emplace_back(
            row["id"].as<int>(),
            row["stu_name"].as<string>(),
            row["stu_surname"].as<string>(),
            row["stu_department"].as<string>(),
            row["stu_email"].as<string>()
        );
    }

    txn.commit();

    return students;
}

bool Database::updateStudent(int id, const string& field,
                             const string& value)
{
    string column;

    if (field == "name")
        column = "stu_name";
    else if (field == "surname")
        column = "stu_surname";
    else if (field == "dept")
        column = "stu_department";
    else if (field == "email")
        column = "stu_email";
    else
        throw invalid_argument("Invalid update field.");

    pqxx::work txn(conn);

    pqxx::result result = txn.exec_params(
        "UPDATE stu SET " + column + " = $1 WHERE id = $2",
        value,
        id
    );

    txn.commit();

    return result.affected_rows() > 0;
}

bool Database::deleteStudent(int id)
{
    pqxx::work txn(conn);

    pqxx::result result = txn.exec_params(
        "DELETE FROM stu WHERE id = $1",
        id
    );

    txn.commit();

    return result.affected_rows() > 0;
}
