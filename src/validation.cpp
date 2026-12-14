#include "validation.hpp"
#include <sstream>
#include <stdexcept>
#include <regex>

using namespace std;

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

string validateText(string value, size_t limit) {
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

