#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

auto fill_wildcards(std::string const& pattern, std::size_t idx,
                    std::string curr, std::string const& alphabet,
                    std::vector<std::string>& filled) -> void;

auto main() -> int {
    for (auto pattern = std::string{}; std::cin >> pattern; ) {
        auto filled = std::vector<std::string>{};
        auto uniq = std::unordered_set<char>(pattern.begin(), pattern.end());
        auto alphabet = std::string(uniq.begin(), uniq.end());
        fill_wildcards(pattern, 0, std::string{}, alphabet, filled);
        std::cout << "#filled=" << filled.size() << '\n';
    }
}

auto fill_wildcards(std::string const& pattern, std::size_t idx,
                    std::string curr, std::string const& alphabet,
                    std::vector<std::string>& filled) -> void {
    if (idx == pattern.size()) {
        filled.emplace_back(curr);
        return;
    }

    if (pattern[idx] != '?') {
        fill_wildcards(pattern, idx+1,
                       curr+pattern[idx], alphabet,
                       filled);
        return;
    }

    for (auto a : alphabet) {
        fill_wildcards(pattern, idx+1,
                       curr+a, alphabet,
                       filled);
    }
}
