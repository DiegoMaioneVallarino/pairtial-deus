#include <deusfx/core.hpp>
#include <sstream>
int main() {
    using namespace deusfx;
    if (version() != "0.0.12-dev") return 1;
    if (!std::holds_alternative<int>(self_check())) return 2;
    Result<int> error = Error{ErrorCode::invalid_argument, "invalid"};
    if (std::get<Error>(error).code != ErrorCode::invalid_argument) return 3;
    std::ostringstream out;
    log(out, Severity::warning, "test");
    if (out.str() != "[WARN] test\n") return 4;
    return 0;
}
