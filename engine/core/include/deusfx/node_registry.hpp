#pragma once
#include "deusfx/data.hpp"
#include <map>
#include <vector>
namespace deusfx {
using OperatorId = Id<struct OperatorTag>;
enum class EvaluationDomain { functional, stateful, stream, task, composition, event, reactive, differentiable };
struct OperatorContract {
    EvaluationDomain domain{EvaluationDomain::functional};
    bool pure{}, deterministic{}, thread_safe{}, differentiable{};
    std::uint64_t scratch_bytes{};
};
struct PortDefinition { PortId id; std::string name; ValueKind type; };
struct ParameterDefinition { std::string name; ValueKind type; Value default_value; };
struct OperatorDescriptor {
    OperatorId id; std::uint32_t version{};
    std::string name, category;
    std::vector<PortDefinition> inputs, outputs;
    std::vector<ParameterDefinition> parameters;
    OperatorContract contract;
};
class NodeRegistry {
    std::map<std::pair<std::string,std::uint32_t>,OperatorDescriptor> entries_;
public:
    Result<OperatorId> add(OperatorDescriptor descriptor);
    std::optional<OperatorDescriptor> find(std::string_view name, std::uint32_t version) const;
    std::optional<OperatorDescriptor> find(OperatorId id, std::uint32_t version) const;
    std::vector<OperatorDescriptor> list() const;
};
NodeRegistry builtin_node_registry();
}
