#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

auto fill_wildcards(std::string const& pattern, std::size_t idx, std::string curr, std::string const& alphabet,
                    std::vector<std::string>& filled) -> void;
auto solve(std::string const& fill, std::string const& alphabet) -> std::size_t;

auto main() -> int {
    auto const DB = false;

    auto total = std::size_t{0};
    for (auto pattern = std::string{}; std::cin >> pattern; ) {
        if (pattern == std::string(pattern.size(), '?')) {
            // answer is 1
            ++total;
            continue;
        }

        auto filled = std::vector<std::string>{};
        auto uniq = std::unordered_set<char>(pattern.begin(), pattern.end());
        uniq.erase('?');
        auto alphabet = std::string(uniq.begin(), uniq.end());
        fill_wildcards(pattern, 0, std::string{}, alphabet, filled);

        auto subans = pattern.size();
        for (auto const& fill : filled) {
            subans = std::min(subans, solve(fill, alphabet));
        }
        if (DB) std::cout << pattern << '=' << subans << '\n';
        total += subans;
    }

    if (DB) std::cout << '\n';
    std::cout << "total=" << total << '\n';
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

auto solve(std::string const& fill, std::string const& alphabet) -> std::size_t {
    auto ans = fill.size();
    for (auto i = std::size_t{0}; i < fill.size(); ++i) {
        for (auto j = i+1; j < fill.size(); ++j) {
            auto pattern = fill.substr(j);

            auto lookup = std::string{};
            for (auto _ = 0; _ < 1 + fill.size()/pattern.size() + 1; ++_) {
                lookup += pattern;
            }

            // only look at an index where you can fit the pattern
            for (auto p = std::size_t{0}; p < lookup.size()-fill.size(); ++p) {
                if (lookup.find(fill, p) != std::string::npos) {
                    ans = std::min(ans, pattern.size());
                }
            }
        }
    }
    return ans;
}
