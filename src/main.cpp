#include <libpq-fe.h>
#include <memory>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include <iomanip>
#include <cstdlib>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
};

void logError(const string& message) {
    const char* path = getenv("SIS_LOG_FILE");
    ofstream logFile(path ? path : "error.log", ios::app);

    time_t now = time(nullptr);
    tm* timestamp = localtime(&now);

    if (logFile) {
        if (timestamp) {
            logFile << put_time(timestamp, "%Y-%m-%d %H:%M:%S");
        }
        logFile << " [ERROR] " << message << endl;
    } else {
        cerr << "Warning: Log file could not be opened." << endl;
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

int readStudentID(const string& prompt) {
    int id = readInteger(prompt);

    if (id <= 0) {
        throw invalid_argument("ID must be positive.");
    }

    return id;
}

string readText(const string& prompt) {
    cout << prompt;

    string value;

    if (!getline(cin, value)) {
        throw runtime_error("Input closed.");
    }

    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        throw invalid_argument("Input cannot be empty.");
    }

    size_t last = value.find_last_not_of(" \t\r\n");
    value = value.substr(first, last - first + 1);

    if (value.size() > 100) {
        throw invalid_argument("Input cannot exceed 100 bytes.");
    }

    if (value.find('\0') != string::npos) {
        throw invalid_argument("Invalid character in input.");
    }

    return value;
}

using Connection = unique_ptr<PGconn, decltype(&PQfinish)>;
using Result = unique_ptr<PGresult, decltype(&PQclear)>;

Connection connectDatabase() {
    Connection conn(PQconnectdb(""), PQfinish);

    if (!conn || PQstatus(conn.get()) != CONNECTION_OK) {
        throw runtime_error("Database connection failed.");
    }

    return conn;
}

Result executeSQL(PGconn* conn,
                  const char* sql,
                  int count = 0,
                  const char* const* params = nullptr) {

    Result res(
        PQexecParams(conn, sql, count, nullptr,
                     params, nullptr, nullptr, 0),
        PQclear
    );

    if (!res) {
        throw runtime_error("Database query failed.");
    }

    auto status = PQresultStatus(res.get());

    if (status != PGRES_COMMAND_OK &&
        status != PGRES_TUPLES_OK) {
        throw runtime_error(PQresultErrorMessage(res.get()));
    }

    return res;
}

class Transaction {
private:
    PGconn* conn;
    bool active;

public:
    explicit Transaction(PGconn* connection)
        : conn(connection), active(false) {
        executeSQL(conn, "BEGIN");
        active = true;
    }

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    void commit() {
        executeSQL(conn, "COMMIT");
        active = false;
    }

    ~Transaction() noexcept {
        if (active) {
            PGresult* result = PQexec(conn, "ROLLBACK");

            if (result) {
                PQclear(result);
            }
        }
    }
};

void addStudent() {
    int id = readStudentID("Student ID: ");
    string name = readText("Student name: ");
    string department = readText("Department: ");
    string sid = to_string(id);

    auto conn = connectDatabase();
    Transaction transaction(conn.get());

    const char* params[] = {
        sid.c_str(),
        name.c_str(),
        department.c_str()
    };

    auto res = executeSQL(
        conn.get(),
        "INSERT INTO students (id, name, department) "
        "VALUES ($1, $2, $3) "
        "ON CONFLICT (id) DO NOTHING",
        3, params
    );

    if (string(PQcmdTuples(res.get())) == "0") {
        throw invalid_argument("Student ID already exists.");
    }

    transaction.commit();

    cout << "Student added successfully." << endl;
}

void listStudents() {
    auto conn = connectDatabase();

    auto res = executeSQL(
        conn.get(),
        "SELECT id, name, department "
        "FROM students ORDER BY id"
    );

    int rows = PQntuples(res.get());

    if (rows == 0) {
        cout << "No student records found." << endl;
        return;
    }

    cout << "\n--- Student Records ---\n";

    for (int i = 0; i < rows; i++) {
        cout << "ID: " << PQgetvalue(res.get(), i, 0) << endl;
        cout << "Name: " << PQgetvalue(res.get(), i, 1) << endl;
        cout << "Department: " << PQgetvalue(res.get(), i, 2) << endl;
        cout << "------------------------\n";
    }
}

void updateStudent() {
    int id = readStudentID("Student ID to update: ");
    string name = readText("New name: ");
    string department = readText("New department: ");
    string sid = to_string(id);

    auto conn = connectDatabase();
    Transaction transaction(conn.get());

    const char* params[] = {
        name.c_str(),
        department.c_str(),
        sid.c_str()
    };

    auto res = executeSQL(
        conn.get(),
        "UPDATE students SET name = $1, "
        "department = $2 WHERE id = $3",
        3, params
    );

    if (string(PQcmdTuples(res.get())) == "0") {
        throw runtime_error("Student not found.");
    }

    transaction.commit();

    cout << "Student updated successfully." << endl;
}

void deleteStudent() {
    int id = readStudentID("Student ID to delete: ");
    string sid = to_string(id);

    auto conn = connectDatabase();
    Transaction transaction(conn.get());

    const char* params[] = {sid.c_str()};

    auto res = executeSQL(
        conn.get(),
        "DELETE FROM students WHERE id = $1",
        1, params
    );

    if (string(PQcmdTuples(res.get())) == "0") {
        throw runtime_error("Student not found.");
    }

    transaction.commit();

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
                    throw invalid_argument("Invalid menu choice.");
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
