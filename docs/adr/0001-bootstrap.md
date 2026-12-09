# ADR 0001: Dependency-free bootstrap
Status: proposed. Use C++20, CMake, Ninja, static core and CLI. Standard library Result variant and synchronized logging are temporary minimal implementations. Keep Qt, Vulkan and third-party dependencies outside the bootstrap. No stable ABI is promised.
