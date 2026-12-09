#include <deusfx/core.hpp>
#include <iostream>
int main(int argc, char** argv) {
    using namespace deusfx;
    const std::string_view arg = argc == 2 ? argv[1] : "";
    if (argc == 1 || arg == "--help") {
        std::cout << "Pairtial DeusFX\nUsage: deusfx-cli [--help|--version|--self-test]\n";
        return 0;
    }
    if (arg == "--version") { std::cout << "Pairtial DeusFX " << version() << '\n'; return 0; }
    if (arg == "--self-test") {
        auto result = self_check();
        if (auto* error = std::get_if<Error>(&result)) { log(std::cerr, Severity::error, error->message); return 1; }
        log(std::cout, Severity::info, "Core bootstrap check passed (CPU)");
        return 0;
    }
    log(std::cerr, Severity::error, "Invalid arguments; use --help");
    return 2;
}
