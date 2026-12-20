#pragma once

#include <vector>
#include <memory_resource>
#include <random>
#include <cstdint>
#include <memory>

using Value = std::uint64_t;

inline std::vector<Value> make_base(std::size_t n = 100000) {
    std::srand(42); // seed
    std::vector<Value> v(n);
    for (auto& x : v) x = static_cast<Value>(std::rand() % 100000);
    return v;
}

inline std::vector<Value> make_keys(std::size_t n = 1000) {
    std::srand(7);
    std::vector<Value> k(n);
    for (auto& x : k) x = static_cast<Value>(std::rand() % 100000);
    return k;
}
