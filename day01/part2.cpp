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

    auto it = by_freq.begin();
    auto lo1 = (it++)->second;
    auto lo2 = (it++)->second;
    auto lo3 = it->second;

    auto answer = lo1*lo2*lo3;
    std::cout << lo1 << '*' << lo2 << '*' << lo3 << '=' << answer << '\n';
}
