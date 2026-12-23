#pragma once
#include "deusfx/data.hpp"
#include <map>
#include <vector>
#include <cstddef>
namespace deusfx {
// A command assigns a value or removes a key.
struct Edit { std::string key; std::optional<Value> value; };
struct Change { std::string key; std::optional<Value> before, after; };
class TransactionEngine {
public:
    using State = std::map<std::string, Value>;
    using Validator = std::function<bool(const State&)>;
    explicit TransactionEngine(std::size_t history_limit = 128, Validator validator = {});
    Result<std::size_t> commit(const std::vector<Edit>& edits);
    Result<std::size_t> undo();
    Result<std::size_t> redo();
    const State& state() const noexcept { return state_; }
    std::size_t undo_count() const noexcept { return undo_.size(); }
    std::size_t redo_count() const noexcept { return redo_.size(); }
    const std::vector<Change>& last_changes() const noexcept { return changes_; }
private:
    struct Entry { State before, after; std::vector<Change> changes; };
    State state_;
    std::vector<Entry> undo_, redo_;
    std::vector<Change> changes_;
    std::size_t limit_;
    Validator validator_;
    bool busy_ = false;
    Result<std::size_t> replay(bool reverse);
};
}
