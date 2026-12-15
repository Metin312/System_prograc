#include "Student.hpp"

using namespace std;

Student::Student(int id,
                 const string& name,
                 const string& surname,
                 const string& department,
                 const string& email)
    : id(id),
      name(name),
      surname(surname),
      department(department),
      email(email)
{
}

int Student::getId() const
{
    return id;
}

string Student::getName() const
{
    return name;
}

string Student::getSurname() const
{
    return surname;
}

string Student::getDepartment() const
{
    return department;
}

string Student::getEmail() const
{
    return email;
}
