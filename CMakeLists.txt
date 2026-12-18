cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis src/main.cpp src/validation.cpp)

target_include_directories(sis PRIVATE include)
target_link_libraries(sis PRIVATE PkgConfig::PQXX)

target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)

if(BUILD_TESTING)
    add_executable(sis_unit_tests
        tests/unit_tests.cpp
        src/validation.cpp
    )

    target_include_directories(sis_unit_tests PRIVATE include)

    target_compile_options(sis_unit_tests PRIVATE
        -Wall -Wextra -Wpedantic
    )

    add_test(NAME UnitTests COMMAND sis_unit_tests)
endif()
