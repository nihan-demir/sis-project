# User Manual

## Student Information System (SIS)

Developer: Nihan Demir
Course: System Programming
University: Fenerbahce University

## 1. Introduction

The Student Information System is a C++ command-line
application for managing student records using PostgreSQL.

The application supports both an interactive menu and
direct command-line operations.

## 2. Student Information

Each student record contains:

| Field | Description |
| --- | --- |
| ID | Unique positive integer |
| Name | Student first name |
| Surname | Student last name |
| Department | Academic department |
| Email | Valid email address |

## 3. Starting the Application

    ./scripts/start.sh

The system automatically initializes the required Docker
resources and opens the interactive application.

## 4. Interactive Menu

The application provides five main options:

| Option | Operation |
| --- | --- |
| 1 | Add student |
| 2 | List students |
| 3 | Update student |
| 4 | Delete student |
| 5 | Exit |

Enter the corresponding number to perform an operation.

Follow the displayed prompts to enter student information.

## 5. Command-Line Operations

### Add a Student

    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu

Expected output:

    Student added successfully.

### List Students

    ./sis list

The application displays student IDs, names, surnames,
departments and email addresses.

### Update a Student

    ./sis update --id 1001 --email ali.yilmaz@school.edu

Expected output:

    Student updated successfully.

The command-line interface supports partial updates.
Only the specified fields are changed.

### Delete a Student

    ./sis delete --id 1001

Expected output:

    Student deleted successfully.

### Verify Student Deletion

    ./sis list

If no other records exist, the expected output is:

    No student records found.

## 6. Input Validation

The application validates student information before
committing changes to the database.

Validation rules include:

- Student IDs must be positive integers.
- Student IDs must be unique.
- Required text fields cannot be empty.
- Text fields must respect their length limits.
- Email addresses must match the supported email format.

### Invalid Email Example

    ./sis add --id 1002 --name Ayse --surname Kaya --dept CSE --email invalid-email

Expected output:

    Error: Invalid email address.

### Invalid ID Example

    ./sis add --id -5 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu

Expected output:

    Error: ID must be positive.

### Missing Student Example

    ./sis update --id 9999 --email student@school.edu

If the student does not exist:

    Error: Student not found.

## 7. Transaction Management

Database write operations are executed inside transactions.

Successful operations are committed.

If an exception occurs before a transaction is committed,
the transaction is automatically rolled back using libpqxx
and RAII.

This helps maintain database consistency.

## 8. Logging

Successful operations and errors are recorded with timestamps.

View recent log entries:

    tail -n 20 logs/error.log

Logs can be used to investigate application errors and
review database operations.

## 9. Docker Management Commands

| Command | Purpose |
| --- | --- |
| ./scripts/start.sh | Start the system |
| ./scripts/status.sh | Display system resources |
| ./scripts/stop.sh | Stop the system and preserve data |
| ./scripts/reset.sh | Reset the database after confirmation |
| ./scripts/push.sh | Publish the application image |

## 10. Data Persistence

Student records are stored in a persistent Docker volume.

Stopping the system does not delete student records.

Restarting the system restores access to existing records.

## 11. Reset Warning

The reset command permanently deletes database data
after confirmation.

    ./scripts/reset.sh

Enter yes only when all existing student records
should be deleted.

## 12. Testing and Quality Assurance

The following tests were completed successfully:

| Test Category | Passed |
| --- | ---: |
| Unit tests | 12 |
| Integration tests | 10 |
| Transaction rollback test | 1 |
| Container cleanup checks | 4 |

GitHub Actions automatically builds and tests the
application on configured pushes and pull requests.

## 13. Docker Hub

Public application image:

https://hub.docker.com/r/nihandemir/sis-project-app

Available tags:

- latest
- v1.0

## 14. Additional Resources

- README.md: Project overview
- INSTALL.md: Installation guide
- GitHub Wiki: Development documentation
- GitHub Issues: Development tasks
- GitHub Project Board: Project progress

## 15. Exiting the Application

Select option 5 to exit the interactive menu.

To stop the complete Docker environment:

    ./scripts/stop.sh

The database volume remains available for future use.
