#pragma once
#include "deusfx/node_registry.hpp"
#include <map>
namespace deusfx {
struct NodeInstance { NodeId id; OperatorDescriptor descriptor; std::map<std::string,Value> parameters; };
struct Edge { NodeId source; PortId output; NodeId target; PortId input; bool operator==(const Edge&) const = default; };
class Graph {
    NodeRegistry registry_;
    struct State { std::vector<NodeInstance> nodes; std::vector<Edge> edges; };
    State state_;
    std::vector<State> undo_, redo_;
    std::size_t limit_;
    void publish(State next);
public:
    explicit Graph(NodeRegistry registry = builtin_node_registry(), std::size_t history_limit=128): registry_(std::move(registry)), limit_(history_limit) {}
    Result<NodeId> restore_node(NodeId id, std::string_view name, std::uint32_t version=1);
    Result<NodeId> add_node(std::string_view name, std::uint32_t version=1);
    Result<bool> remove_node(NodeId id);
    Result<bool> connect(Edge edge);
    Result<bool> disconnect(Edge edge);
    Result<bool> set_parameter(NodeId id, std::string_view name, Value value);
    Result<bool> undo();
    Result<bool> redo();
    const std::vector<NodeInstance>& nodes() const noexcept { return state_.nodes; }
    const std::vector<Edge>& edges() const noexcept { return state_.edges; }
    Result<std::vector<NodeId>> topological_order() const;
    Result<std::vector<NodeId>> downstream(NodeId id) const;
};
}
