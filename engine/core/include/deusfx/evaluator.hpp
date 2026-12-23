#pragma once
#include "deusfx/graph.hpp"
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
struct EvaluationResult { Value value; std::size_t evaluated_nodes; };
Result<EvaluationResult> evaluate(const Graph& graph, NodeId target, PortId output,
    const ExecutionRegistry& registry = builtin_execution_registry());
}
