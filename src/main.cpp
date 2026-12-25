#include "devflow/doctor.hpp"

#include <iostream>
#include <string_view>

namespace {
constexpr std::string_view version = "0.1.0";

void print_help() {
    std::cout
        << "DevFlow - Developer Productivity Toolkit\n\n"
        << "Usage: devflow <command>\n\n"
        << "Commands:\n"
        << "  doctor       Inspect common developer tools on PATH\n"
        << "  help         Show this help message\n"
        << "  version      Show the current version\n\n"
        << "Options:\n"
        << "  -h, --help       Show help\n"
        << "  -v, --version    Show version\n";
}
} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_help();
        return 0;
    }

    const std::string_view command{argv[1]};
    if (command == "help" || command == "--help" || command == "-h") {
        print_help();
        return 0;
    }
    if (command == "version" || command == "--version" || command == "-v") {
        std::cout << "DevFlow v" << version << '\n';
        return 0;
    }
    if (command == "doctor") {
        const auto results = devflow::run_environment_checks();
        return devflow::print_doctor_report(results) == 0 ? 0 : 1;
    }

    std::cerr << "Error: unknown command '" << command << "'.\n"
              << "Run 'devflow --help' to see available commands.\n";
    return 2;
}
