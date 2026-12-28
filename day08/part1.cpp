#include <algorithm>
#include <iostream>
#include <string>

struct Input { std::string seed; int start, length; };

auto parse(void) -> Input;
auto extend(std::string& curr, int& i) -> void;

auto main(void) -> int {
    auto input = parse();
    auto i = 0;
    while (input.seed.size() < input.start-1+input.length) extend(input.seed, i);
    std::cout << input.seed.substr(input.start-1, input.length) << '\n';
}

auto parse(void) -> Input {
    auto input = Input{};

    auto line = std::string{};
    std::getline(std::cin, line);
    // Seed: *
    //       6
    input.seed = std::string(line.begin()+6, line.end());

    std::getline(std::cin, line);
    // Password start: *
    //                 16
    input.start = std::stoi(std::string(line.begin()+16, line.end()));

    std::getline(std::cin, line);
    // Password length: *
    //                  17
    input.length = std::stoi(std::string(line.begin()+17, line.end()));

    return input;
}

/* extend the reverse of the next i+1 letters from i */
auto extend(std::string& curr, int& i) -> void {
    auto len = i+1;
    auto sub = curr.substr(i, len);
    std::reverse(sub.begin(), sub.end());
    for (auto s : sub) curr += s;
    ++i;
}
