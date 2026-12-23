#pragma once
#include <deusfx/data.hpp>
#include <deusfx/buffer.hpp>
#include <filesystem>
namespace deusfx::serialization {
// Version 1: ASCII records, fixed-width hexadecimal IEEE754 bits and byte strings.
inline constexpr std::size_t max_bytes = 64 * 1024 * 1024;
std::string encode(const Value& value);
Result<Value> decode(std::string_view text);
std::string encode_uuid(const Uuid& id);
Result<Uuid> decode_uuid(std::string_view text);
std::string encode_buffer(const TypedBuffer<double>& buffer);
Result<TypedBuffer<double>> decode_buffer(std::string_view text, std::shared_ptr<MemoryBudget> budget = std::make_shared<MemoryBudget>());
Result<int> save_atomic(const std::filesystem::path& path, std::string_view bytes);
Result<std::string> load(const std::filesystem::path& path);
}
