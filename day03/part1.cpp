#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

auto main() -> int {
    auto board = std::vector<std::string>{};
    for (auto row = std::string{}; std::cin >> row; ) {
        board.emplace_back(row);
    }

    auto R = static_cast<int>(board.size());
    auto C = static_cast<int>(board.front().size());

    auto trees = std::vector<std::vector<int>>(R, std::vector<int>{});
    for (auto r = 0; r < R; ++r) {
        for (auto c = 0; c < C; ++c) {
            if (board[r][c] == '#') {
                trees[r].push_back(c);
            }
        }
    }

    auto ans = 0;
    for (auto r = 0; r < R; ++r) {
        auto& treer = trees[r];
        auto T = static_cast<int>(treer.size());
        for (auto tlcorneridx = 0; tlcorneridx < T; ++tlcorneridx) {
            for (auto nxt = tlcorneridx+1; nxt < T; ++nxt) {
                auto gap = treer[nxt]-treer[tlcorneridx];
                if (r+gap < R
                    && board[r+gap][treer[tlcorneridx]] == '#'
                    && board[r+gap][treer[nxt]] == '#'
                ) {
                    ++ans;
                }
            }
        }
    }
    std::cout << ans << '\n';
}
