#ifndef DEVFLOW_DOCTOR_HPP
#define DEVFLOW_DOCTOR_HPP

#include <string>
#include <vector>

namespace devflow {

enum class CheckStatus {
    pass,
    warn,
    fail
};

struct ToolCheck {
    std::string name;
    std::string executable;
    std::string version;
    CheckStatus status;
};

// Returns the first non-empty output line, with surrounding whitespace removed.
[[nodiscard]] std::string extract_version_line(const std::string& output);

// Checks common developer tools available on PATH.
[[nodiscard]] std::vector<ToolCheck> run_environment_checks();

// Prints a human-readable summary. Returns the number of failed checks.
[[nodiscard]] int print_doctor_report(const std::vector<ToolCheck>& results);

} // namespace devflow

#endif // DEVFLOW_DOCTOR_HPP
