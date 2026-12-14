#include <pqxx/pqxx>
#include "student.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include <iomanip>
#include <cstdlib>
#include <regex>
#include <map>

using namespace std;

void logMessage(const string& level, const string& message) {
    const char* path = getenv("SIS_LOG_FILE");
    ofstream file(path ? path : "error.log", ios::app);

    time_t now = time(nullptr);
    tm* timestamp = localtime(&now);

    if (file) {
        if (timestamp) {
            file << put_time(timestamp, "%Y-%m-%d %H:%M:%S");
        }
        file << " [" << level << "] " << message << endl;
    } else {
        cerr << "Warning: Log file could not be opened.\n";
    }
}

void logError(const string& message) {
    logMessage("ERROR", message);
    cerr << "Error: " << message << endl;
}

int parseInteger(const string& input) {
    stringstream ss(input);
    int value;
    char extra;

    if (!(ss >> value) || (ss >> extra)) {
        throw invalid_argument("Enter a valid integer.");
    }
    return value;
}

int validateID(const string& input) {
    int id = parseInteger(input);

    if (id <= 0) {
        throw invalid_argument("ID must be positive.");
    }
    return id;
}

string validateText(string value, size_t limit = 100) {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        throw invalid_argument("Input cannot be empty.");
    }

    size_t last = value.find_last_not_of(" \t\r\n");
    value = value.substr(first, last - first + 1);

    if (value.size() > limit) {
        throw invalid_argument("Input is too long.");
    }

    if (value.find('\0') != string::npos) {
        throw invalid_argument("Invalid character in input.");
    }

    return value;
}

string validateEmail(const string& input) {
    string email = validateText(input, 255);

    static const regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,}$)"
    );

    if (!regex_match(email, pattern)) {
        throw invalid_argument("Invalid email address.");
    }

    return email;
}

string readInput(const string& prompt) {
    cout << prompt;
    string value;

    if (!getline(cin, value)) {
        throw runtime_error("Input closed.");
    }

    return value;
}

void addStudent(const Student& student) {
    int id = validateID(to_string(student.id));
    string name = validateText(student.name);
    string surname = validateText(student.surname);
    string department = validateText(student.department);
    string email = validateEmail(student.email);

    pqxx::connection conn("");
    pqxx::work transaction(conn);

    transaction.exec_params(
        "INSERT INTO students "
        "(id, name, surname, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        id, name, surname, department, email
    );

    transaction.commit();

    logMessage("INFO", "Student added: ID " + to_string(id));
    cout << "Student added successfully.\n";
}

void listStudents() {
    pqxx::connection conn("");
    pqxx::read_transaction transaction(conn);

    auto result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    if (result.empty()) {
        cout << "No student records found.\n";
    } else {
        cout << "\n--- Student Records ---\n";

        for (const auto& row : result) {
            cout << "ID: " << row[0].as<int>() << '\n';
            cout << "Name: " << row[1].c_str() << '\n';
            cout << "Surname: " << row[2].c_str() << '\n';
            cout << "Department: " << row[3].c_str() << '\n';
            cout << "Email: " << row[4].c_str() << '\n';
            cout << "------------------------\n";
        }
    }

    transaction.commit();
    logMessage("INFO", "Student records listed.");
}

void updateStudent(int id, const map<string, string>& fields) {
    validateID(to_string(id));

    if (fields.empty()) {
        throw invalid_argument("No fields provided for update.");
    }

    pqxx::connection conn("");
    pqxx::work transaction(conn);

    auto result = transaction.exec_params(
        "SELECT name, surname, department, email "
        "FROM students WHERE id = $1 FOR UPDATE", id
    );

    if (result.empty()) {
        throw runtime_error("Student not found.");
    }

    Student student{
        id,
        result[0][0].as<string>(),
        result[0][1].as<string>(),
        result[0][2].as<string>(),
        result[0][3].as<string>()
    };

    for (const auto& field : fields) {
        if (field.first == "--name") {
            student.name = validateText(field.second);
        } else if (field.first == "--surname") {
            student.surname = validateText(field.second);
        } else if (field.first == "--dept") {
            student.department = validateText(field.second);
        } else if (field.first == "--email") {
            student.email = validateEmail(field.second);
        } else {
            throw invalid_argument("Unknown update field.");
        }
    }

    transaction.exec_params(
        "UPDATE students SET name = $1, surname = $2, "
        "department = $3, email = $4 WHERE id = $5",
        student.name, student.surname,
        student.department, student.email, id
    );

    transaction.commit();

    logMessage("INFO", "Student updated: ID " + to_string(id));
    cout << "Student updated successfully.\n";
}

