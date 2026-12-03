#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

auto main() -> int {
    auto program = std::string{};
    std::cin >> program;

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
        std::cout << "offset=" << offset << ' ';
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
            std::cout << "gap=" << gap << ' ';
            dist += gap;
            pos += gap;
        }
        std::cout << "final pos=" << pos << '\n';
    }


    std::cout << dist << '\n';
}
