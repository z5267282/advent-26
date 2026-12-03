#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

auto rearrange_to_longest(std::string program) -> std::string;
auto solve(std::string program) -> int;

auto main() -> int {
    auto program = std::string{};
    std::cin >> program;
    auto arranged = rearrange_to_longest(program);
    auto ans = solve(arranged);
    std::cout << ans << '\n';
}

auto rearrange_to_longest(std::string program) -> std::string {
    auto away = std::unordered_map<char, int>{{'r', 6},
                                              {'o', 1},
                                              {'y', 2},
                                              {'g', 3},
                                              {'b', 4},
                                              {'v', 5}};

    auto letter = std::unordered_map<int, char>{{6, 'r'},
                                                {1, 'o'},
                                                {2, 'y'},
                                                {3, 'g'},
                                                {4, 'b'},
                                                {5, 'v'}};

    // translate the program into dist away
    auto trans = std::vector<int>{};
    for (auto p : program) {
        trans.push_back(away[p]);
    }

    // rearrange from big to small
    sort(trans.begin(), trans.end(), std::greater<int>());

    // swap the distance aways for their original letters
    auto ans = std::string{};
    for (auto t : trans) {
        ans += letter[t];
    }

    return ans;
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

