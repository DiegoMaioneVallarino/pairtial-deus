#include <deusfx/core.hpp>
#include <deusfx/version.hpp>
#include <syncstream>
namespace deusfx {
std::string_view version() noexcept { return DEUSFX_VERSION; }
Result<int> self_check() {
    if (version().empty()) return Error{ErrorCode::internal_error, "Missing version"};
    return 0;
}
void log(std::ostream& out, Severity severity, std::string_view message) {
    const auto label = severity == Severity::info ? "INFO" : severity == Severity::warning ? "WARN" : "ERROR";
    std::osyncstream(out) << '[' << label << "] " << message << '\n';
}
}
