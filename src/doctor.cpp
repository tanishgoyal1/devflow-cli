#include "devflow/doctor.hpp"

#include <array>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
#define DEVFLOW_POPEN _popen
#define DEVFLOW_PCLOSE _pclose
#else
#include <sys/wait.h>
#define DEVFLOW_POPEN popen
#define DEVFLOW_PCLOSE pclose
#endif

namespace devflow {
namespace {

struct ToolDefinition {
    const char* name;
    const char* executable;
    const char* command;
};

// Commands are constant and never contain user-controlled input.
constexpr std::array<ToolDefinition, 6> tools{{
    {"Git", "git", "git --version 2>&1"},
    {"CMake", "cmake", "cmake --version 2>&1"},
    {"GCC", "g++", "g++ --version 2>&1"},
    {"Clang", "clang++", "clang++ --version 2>&1"},
    {"Python", "python", "python --version 2>&1"},
    {"Node.js", "node", "node --version 2>&1"}
}};

struct CommandResult {
    std::string output;
    int exit_code{-1};
};

[[nodiscard]] CommandResult execute_command(const char* command) {
    CommandResult result;
    FILE* pipe = DEVFLOW_POPEN(command, "r");
    if (pipe == nullptr) {
        return result;
    }

    std::array<char, 256> buffer{};
    while (std::fgets(buffer.data(), static_cast<int>(buffer.size()), pipe) != nullptr) {
        result.output += buffer.data();
    }

    const int status = DEVFLOW_PCLOSE(pipe);
#ifdef _WIN32
    result.exit_code = status;
#else
    if (status != -1 && WIFEXITED(status)) {
        result.exit_code = WEXITSTATUS(status);
    }
#endif
    return result;
}

[[nodiscard]] const char* status_label(CheckStatus status) {
    switch (status) {
        case CheckStatus::pass: return "PASS";
        case CheckStatus::warn: return "WARN";
        case CheckStatus::fail: return "FAIL";
    }
    return "FAIL";
}

} // namespace

std::string extract_version_line(const std::string& output) {
    std::istringstream stream(output);
    std::string line;

    while (std::getline(stream, line)) {
        const auto first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            continue;
        }
        const auto last = line.find_last_not_of(" \t\r\n");
        return line.substr(first, last - first + 1);
    }
    return {};
}

std::vector<ToolCheck> run_environment_checks() {
    std::vector<ToolCheck> results;
    results.reserve(tools.size());

    for (const auto& tool : tools) {
        const CommandResult command_result = execute_command(tool.command);
        const std::string version = extract_version_line(command_result.output);
        const bool available = command_result.exit_code == 0 && !version.empty();

        results.push_back(ToolCheck{
            tool.name,
            tool.executable,
            available ? version : "Not detected",
            available ? CheckStatus::pass : CheckStatus::warn
        });
    }
    return results;
}

int print_doctor_report(const std::vector<ToolCheck>& results) {
    int passed = 0;
    int warnings = 0;
    int failed = 0;

    std::cout << "\nDevFlow Environment Doctor\n";
    std::cout << "==========================\n\n";

    for (const auto& result : results) {
        switch (result.status) {
            case CheckStatus::pass: ++passed; break;
            case CheckStatus::warn: ++warnings; break;
            case CheckStatus::fail: ++failed; break;
        }

        std::cout << '[' << status_label(result.status) << "] "
                  << std::left << std::setw(9) << result.name
                  << result.version << '\n';
    }

    std::cout << "\nSummary: " << passed << " passed, "
              << warnings << " warnings, " << failed << " failed.\n";
    if (warnings > 0) {
        std::cout << "Tip: Install missing tools only if your workflows require them.\n";
    }
    std::cout << '\n';
    return failed;
}

} // namespace devflow
