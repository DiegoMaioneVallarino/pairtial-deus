#pragma once
#include <deusfx/evaluator.hpp>
#include <deusfx/serialization.hpp>
namespace deusfx {
struct Project { Graph graph; NodeId target; PortId output; };
Result<Project> demo_project();
Result<std::string> encode_project(const Project&);
Result<Project> decode_project(std::string_view);
}
