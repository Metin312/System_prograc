#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>

using std::string;

class Student {
private:
    int id;
    string name;
    string surname;
    string department;
    string email;

public:
    Student(int id,
            const string& name,
            const string& surname,
            const string& department,
            const string& email);

    int getId() const;
    string getName() const;
    string getSurname() const;
    string getDepartment() const;
    string getEmail() const;
};

#endif
