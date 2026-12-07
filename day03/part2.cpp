#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
#include <utility>
#include <vector>

/**
    Naive solution: try all combinations of four points
*/
auto main() -> int {
    auto const DB = false;


    using Point = std::pair<int, int>;
    // will sort by top to bot row, l to r col
    auto trees = std::set<Point>{};
    auto R = 0, C = 0;
    for (auto row = std::string{}; std::cin >> row; ) {
        C = static_cast<int>(row.size());
        for (auto c = 0; c < C; ++c) {
            if (row[c] == '#') {
                trees.emplace(R, c);
            }
        }
        ++R;
    }

    auto ans = 0;

    // consider tr as the top-most+left-most corner of a square
    for (auto p1it = trees.begin(); p1it != trees.end(); ++p1it) {
        auto seen = std::set<Point>{};
        auto [y1, x1] = *p1it;
        for (auto p2it = std::next(p1it); p2it != trees.end(); ++p2it) {
            // point q already part of a seen square
            if (seen.contains(*p2it)) {
                continue;
            }

            auto p2 = *p2it;
            auto [y2, x2] = p2;
            auto dy = y2-y1, dx = std::abs(x2-x1);

            auto consider_square = [&trees, &seen, p2, &ans](int y3, int x3, int y4, int x4) -> void {
                auto p3 = Point{y3, x3}, p4 = Point{y4, x4};
                if (trees.contains(p3) && trees.contains(p4)) {
                    seen.emplace(p2);
                    seen.emplace(p3);
                    seen.emplace(p4);
                    ++ans;
                    if (DB) std::cout << "  considered " << y3 << ',' << x3 << ' ' << y4 << ',' << x4 << " as a point\n";
                }
            };

            // square with top row
            if (y1 == y2) {
                if (DB) std::cout << "square with top row p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                auto gap = dx, row = y1;
                consider_square(row+gap, x1, row+gap, x2);
            }
            // rhombus with p in top-left
            else if (x2 < x1) {
                if (DB) std::cout << "top-left rhombus with p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                consider_square(y1+dx, x1+dy, y2+dx, x2+dy);
            }
            // rhombus with p in top-right
            else if (x2 > x1) {
                if (DB) std::cout << "top-right rhombus p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                consider_square(y1+dx, x1-dy, y2+dx, x2-dy);
            }
            // square with left column
            else {
                if (DB) std::cout << "square with left col p1, p2 " << y1 << ',' << x1 << ' ' << y2 << ',' << x2 << '\n';
                auto gap = dy, col = x1;
                consider_square(y1, col+gap, y2, col+gap);
            }
        }
    }

    std::cout << ans << '\n';
}
