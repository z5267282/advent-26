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

    // debug board
    /*
    for (auto r : board) {
        for (auto c : r) {
            std::cout << c;
        }
        std::cout << '\n';
    }
    */

    auto R = static_cast<int>(board.size());
    auto C = static_cast<int>(board.front().size());

    auto rows = std::vector<std::set<int>>(R, std::set<int>{});
    auto cols = std::vector<std::set<int>>(C, std::set<int>{});

    for (auto r = 0; r < R; ++r) {
        for (auto c = 0; c < C; ++c) {
            if (board[r][c] == '#') {
                rows[r].insert(r);
                cols[c].insert(c);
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

    for (auto rit = rows.begin(); rit != rows.end(); ++rit) {
        for (cit = rit->begin(); cit != rit->end(); ++cit) {
            for (cit_next = std::next(cit); cit_next != rit->end; ++cit_next) {
                auto gap = (*cit_next)-(*cit);
                if (
                    // bot-left


                    && // bot-right
                ) {

                }
            }
        }
    }
}
