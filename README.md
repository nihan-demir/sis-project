# Student Information System (SIS)

## Project Introduction

This is an individual term project developed for the System Programming course at Fenerbahce University.

The project aims to develop a C++ command-line Student Information System connected to a PostgreSQL database and running in Docker containers.

## Developer

- Name: Nihan Demir
- Department: Computer Engineering
- Course: System Programming

## Planned Features

- Create student records
- List student records
- Update student information
- Delete student records
- PostgreSQL database integration
- Transaction management
- Input validation
- Error handling and logging
- Unit and integration testing

## Technologies

- C++
- PostgreSQL
- Docker
- Bash
- Linux (Ubuntu)
- Git and GitHub
- GitHub Actions
- Docker Hub

## Container Management

The containers will be managed using Bash scripts without Docker Compose.

- start.sh
- stop.sh
- reset.sh
- status.sh
- push.sh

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

Under development.

## License

This project is licensed under the MIT License.

## PostgreSQL Integration

The C++ application is integrated with PostgreSQL using the libpq library.

Implemented and manually tested operations:

- Create student records (INSERT)
- List student records (SELECT)
- Update student records (UPDATE)
- Delete student records (DELETE)
- Parameterized SQL queries
- Database error handling

Student records are stored in the PostgreSQL database.

### Local Compilation

Install the required PostgreSQL development library:

    sudo apt-get install -y libpq-dev

Compile the application:

    g++ -std=c++17 src/main.cpp -I/usr/include/postgresql -lpq -o /tmp/sis

Run the application:

    /tmp/sis

The PostgreSQL service, sis_db database, students table and appropriate database permissions must be configured before running the application.


## Transaction Management and Input Validation

The Student Information System implements:

- Explicit BEGIN, COMMIT and ROLLBACK transactions.
- Automatic rollback using RAII.
- Positive student ID validation.
- Empty input and input length validation.
- Duplicate student ID protection.
- Parameterized SQL queries.
- Exception handling and timestamped error logging.
- Persistent Docker logs stored in logs/error.log.

### Manual Test Results

- Negative student ID: PASSED
- Empty student name: PASSED
- Invalid integer input: PASSED
- Student insertion and commit: PASSED
- Duplicate ID and rollback scenario: PASSED
- Student update: PASSED
- Student deletion: PASSED
- Persistent error logging: PASSED
- Database reset and reinitialization: PASSED

