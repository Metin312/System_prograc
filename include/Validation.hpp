#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>

using std::string;

int validateId(const string& value);

void validateText(const string& value, const string& field);

void validateEmail(const string& email);

#endif
