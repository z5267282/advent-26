/*
 * parse into Button
 * Button(std::string raw);
 * virtual press() -> int;
 *
 * backtrack on all button options and run press()
 * keep track of all options
*/

#include <ios>
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>

class Button {
public:
    virtual ~Button() = default;
    auto virtual press(int screen) -> int = 0;
};

class ArithmeticButton: public Button {
public:
    ArithmeticButton(int input):
        input_{input} {}

protected:
    int input_;
};

// [A]
class NumberButton: public ArithmeticButton {
public:
    NumberButton(int input):
        ArithmeticButton(input) {}

    auto press(int screen) -> int override {
        if (screen == 0) {
            return input_;
        }

        auto ss = std::stringstream{};
        ss >> screen;
        auto chars = std::string{ss.str()};
        chars.push_back('0' + input_);
        return std::stoi(chars);
    }

};

// [*A]
class MultiplyButton: public ArithmeticButton {
public:
    MultiplyButton(int input):
        ArithmeticButton(input) {}

    auto press(int screen) -> int override {
        return screen*input_;
    }
};

// [/A]
class DivideButton: public ArithmeticButton {
public:
    DivideButton(int input):
        ArithmeticButton(input) {}

    auto press(int screen) -> int override {
        return screen/input_;
    }
};

// [A->B]
// annoying if A or B are more than 1 character long
//   - not the case for part 1
class ReplaceButton: public Button {
public:
    ReplaceButton(char a, char b):
        a_{a}, b_{b} {}

    auto press(int screen) -> int override {
        auto ss = std::stringstream{};
        ss >> screen;
        auto chars = std::string{ss.str()};

        for (auto it = chars.begin(); it != chars.end(); ++it) {
            if (*it == a_) {
                *it = b_;
            }
        }
        return std::stoi(chars);
    }
private:
    char a_;
    char b_;
};

// [oct]
class OctalButton: public Button {
public:
    auto press(int screen) -> int override {
        auto ss = std::stringstream{};
        ss >> std::oct >> screen;
        return std::stoi(ss.str());
    }
};


// [bksp]
class BreakSepButton: public Button {
public:
    auto press(int screen) -> int override {
        if (screen < 10) {
            return 0;
        }

        auto ss = std::stringstream{};
        ss >> screen;
        auto chars = std::string{ss.str()};
        chars.pop_back();
        return std::stoi(chars);
    }
};

auto button_factory(std::string input) -> std::unique_ptr<Button> {
    if (input == "[oct]") return std::make_unique<OctalButton>();
    if (input == "[bksp]") return std::make_unique<BreakSepButton>();

    // must be arithmetic
    if (input[1] == '*') return std::make_unique<MultiplyButton>(input[2]-'0');
    if (input[1] == '/') return std::make_unique<DivideButton>(input[2]-'0');
    if (input[2] == '-' && input[3] == '>') return std::make_unique<ReplaceButton>(input[1], input[4]);
    return std::make_unique<NumberButton>(input[1]-'0');
}

auto parse(std::string const& input) -> std::vector<std::unique_ptr<Button>> {
    auto buttons = std::vector<std::unique_ptr<Button>>{};
    auto stream = std::stringstream(input);
    for (auto input = std::string{};
         stream >> input;
         buttons.emplace_back(button_factory(input))) {}
    return buttons;
}

auto main() -> int {
    auto input = std::string{};
    std::cin >> input;
    std::cout << '"' << input << '"' << '\n';
    auto buttons = parse(input);
    for (auto const& b : buttons) {
        std::cout << b->press(0) << '\n';
    }
}
