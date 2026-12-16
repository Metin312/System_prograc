# System_prograc
this is second version of the project 
# Student Information System (SIS)

## 1. Project Overview

The Student Information System (SIS) is a containerized command-line application developed as a System Programming course project at Fenerbahçe University.

The application provides student record management using C++ and PostgreSQL. Docker is used to isolate the application and database environments, while Bash scripts automate deployment, configuration, testing and maintenance.

## 2. Project Objectives

- Develop a functional C++ command-line application.
- Integrate C++ with a PostgreSQL database.
- Implement CRUD operations.
- Ensure database persistence using Docker volumes.
- Establish communication between containers through a private Docker network.
- Automate system operations using Bash.
- Implement automated testing and Continuous Integration.

## 3. Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Application development |
| PostgreSQL 19 (latest) | Database management |
| libpqxx | C++ and PostgreSQL communication |
| Docker | Containerization |
| Bash | System automation |
| CMake | Build management |
| CTest | Automated testing |
| Git and GitHub | Version control |
| GitHub Actions | Continuous Integration |
| Docker Hub | Container image distribution |
| ShellCheck | Bash script analysis |

## 4. System Architecture

The system consists of two primary Docker containers connected through a private Docker bridge network.

```text
                 User
                   |
              Bash Scripts
                   |
         Docker Network: sis_network
                   |
         +---------+---------+
         |                   |
      sis_app           sis_postgres
    C++ Application     PostgreSQL
                             |
                          sis_data_v19
                      Persistent Volume
```

The application communicates with PostgreSQL through the Docker network using libpqxx.

Student records are stored in a persistent Docker volume, allowing data to survive container removal and recreation.

Docker Compose is not used. Container orchestration is performed through Bash scripts and Docker CLI commands.

## 5. Project Structure

```text
System_prograc/
├── .github/
│   └── workflows/
│       └── ci.yml
├── database/
│   └── init.sql
├── include/
│   ├── Database.hpp
│   ├── Student.hpp
│   └── Validation.hpp
├── src/
│   ├── Database.cpp
│   ├── main.cpp
│   ├── Student.cpp
│   └── Validation.cpp
├── scripts/
│   ├── start.sh
│   ├── stop.sh
│   ├── reset.sh
│   ├── status.sh
│   ├── push.sh
│   └── test.sh
├── tests/
│   ├── integration_tests.cpp
│   └── unit_tests.cpp
├── .dockerignore
├── .env.example
├── .gitignore
├── CMakeLists.txt
├── Dockerfile
├── README.md
├── INSTALL.md
└── MANUAL.md
```

## 6. Application Features

- Add new student records.
- List existing student records.
- Update student information.
- Delete student records.
- Validate student IDs, text fields and email addresses.
- Reject duplicate student IDs and email addresses.
- Handle database transactions and exceptions.
- Generate timestamped application logs.
- Preserve database records between container restarts.

## 7. Database Design

The PostgreSQL database contains a student table named `stu`.

| Column | Data Type | Constraint |
|---|---|---|
| id | INTEGER | Primary Key |
| stu_name | VARCHAR(100) | Not Null |
| stu_surname | VARCHAR(100) | Not Null |
| stu_department | VARCHAR(100) | Not Null |
| stu_email | VARCHAR(255) | Unique, Not Null |

Parameterized SQL queries are used for database values to reduce SQL injection risks. Update operations restrict column selection to predefined fields.

## 8. Quick Start

Clone the repository:

```bash
git clone https://github.com/Metin312/System_prograc.git
cd System_prograc
```

Switch to the development branch if the final application has not yet been merged into main:

```bash
git switch develop
```

Create the environment configuration:

```bash
cp .env.example .env
nano .env
```

Replace the example database password with a suitable password.

Start the application:

```bash
sudo ./scripts/start.sh
```

## 9. Example CRUD Operations

### Add a Student

```bash
sudo ./scripts/start.sh add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

### List Students

```bash
sudo ./scripts/start.sh list
```

### Update a Student

```bash
sudo ./scripts/start.sh update --id 1001 --email ali.yilmaz@school.edu
```

### Delete a Student

```bash
sudo ./scripts/start.sh delete --id 1001
```

## 10. Automation Scripts

| Script | Description |
|---|---|
| start.sh | Creates and starts the application environment |
| stop.sh | Stops and removes containers and the network |
| reset.sh | Removes the environment and persistent database volume after confirmation |
| status.sh | Displays the status of Docker resources |
| push.sh | Builds and publishes the application image to Docker Hub |
| test.sh | Executes automated unit and integration tests |

## 11. Automated Testing

The project contains 12 unit test checks and 10 integration test checks, providing a total of 22 automated test checks.

### Unit Testing

- Student constructor and getters.
- Valid student ID.
- Invalid student ID.
- Zero student ID rejection.
- Student ID overflow rejection.
- Valid email.
- Invalid email.
- Malformed email rejection.
- Valid text.
- Invalid text.
- Text length boundary validation.
- Control character rejection.

### Integration Testing

- Database connection.
- Add student.
- List students.
- Update student.
- Duplicate student ID rejection.
- Duplicate email rejection.
- Record integrity after failed transactions.
- Delete student.
- Nonexistent student update rejection.
- Nonexistent student deletion rejection.

Integration tests use an isolated PostgreSQL environment to protect existing application data.

Run all automated tests:

```bash
sudo ./scripts/test.sh
```

### Test Results

| Test Category | Passed | Failed |
|---|---:|---:|
| Unit Tests | 12 | 0 |
| Integration Tests | 10 | 0 |
| Total | 22 | 0 |

All 22 automated test checks passed successfully during local Docker-based testing.

## 12. Continuous Integration

GitHub Actions automatically validates the project when configured branches receive changes or pull requests.

The CI pipeline performs the following operations:

1. Checks out the repository.
2. Verifies Docker availability.
3. Installs ShellCheck.
4. Validates Bash scripts.
5. Builds the C++ application.
6. Executes unit tests.
7. Executes integration tests.

## 13. Docker Hub

The application image is publicly distributed through Docker Hub.

Repository: `metinnaebi/sis-project-app`

Available tags:

- `latest`
- `v1.0`

Download the image:

```bash
docker pull metinnaebi/sis-project-app:v1.0
```

The image requires a configured PostgreSQL environment for database operations.

## 14. Additional Documentation

- [INSTALL.md](INSTALL.md) — Installation and configuration instructions.
- [MANUAL.md](MANUAL.md) — Application usage and troubleshooting.

## 15. Technical References

- Docker Documentation: https://docs.docker.com/
- PostgreSQL Documentation: https://www.postgresql.org/docs/
- libpqxx Documentation: https://libpqxx.readthedocs.io/
- CMake Documentation: https://cmake.org/documentation/
- GitHub Actions Documentation: https://docs.github.com/en/actions
- GNU Bash Manual: https://www.gnu.org/software/bash/manual/

## 16. Author

**Metin Naebi**

Computer Engineering Department

Fenerbahçe University

System Programming Course Project — 2026




## 17. License

This project is licensed under the MIT License.
See the LICENSE file for further details.
