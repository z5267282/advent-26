#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

auto solve(std::string program) -> int;

auto main() -> int {
    auto program = std::string{};
    std::cin >> program;
    std::cout << "read string has length=" << program.size()
              << ", last letter=" << program.back()
              << '\n';

    auto away = std::unordered_map<char, int>{{'r', 6},
                                              {'o', 1},
                                              {'y', 2},
                                              {'g', 3},
                                              {'b', 4},
                                              {'v', 5}};

    std::sort(program.begin(), program.end(), [&away](char a, char b) {
        // std::cout << "a=" << static_cast<int>(a) << ", b=" << static_cast<int>(b) << '\n';
        auto l = away.at(a), r = away.at(b);
        return !(l < r);
    });
    auto ans = solve(program);

    std::cout << "arranged=" << program << " ans=" << ans << '\n';
}

auto solve(std::string program) -> int {
    auto offsets = std::unordered_map<char, int>{{'r', 0},
                                                 {'o', 1},
                                                 {'y', 2},
                                                 {'g', 3},
                                                 {'b', 4},
                                                 {'v', 5}};
    auto dist = 0;
    // mod 6
    auto pos = 0;
    for (auto p : program) {
        auto offset = offsets[p];
        // wrap around needed
        if (offset - pos < 0) {
            // pos > offset, so first move pos to end, and then wrap by offset
            auto gap = (6 - pos) + offset;
            dist += gap;
            pos += gap;
            pos %= 6;
        }
        // same letter
        else if (offset == pos) {
            dist += 6;
        } else {
            auto gap = offset - pos;
            dist += gap;
            pos += gap;
        }
    }

    return dist;
}

