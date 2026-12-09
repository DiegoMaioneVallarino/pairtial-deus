#pragma once
#include <string_view>
#include <string>
#include <variant>
#include <ostream>
namespace deusfx {
enum class ErrorCode { invalid_argument, internal_error };
struct Error { ErrorCode code; std::string message; };
template<class T> using Result = std::variant<T, Error>;
enum class Severity { info, warning, error };
std::string_view version() noexcept;
Result<int> self_check();
void log(std::ostream& out, Severity severity, std::string_view message);
}
