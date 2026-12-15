#include <iostream>
#include <stdexcept>
#include <string>
#include "Student.hpp"
#include "Validation.hpp"

using namespace std;

void check(bool condition, const string& message)
{
    if (!condition)
        throw runtime_error(message);
}

void testStudent()
{
    Student student(1001, "Ali", "Yilmaz",
                    "CSE", "ali@school.edu");

    check(student.getId() == 1001, "Incorrect ID");
    check(student.getName() == "Ali", "Incorrect name");
    check(student.getSurname() == "Yilmaz", "Incorrect surname");
    check(student.getDepartment() == "CSE", "Incorrect department");
    check(student.getEmail() == "ali@school.edu", "Incorrect email");

    cout << "[PASS] Student constructor and getters" << endl;
}

void testValidId()
{
    check(validateId("1001") == 1001, "Valid ID rejected");

    cout << "[PASS] Valid student ID" << endl;
}

void testInvalidId()
{
    bool rejected = false;

    try {
        validateId("-1");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Invalid ID accepted");

    cout << "[PASS] Invalid student ID" << endl;
}

void testValidEmail()
{
    validateEmail("ali@school.edu");

    cout << "[PASS] Valid email" << endl;
}

void testInvalidEmail()
{
    bool rejected = false;

    try {
        validateEmail("invalidemail");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Invalid email accepted");

    cout << "[PASS] Invalid email" << endl;
}

void testValidText()
{
    validateText("Ali", "name");

    cout << "[PASS] Valid text" << endl;
}

void testInvalidText()
{
    bool rejected = false;

    try {
        validateText("", "name");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Empty text accepted");

    cout << "[PASS] Invalid text" << endl;
}

int main()
{
    try {
        testStudent();
        testValidId();
        testInvalidId();
        testValidEmail();
        testInvalidEmail();
        testValidText();
        testInvalidText();

        cout << "\nAll 7 unit tests passed." << endl;

        return 0;
    }
    catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << endl;

        return 1;
    }
}
