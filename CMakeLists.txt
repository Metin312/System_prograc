cmake_minimum_required(VERSION 3.16)

project(SIS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_library(sis_core
    src/Student.cpp
    src/Database.cpp
    src/Validation.cpp
)

target_include_directories(sis_core PUBLIC include)

target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

add_executable(sis src/main.cpp)

target_link_libraries(sis PRIVATE sis_core)

enable_testing()

add_executable(unit_tests tests/unit_tests.cpp)

target_link_libraries(unit_tests PRIVATE sis_core)

add_executable(integration_tests tests/integration_tests.cpp)

target_link_libraries(integration_tests PRIVATE sis_core)

add_test(NAME UnitTests COMMAND unit_tests)

add_test(NAME IntegrationTests COMMAND integration_tests)
