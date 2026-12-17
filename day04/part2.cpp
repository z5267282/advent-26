#include <iostream>
#include <string>

auto can_do(std::string barcode, int N, int r) -> bool;

auto main() -> int {
    auto barcode = std::string{};
    for (auto curr = std::string{}; std::cin >> curr; barcode += curr) {}

    auto N = static_cast<int>(barcode.size());
    auto ans = N;

    for (auto r = 1; r < N; ++r) {
        if (can_do(barcode, N, r)) {
            ans = r;
            break;
        }
    }

    std::cout << ans << '\n';
}

auto can_do(std::string barcode, int N, int r) -> bool {
    for (auto l = 0; r < N; ++l, ++r) {
        if (barcode[l] == '?' && barcode[r] != '?') {
            barcode[l] = barcode[r];
        } else if (barcode[l] != '?' && barcode[r] == '?') {
            barcode[r] = barcode[l];
        }
        // neither l nor r are wildcards
        else {
            if (barcode[l] != barcode[r]) {
                return false;
            }
        }
    }
    return true;
}
