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

void testZeroId()
{
    bool rejected = false;

    try {
        validateId("0");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Zero ID accepted");

    cout << "[PASS] Zero student ID rejection" << endl;
}

void testIdOverflow()
{
    bool rejected = false;

    try {
        validateId("999999999999999999999");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Oversized ID accepted");

    cout << "[PASS] Student ID overflow rejection" << endl;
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

void testMalformedEmail()
{
    bool rejected = false;

    try {
        validateEmail("ali..test@school.edu");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Malformed email accepted");

    cout << "[PASS] Malformed email rejection" << endl;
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

void testTextLength()
{
    bool rejected = false;

    validateText(string(100, 'A'), "name");

    try {
        validateText(string(101, 'A'), "name");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Oversized text accepted");

    cout << "[PASS] Text length boundary validation" << endl;
}

void testControlCharacters()
{
    bool rejected = false;

    try {
        validateText("Ali\nYilmaz", "name");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    check(rejected, "Control characters accepted");

    cout << "[PASS] Control character rejection" << endl;
}

int main()
{
    try {
        testStudent();
        testValidId();
        testInvalidId();
        testZeroId();
        testIdOverflow();
        testValidEmail();
        testInvalidEmail();
        testMalformedEmail();
        testValidText();
        testInvalidText();
        testTextLength();
        testControlCharacters();

        cout << "\nAll 12 unit tests passed." << endl;

        return 0;
    }
    catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << endl;

        return 1;
    }
}
