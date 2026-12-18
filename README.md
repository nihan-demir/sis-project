# Student Information System (SIS)

[![SIS Continuous Integration](https://github.com/nihan-demir/sis-project/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/nihan-demir/sis-project/actions/workflows/ci.yml)

[Docker Hub Repository](https://hub.docker.com/r/nihandemir/sis-project-app)

## Project Introduction

This is an individual term project developed for the System Programming course at Fenerbahce University.

The Student Information System is a C++17 command-line application integrated with PostgreSQL using libpqxx and deployed using Docker containers without Docker Compose.

## Developer

- Name: Nihan Demir
- Department: Computer Engineering
- Course: System Programming

## Implemented Features

- Create, list, update and delete student records
- Interactive menu and command-line interface
- Student ID, name, surname, department and email fields
- PostgreSQL database integration using libpqxx
- Transaction management and automatic rollback using RAII
- Parameterized SQL queries
- Input and email validation
- Duplicate student ID protection
- Exception handling
- Timestamped operation and error logging
- Persistent database storage
- Automated Docker resource management
- Startup failure cleanup and signal handling
- Application container cleanup
- Automated unit and integration testing
- Transaction rollback verification
- GitHub Actions continuous integration
- Public Docker Hub image distribution

## Technologies

- C++17
- libpqxx
- PostgreSQL
- CMake
- Docker
- Bash
- Linux (Ubuntu)
- Git and GitHub
- GitHub Actions
- Docker Hub

## Project Structure

    src/           C++ source files
    include/       C++ header files
    database/      Database initialization
    scripts/       Docker management scripts
    tests/         Automated test files
    .github/       GitHub Actions CI workflow
    README.md      Project overview
    INSTALL.md     Installation instructions
    MANUAL.md      User manual
    CMakeLists.txt Build configuration
    Dockerfile     Application image configuration
    .env.example   Environment configuration template
    sis            Command-line launcher

## Quick Start

Requirements: Docker, Bash and Git.

Initialize the system:

    ./scripts/start.sh

List student records:

    ./sis list

Add a student:

    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu

Update a student:

    ./sis update --id 1001 --email ali.yilmaz@school.edu

Delete a student:

    ./sis delete --id 1001

Stop the system:

    ./scripts/stop.sh

## Container Management

Docker containers are managed using Bash scripts without Docker Compose.

- scripts/start.sh: Initializes and starts the system.
- scripts/stop.sh: Stops the system and preserves database data.
- scripts/status.sh: Displays Docker resource status.
- scripts/reset.sh: Removes containers, network and database volume after confirmation.
- scripts/push.sh: Builds, tags and publishes the application image to Docker Hub.

The system uses the official postgres:latest image.

The startup script checks database readiness using pg_isready and cleans up newly created resources when startup fails.

## Local Compilation

Install the required development packages:

    sudo apt-get update
    sudo apt-get install -y g++ cmake make pkg-config libpqxx-dev

Build the application:

    cmake -S . -B build
    cmake --build build

Run the compiled application:

    ./build/sis

A configured PostgreSQL database and connection environment variables are required for local execution.

## Transaction Management

Database write operations use libpqxx transactions.

Successful operations are committed. Uncommitted transactions are automatically rolled back when exceptions occur.

Parameterized SQL queries are used for database operations.

## Logging

Successful operations and errors are recorded with timestamps.

Docker application logs are stored in:

    logs/error.log

## Manual Test Results

| Test | Result |
| --- | --- |
| Student creation | PASSED |
| Student listing | PASSED |
| Invalid email validation | PASSED |
| Duplicate student ID | PASSED |
| Student update | PASSED |
| Student deletion | PASSED |
| Negative student ID | PASSED |
| Failed-operation record verification | PASSED |
| Operation and error logging | PASSED |
| Command-line CRUD operations | PASSED |
| ShellCheck validation | PASSED |
| Repeated startup | PASSED |
| Startup failure cleanup | PASSED |
| System shutdown | PASSED |
| Database reset | PASSED |
| System reinitialization | PASSED |

## Automated Test Results

| Test Category | Passed | Failed |
| --- | ---: | ---: |
| Unit tests | 12 | 0 |
| Integration tests | 10 | 0 |
| Transaction rollback test | 1 | 0 |
| Total automated tests | 23 | 0 |

Four additional container cleanup checks were completed successfully.

### Run Unit Tests

    cmake -S . -B build -DBUILD_TESTING=ON
    cmake --build build
    ctest --test-dir build --output-on-failure

### Run Integration and Rollback Tests

    ./tests/integration_tests.sh

### Validate Bash Scripts

    shellcheck sis scripts/*.sh tests/*.sh

## Continuous Integration

GitHub Actions automatically builds and tests the application on
configured branch pushes and pull requests.

The CI workflow includes:

- CMake configuration and compilation
- Automated unit tests
- ShellCheck validation
- PostgreSQL integration tests
- Transaction rollback verification
- Docker image verification

Workflow: .github/workflows/ci.yml

## Docker Hub

The application image is publicly available at:

https://hub.docker.com/r/nihandemir/sis-project-app

Available tags:

- nihandemir/sis-project-app:latest
- nihandemir/sis-project-app:v1.0

Download the published image:

    docker pull nihandemir/sis-project-app:v1.0

The application requires a configured PostgreSQL database.
See INSTALL.md for complete setup instructions.

## Branch Structure

- main: Stable project version
- develop: Development branch
- feature branches: Individual development tasks

## Documentation

- README.md: Project overview
- INSTALL.md: Installation instructions
- MANUAL.md: User manual
- GitHub Wiki: Detailed project documentation

## Project Status

Core application features, PostgreSQL integration, Docker management,
automated testing and continuous integration are implemented and verified.

All 23 automated tests and four additional container cleanup checks passed.

Both Docker Hub image tags were published and verified for public access.

Final release and submission verification remain in progress.

## License

This project is licensed under the MIT License.
