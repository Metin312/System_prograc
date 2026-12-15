#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <string>
#include "Database.hpp"
#include "Student.hpp"

using namespace std;

void check(bool condition, const string& message)
{
    if (!condition)
        throw runtime_error(message);
}

void testConnection(Database& db)
{
    check(db.isConnected(), "Database connection failed");

    cout << "[PASS] Database connection" << endl;
}

void testAddStudent(Database& db)
{
    Student student(9001, "Test", "Student",
                    "CSE", "test@example.com");

    db.addStudent(student);

    cout << "[PASS] Add student" << endl;
}

void testListStudents(Database& db)
{
    vector<Student> students = db.listStudents();

    bool found = false;

    for (const Student& student : students) {
        if (student.getId() == 9001 &&
            student.getEmail() == "test@example.com") {
            found = true;
        }
    }

    check(found, "Student not found in database");

    cout << "[PASS] List students" << endl;
}

void testUpdateStudent(Database& db)
{
    check(
        db.updateStudent(9001, "email", "updated@example.com"),
        "Update failed"
    );

    bool updated = false;

    for (const Student& student : db.listStudents()) {
        if (student.getId() == 9001 &&
            student.getEmail() == "updated@example.com") {
            updated = true;
        }
    }

    check(updated, "Updated email not saved");

    cout << "[PASS] Update student" << endl;
}

void testDuplicateStudent(Database& db)
{
    bool rejected = false;

    try {
        Student duplicate(9001, "Duplicate", "Student",
                          "CSE", "duplicate@example.com");

        db.addStudent(duplicate);
    }
    catch (const pqxx::unique_violation&) {
        rejected = true;
    }

    check(rejected, "Duplicate ID accepted");

    cout << "[PASS] Duplicate student rejection" << endl;
}

void testRollback(Database& db)
{
    int count = 0;

    for (const Student& student : db.listStudents()) {
        if (student.getId() == 9001) {
            count++;

            check(student.getEmail() == "updated@example.com",
                  "Original record was modified");
        }
    }

    check(count == 1, "Database integrity check failed");

    cout << "[PASS] Failed transaction preserved original record" << endl;
}

void testDeleteStudent(Database& db)
{
    check(db.deleteStudent(9001), "Delete failed");

    for (const Student& student : db.listStudents()) {
        check(student.getId() != 9001,
              "Student still exists after deletion");
    }

    cout << "[PASS] Delete student" << endl;
}

int main()
{
    try {
        const char* connectionString = getenv("TEST_DB_CONNECTION");

        if (connectionString == nullptr || *connectionString == '\0')
            throw runtime_error("TEST_DB_CONNECTION is missing");

        Database db(connectionString);

        db.deleteStudent(9001);

        testConnection(db);
        testAddStudent(db);
        testListStudents(db);
        testUpdateStudent(db);
        testDuplicateStudent(db);
        testRollback(db);
        testDeleteStudent(db);

        cout << "\nAll 7 integration tests passed." << endl;

        return 0;
    }
    catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << endl;

        return 1;
    }
}
