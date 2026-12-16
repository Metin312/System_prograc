#include "Validation.hpp"
#include <regex>
#include <stdexcept>
#include <cctype>

using namespace std;

int validateId(const string& value)
{
    if (!regex_match(value, regex("[0-9]+")))
        throw invalid_argument("ID must be a positive integer.");

    int id;

    try
    {
        id = stoi(value);
    }
    catch (const out_of_range&)
    {
        throw invalid_argument("Student ID exceeds the allowed integer range.");
    }

    if (id <= 0)
        throw invalid_argument("ID must be positive.");

    return id;
}

void validateText(const string& value, const string& field)
{
    if (value.empty() ||
        value.find_first_not_of(" \t\r\n") == string::npos ||
        value.length() > 100)
    {
        throw invalid_argument("Invalid " + field);
    }

    for (unsigned char character : value)
    {
        if (iscntrl(character))
            throw invalid_argument(field + " contains invalid characters.");
    }
}

void validateEmail(const string& email)
{
    static const regex pattern(
        R"(^[A-Za-z0-9_%+-]+(\.[A-Za-z0-9_%+-]+)*@([A-Za-z0-9]([A-Za-z0-9-]*[A-Za-z0-9])?\.)+[A-Za-z]{2,}$)"
    );

    if (email.length() > 255 || !regex_match(email, pattern))
        throw invalid_argument("Invalid email address.");
}

