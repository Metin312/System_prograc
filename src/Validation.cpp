#include "Validation.hpp"
#include <regex>
#include <stdexcept>

using namespace std;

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