void deleteStudent(int id) {
    validateID(to_string(id));

    pqxx::connection conn("");
    pqxx::work transaction(conn);

    auto result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1", id
    );

    if (result.affected_rows() == 0) {
        throw runtime_error("Student not found.");
    }

    transaction.commit();

    logMessage("INFO", "Student deleted: ID " + to_string(id));
    cout << "Student deleted successfully.\n";
}

void displayMenu() {
    cout << "\n================================\n";
    cout << "   STUDENT INFORMATION SYSTEM\n";
    cout << "================================\n";
    cout << "1. Add Student\n";
    cout << "2. List Students\n";
    cout << "3. Update Student\n";
    cout << "4. Delete Student\n";
    cout << "5. Exit\n";
    cout << "================================\n";
}

string requiredField(const map<string, string>& args,
                     const string& key) {
    auto it = args.find(key);

    if (it == args.end()) {
        throw invalid_argument("Missing argument: " + key);
    }

    return it->second;
}

void runCLI(int argc, char* argv[]) {
    string command = argv[1];
    map<string, string> args;

    for (int i = 2; i < argc; i += 2) {
        if (i + 1 >= argc) {
            throw invalid_argument("Missing argument value.");
        }

        string key = argv[i];

        if (key != "--id" && key != "--name" &&
            key != "--surname" && key != "--dept" &&
            key != "--email") {
            throw invalid_argument("Unknown argument: " + key);
        }

        if (!args.emplace(key, argv[i + 1]).second) {
            throw invalid_argument("Duplicate argument: " + key);
        }
    }

    if (command == "add") {
        Student student{
            validateID(requiredField(args, "--id")),
            requiredField(args, "--name"),
            requiredField(args, "--surname"),
            requiredField(args, "--dept"),
            requiredField(args, "--email")
        };

        addStudent(student);

    } else if (command == "list") {
        if (!args.empty()) {
            throw invalid_argument("List takes no arguments.");
        }

        listStudents();

    } else if (command == "update") {
        int id = validateID(requiredField(args, "--id"));
        args.erase("--id");
        updateStudent(id, args);

    } else if (command == "delete") {
        if (args.size() != 1) {
            throw invalid_argument("Delete requires only --id.");
        }

        deleteStudent(validateID(requiredField(args, "--id")));

    } else {
        throw invalid_argument("Unknown command.");
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        try {
            runCLI(argc, argv);
            return 0;
        } catch (const exception& e) {
            logError(e.what());
            return 1;
        }
    }

    while (true) {
        displayMenu();

        try {
            int choice = parseInteger(
                readInput("Enter your choice: ")
            );

            switch (choice) {
                case 1: {
                    Student student{
                        validateID(readInput("Student ID: ")),
                        readInput("Name: "),
                        readInput("Surname: "),
                        readInput("Department: "),
                        readInput("Email: ")
                    };

                    addStudent(student);
                    break;
                }

                case 2:
                    listStudents();
                    break;

                case 3: {
                    int id = validateID(
                        readInput("Student ID to update: ")
                    );

                    map<string, string> fields{
                        {"--name", readInput("New name: ")},
                        {"--surname", readInput("New surname: ")},
                        {"--dept", readInput("New department: ")},
                        {"--email", readInput("New email: ")}
                    };

                    updateStudent(id, fields);
                    break;
                }

                case 4:
                    deleteStudent(validateID(
                        readInput("Student ID to delete: ")
                    ));
                    break;

                case 5:
                    logMessage("INFO", "Application closed.");
                    cout << "Exiting the system.\n";
                    return 0;

                default:
                    throw invalid_argument("Invalid menu choice.");
            }

        } catch (const exception& e) {
            logError(e.what());

            if (!cin) {
                return 1;
            }
        }
    }
}
