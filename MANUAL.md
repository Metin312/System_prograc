# Student Information System — User Manual

## 1. Introduction

The Student Information System (SIS) is a command-line application designed to manage student records using C++ and PostgreSQL.

This manual explains application commands, student management operations, system maintenance, validation rules and troubleshooting procedures.

## 2. Starting the Application

Navigate to the project directory:

```bash
cd System_prograc
```

Start the application:

```bash
sudo ./scripts/start.sh
```

Display the available application commands:

```bash
sudo ./scripts/start.sh --help
```

The startup script automatically prepares the Docker environment and executes the requested command.

## 3. Student Information

Each student record contains the following information:

| Field | Description | Example |
|---|---|---|
| ID | Unique student identifier | 1001 |
| Name | Student's first name | Ali |
| Surname | Student's last name | Yilmaz |
| Department | Academic department | CSE |
| Email | Unique email address | ali@school.edu |

## 4. Student Management Operations

The application supports four fundamental database operations known as CRUD:

- Create: Add a student.
- Read: List students.
- Update: Modify student information.
- Delete: Remove a student.

### 4.1. Add a Student

Syntax:

```bash
sudo ./scripts/start.sh add --id ID --name NAME --surname SURNAME --dept DEPARTMENT --email EMAIL
```

Example:

```bash
sudo ./scripts/start.sh add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

All five fields must be provided.

For values containing spaces, use quotation marks:

```bash
sudo ./scripts/start.sh add --id 1002 --name Mehmet --surname Kaya --dept "Computer Engineering" --email mehmet@school.edu
```

The application validates the supplied information before inserting the student into PostgreSQL.

### 4.2. List Students

```bash
sudo ./scripts/start.sh list
```

This command retrieves all student records from the database and displays them in ascending order of student ID.

If the database contains no records, the application displays an appropriate message.

### 4.3. Update a Student

Syntax:

```bash
sudo ./scripts/start.sh update --id ID --FIELD VALUE
```

Update a student's email:

```bash
sudo ./scripts/start.sh update --id 1001 --email ali.yilmaz@school.edu
```

Update a student's department:

```bash
sudo ./scripts/start.sh update --id 1001 --dept "Software Engineering"
```

Update a student's name:

```bash
sudo ./scripts/start.sh update --id 1001 --name Ahmet
```

Update a student's surname:

```bash
sudo ./scripts/start.sh update --id 1001 --surname Demir
```

The student ID identifies the record being updated and cannot itself be modified.

Only one
