#include <iostream>
#include <cstdlib>
#include <string>
#include <stdexcept>
#include <map>
#include <regex>
#include <ctime>
#include <iomanip>
#include "Database.hpp"
#include "Student.hpp"

using namespace std;

string getEnv(const char* name)
{
    const char* value = getenv(name);

    if (value == nullptr || *value == '\0')
        throw runtime_error(
            string("Missing environment variable: ") + name
        );

    return string(value);
}

string escapeValue(const string& value)
{
    string result = "'";

    for (char ch : value) {
        if (ch == '\'' || ch == '\\')
            result += '\\';

        result += ch;
    }

    return result + "'";
}

void logMessage(const string& level, const string& message)
{
    time_t now = time(nullptr);

    cerr << put_time(localtime(&now), "%Y-%m-%d %H:%M:%S")
         << " [" << level << "] "
         << message << endl;
}

void showHelp()
{
    cout << "Student Information System\n\n";

    cout << "Commands:\n";

    cout << "sis add --id ID --name NAME --surname SURNAME "
         << "--dept DEPARTMENT --email EMAIL\n";

    cout << "sis list\n";

    cout << "sis update --id ID --email EMAIL\n";

    cout << "sis delete --id ID\n";

    cout << "sis --help\n";
}

map<string, string> parseArguments(int argc, char* argv[])
{
    map<string, string> arguments;

    for (int i = 2; i < argc; i += 2) {

        if (i + 1 >= argc)
            throw invalid_argument("Missing argument value.");

        string key = argv[i];
        string value = argv[i + 1];

        if (key.rfind("--", 0) != 0)
            throw invalid_argument("Invalid argument: " + key);

        key = key.substr(2);

        if (arguments.count(key))
            throw invalid_argument("Duplicate argument: " + key);

        arguments[key] = value;
    }

    return arguments;
}

string requireArgument(const map<string, string>& arguments,
                       const string& key)
{
    auto it = arguments.find(key);

    if (it == arguments.end() || it->second.empty())
        throw invalid_argument("Missing argument: --" + key);

    return it->second;
}

int validateId(const string& value)
{
    if (!regex_match(value, regex("[0-9]+")))
        throw invalid_argument("ID must be a positive integer.");

    int id = stoi(value);

    if (id <= 0)
        throw invalid_argument("ID must be positive.");

    return id;
}

void validateText(const string& value, const string& field)
{
    if (value.empty() ||
        value.find_first_not_of(" \t\r\n") == string::npos ||
        value.length() > 100)
        throw invalid_argument("Invalid " + field);
}

void validateEmail(const string& email)
{
    regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)"
    );

    if (email.length() > 255 || !regex_match(email, pattern))
        throw invalid_argument("Invalid email address.");
}

int main(int argc, char* argv[])
{
    try {

        if (argc < 2 || string(argv[1]) == "--help") {
            showHelp();
            return 0;
        }

        string command = argv[1];

        if (command != "add" &&
            command != "list" &&
            command != "update" &&
            command != "delete")
            throw invalid_argument("Unknown command: " + command);

        map<string, string> arguments =
            parseArguments(argc, argv);

        string connectionString =
            "host=" + escapeValue(getEnv("DB_HOST")) +
            " port=5432" +
            " user=" + escapeValue(getEnv("POSTGRES_USER")) +
            " password=" + escapeValue(getEnv("POSTGRES_PASSWORD")) +
            " dbname=" + escapeValue(getEnv("POSTGRES_DB")) +
            " connect_timeout=5";

        Database db(connectionString);

        if (!db.isConnected())
            throw runtime_error("Database connection failed.");

        if (command == "add") {

            if (arguments.size() != 5)
                throw invalid_argument("Add requires five arguments.");

            int id = validateId(
                requireArgument(arguments, "id")
            );

            string name = requireArgument(arguments, "name");
            string surname = requireArgument(arguments, "surname");
            string department = requireArgument(arguments, "dept");
            string email = requireArgument(arguments, "email");

            validateText(name, "name");
            validateText(surname, "surname");
            validateText(department, "department");
            validateEmail(email);

            Student student(id, name, surname, department, email);

            db.addStudent(student);

            cout << "Student added successfully." << endl;

            logMessage("INFO", "Student added: " + to_string(id));
        }

        else if (command == "list") {

            if (!arguments.empty())
                throw invalid_argument("List takes no arguments.");

            vector<Student> students = db.listStudents();

            if (students.empty()) {
                cout << "No students found." << endl;
            }

            for (const Student& student : students) {

                cout << "ID: " << student.getId() << endl;
                cout << "Name: " << student.getName() << endl;
                cout << "Surname: " << student.getSurname() << endl;
                cout << "Department: "
                     << student.getDepartment() << endl;
                cout << "Email: " << student.getEmail() << endl;

                cout << "------------------------" << endl;
            }

            logMessage("INFO", "Students listed successfully.");
        }

        else if (command == "update") {

            if (arguments.size() != 2)
                throw invalid_argument(
                    "Update requires an ID and one field."
                );

            int id = validateId(
                requireArgument(arguments, "id")
            );

            arguments.erase("id");

            string field = arguments.begin()->first;
            string value = arguments.begin()->second;

            if (field == "email")
                validateEmail(value);
            else if (field == "name" ||
                     field == "surname" ||
                     field == "dept")
                validateText(value, field);
            else
                throw invalid_argument("Invalid update field.");

            if (!db.updateStudent(id, field, value))
                throw runtime_error("Student not found.");

            cout << "Student updated successfully." << endl;

            logMessage("INFO", "Student updated: " + to_string(id));
        }

        else if (command == "delete") {

            if (arguments.size() != 1)
                throw invalid_argument("Delete requires an ID.");

            int id = validateId(
                requireArgument(arguments, "id")
            );

            if (!db.deleteStudent(id))
                throw runtime_error("Student not found.");

            cout << "Student deleted successfully." << endl;

            logMessage("INFO", "Student deleted: " + to_string(id));
        }

        return 0;
    }

    catch (const pqxx::unique_violation&) {
        logMessage("ERROR", "Student ID or email already exists.");
        return 1;
    }

    catch (const pqxx::broken_connection&) {
        logMessage("ERROR", "PostgreSQL connection failed.");
        return 1;
    }

    catch (const exception& e) {
        logMessage("ERROR", e.what());
        return 1;
    }
}
