#pragma once
#include "deusfx/graph.hpp"
#include <list>
#include <stop_token>
namespace deusfx {
using NamedValues = std::map<std::string, Value>;
struct EvaluationContext { NodeId node; const NamedValues& inputs; const NamedValues& parameters; };
using OperatorFunction = std::function<Result<NamedValues>(const EvaluationContext&)>;
class ExecutionRegistry {
    struct Entry { OperatorId id; std::uint32_t version; OperatorFunction function; };
    std::vector<Entry> entries_;
public:
    Result<bool> add(OperatorId id, std::uint32_t version, OperatorFunction function);
    const OperatorFunction* find(OperatorId id, std::uint32_t version) const;
};
ExecutionRegistry builtin_execution_registry();
struct EvaluationResult { Value value; std::size_t evaluated_nodes; std::size_t cache_hits{}; };
// Session-local, serial evaluator. Budget counts canonical key and output bytes.
class EvaluationCache {
    struct Entry { std::string key; NamedValues values; std::size_t bytes; };
    std::list<Entry> entries_;
    std::size_t limit_, used_{};
public:
    explicit EvaluationCache(std::size_t limit=1024*1024):limit_(limit) {}
    std::optional<NamedValues> lookup(const std::string& key);
    void store(std::string key, NamedValues values);
    std::size_t bytes() const noexcept { return used_; }
    void clear() noexcept { entries_.clear(); used_=0; }
};
// Owns an immutable registry snapshot, preventing reuse across implementation changes.
class EvaluationSession {
    ExecutionRegistry registry_;
    EvaluationCache cache_;
public:
    explicit EvaluationSession(std::size_t budget=1024*1024, ExecutionRegistry registry=builtin_execution_registry()):registry_(std::move(registry)),cache_(budget) {}
    Result<EvaluationResult> run(const Graph&, NodeId, PortId, std::stop_token stop={});
    std::size_t cache_bytes() const noexcept { return cache_.bytes(); }
    void clear() noexcept { cache_.clear(); }
};
Result<EvaluationResult> evaluate(const Graph& graph, NodeId target, PortId output,
    const ExecutionRegistry& registry = builtin_execution_registry());
}
