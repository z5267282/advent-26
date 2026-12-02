#include <fstream>
#include <iostream>
#include <set>
#include <unordered_map>
#include <utility>

auto main() -> int {
    auto stream = std::ifstream("input.txt");
    auto freq = std::unordered_map<int, int>{};
    for (auto id = int{}; stream >> id; ) {
        ++freq[id];
    }

    // (freq, val)
    auto by_freq = std::set<std::pair<int, int>>{};
    for (auto [id, f] : freq) {
        by_freq.emplace(f, id);
    }

    auto it = by_freq.rbegin();
    auto hi1 = (it++)->second;
    auto hi2 = (it++)->second;
    auto hi3 = it->second;

    auto answer = hi1*hi2*hi3;
    std::cout << hi1 << '*' << hi2 << '*' << hi3 << '=' << answer << '\n';
}
