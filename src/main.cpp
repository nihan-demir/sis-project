#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
};

vector<Student> students;

void logError(const string& message) {
    ofstream logFile("error.log", ios::app);
    if (logFile) {
        logFile << message << endl;
    }
    cerr << "Error: " << message << endl;
}

int readInteger(const string& prompt) {
    cout << prompt;

    string input;
    if (!getline(cin, input)) {
        throw runtime_error("Input closed.");
    }

    stringstream ss(input);
    int value;
    char extra;

    if (!(ss >> value) || (ss >> extra)) {
        throw invalid_argument("Enter a valid integer.");
    }

    return value;
}

string readText(const string& prompt) {
    cout << prompt;

    string value;
    if (!getline(cin, value)) {
        throw runtime_error("Input closed.");
    }

    if (value.find_first_not_of(" \t") == string::npos) {
        throw invalid_argument("Input cannot be empty.");
    }

    return value;
}

int findStudent(int id) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void addStudent() {
    Student student;

    student.id = readInteger("Student ID: ");

    if (student.id <= 0) {
        throw invalid_argument("ID must be positive.");
    }

    if (findStudent(student.id) != -1) {
        throw invalid_argument("Student ID already exists.");
    }

    student.name = readText("Student name: ");
    student.department = readText("Department: ");

    students.push_back(student);

    cout << "Student added successfully." << endl;
}

void listStudents() {
    if (students.empty()) {
        cout << "No student records found." << endl;
        return;
    }

    cout << "\n--- Student Records ---\n";

    for (const Student& student : students) {
        cout << "ID: " << student.id << endl;
        cout << "Name: " << student.name << endl;
        cout << "Department: "
             << student.department << endl;
        cout << "------------------------\n";
    }
}

void updateStudent() {
    int id = readInteger("Student ID to update: ");
    int index = findStudent(id);

    if (index == -1) {
        throw runtime_error("Student not found.");
    }

    string name = readText("New name: ");
    string department = readText("New department: ");

    students[index].name = name;
    students[index].department = department;

    cout << "Student updated successfully." << endl;
}

void deleteStudent() {
    int id = readInteger("Student ID to delete: ");
    int index = findStudent(id);

    if (index == -1) {
        throw runtime_error("Student not found.");
    }

    students.erase(students.begin() + index);

    cout << "Student deleted successfully." << endl;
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

int main() {
    while (true) {
        displayMenu();

        try {
            int choice = readInteger("Enter your choice: ");

            switch (choice) {
                case 1:
                    addStudent();
                    break;

                case 2:
                    listStudents();
                    break;

                case 3:
                    updateStudent();
                    break;

                case 4:
                    deleteStudent();
                    break;

                case 5:
                    cout << "Exiting the system.\n";
                    return 0;

                default:
                    throw invalid_argument(
                        "Invalid menu choice."
                    );
            }
        } catch (const exception& e) {
            logError(e.what());

            if (!cin) {
                return 1;
            }
        }
    }

    return 0;
}
