#include "validation.hpp"
#include <iostream>
#include <stdexcept>
#include <functional>
#include <string>

using namespace std;

void require(bool condition) {
    if (!condition) {
        throw runtime_error("Unexpected result.");
    }
}

void expectInvalid(function<void()> action) {
    try {
        action();
    } catch (const invalid_argument&) {
        return;
    }
    throw runtime_error("Expected invalid_argument.");
}

int main() {
    int passed = 0;
    int failed = 0;

    auto test = [&](const string& name,
                    function<void()> action) {
        try {
            action();
            cout << "[PASS] " << name << '\n';
            passed++;
        } catch (const exception& e) {
            cout << "[FAIL] " << name
                 << ": " << e.what() << '\n';
            failed++;
        }
    };

    test("Valid integer", [] {
        require(parseInteger("1001") == 1001);
    });

    test("Invalid integer", [] {
        expectInvalid([] { parseInteger("abc"); });
    });

    test("Integer with extra characters", [] {
        expectInvalid([] { parseInteger("12abc"); });
    });

    test("Valid student ID", [] {
        require(validateID("1001") == 1001);
    });

    test("Negative student ID", [] {
        expectInvalid([] { validateID("-5"); });
    });

    test("Zero student ID", [] {
        expectInvalid([] { validateID("0"); });
    });

    test("Text whitespace trimming", [] {
        require(validateText("  Ali  ") == "Ali");
    });

    test("Empty text", [] {
        expectInvalid([] { validateText(""); });
    });

    test("Whitespace-only text", [] {
        expectInvalid([] { validateText("   "); });
    });

    test("Text length limit", [] {
        expectInvalid([] {
            validateText(string(101, 'A'));
        });
    });

    test("Valid email", [] {
        require(validateEmail("ali@school.edu")
                == "ali@school.edu");
    });

    test("Invalid email", [] {
        expectInvalid([] { validateEmail("ali123"); });
    });

    cout << "\nPassed: " << passed << '\n';
    cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
