#include <iostream>
#include <iterator>
#include <set>
#include <vector>

auto main() -> int {
    auto board = std::vector<std::vector<char>>{};
    for (auto line = std::string{}; std::cin >> line; ) {
        auto row = std::vector<char>{};
        for (auto c : line) {
            row.push_back(c);
        }
        board.emplace_back(row);
    }

    auto R = static_cast<int>(board.size());
    auto C = static_cast<int>(board.front().size());

    auto rows = std::vector<std::set<int>>(R, std::set<int>{});

    for (auto r = 0; r < R; ++r) {
        for (auto c = 0; c < C; ++c) {
            if (board[r][c] == '#') {
                rows[r].insert(r);
            }
        }
    }


    /*
#...#
.....
..#.#
.....
#.#.#

rows=[{0,4},
      {},
      {2,4},
      {},
      {0,2,4}]
        
cols=[{0,4},
      {},
      {}
      {2,4}
      {0,2,4}]

r=0, rows[r]={0,4}

c=
    */

    for (auto r = 0; r < R; ++r) {
        std::cout << r << '=';
        for (auto c : rows[r]) {
            std::cout << c << ',';
        }
        std::cout << '\n';
    }

    auto ans = 0;

    for (auto r = 0; r < R; ++r) {
        auto& tiles = rows[r];
        for (auto cit = tiles.begin(); cit != tiles.end(); ++cit) {
            for (auto citnext = std::next(cit); citnext != tiles.end(); ++ citnext) {
                auto gap = (*citnext)-(*cit);
                if (
                    r+gap < R 
                    // bot-left
                    && rows[r+gap].contains(*cit)
                    // bot-right
                    && rows[r+gap].contains(*citnext)
                ) {
                    ++ans;
                }
            }
        }
    }

    std::cout << ans << '\n';
}
