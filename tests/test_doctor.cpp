#include "devflow/doctor.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {
void expect_equal(const std::string& actual, const std::string& expected,
                  const char* test_name) {
    if (actual != expected) {
        std::cerr << "FAILED: " << test_name << "\nExpected: [" << expected
                  << "]\nActual:   [" << actual << "]\n";
        std::exit(EXIT_FAILURE);
    }
}
}

int main() {
    expect_equal(devflow::extract_version_line("git version 2.48.1\n"),
                 "git version 2.48.1", "extract first line");
    expect_equal(devflow::extract_version_line("\r\n  Python 3.13.0  \r\n"),
                 "Python 3.13.0", "skip blank lines and trim whitespace");
    expect_equal(devflow::extract_version_line(""), "", "empty output");
    expect_equal(devflow::extract_version_line("\n\r\n"), "", "blank output");

    const std::vector<devflow::ToolCheck> checks{
        {"Git", "git", "git version 2.0", devflow::CheckStatus::pass},
        {"Python", "python", "Not detected", devflow::CheckStatus::warn}
    };
    if (devflow::print_doctor_report(checks) != 0) {
        std::cerr << "FAILED: report should return zero failed checks\n";
        return EXIT_FAILURE;
    }

    std::cout << "All DevFlow tests passed.\n";
    return EXIT_SUCCESS;
}
