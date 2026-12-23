#include <iostream>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

auto DEBUG = false;

using Key = std::string;
// (x, y)
using Point = std::pair<int, int>;
// forward declare to allow us to make an alias
class Location;
using Locations = std::unordered_map<Key, std::unique_ptr<Location>>;

class Location {
public:
    virtual ~Location() = default;
    virtual auto locate(Locations const& locations) -> Point = 0;
};

class KnownLocation: public Location {
public:
    KnownLocation(int x, int y): point_{x, y} {}
    virtual auto locate(Locations const&) -> Point override { return point_; }
private:
    Point point_;
};

class FromLocation: public Location {
public:
    FromLocation(int dx, int dy, Key const& src):
        dx_{dx}, dy_{dy}, src_{src} {}
    virtual auto locate(Locations const& locations) -> Point override {
        auto [x, y] = locations.at(src_)->locate(locations);
        return Point{x+dx_, y+dy_};
    }
private:
    int dx_, dy_; Key src_;
};

class BetweenLocation: public Location {
public:
    BetweenLocation(Key k1, Key k2): k1_{k1}, k2_{k2} {}
    virtual auto locate(Locations const& locations) -> Point override {
        if (DEBUG) std::cout << "locating a BetweenLocation with k1,k2="
                             << k1_ << ',' << k2_ << '\n';

        auto [x1, y1] = locations.at(k1_)->locate(locations);
        auto [x2, y2] = locations.at(k2_)->locate(locations);
        return Point{(x1+x2)/2, (y1+y2)/2};
    }
private:
    Key k1_, k2_;
};

class Factory {
public:
    auto create(std::string const& line) -> std::pair<Key,
                                                      std::unique_ptr<Location>> {
        if (DEBUG) std::cout << "parsing line=" << line << '\n';

        // Y is -2,+8 from X
        if (line.find(" from ") != std::string::npos) {

            auto ltok_pos = line.find(" is ");
            auto key = Key{line.substr(0, ltok_pos)};

            auto rtok_pos = line.find(" from ");
            // too hard to use substr because [l,r) range needed
            auto it = line.begin();
            auto [dx, dy] = parse_int_pair(std::string(it+ltok_pos+4,
                                                       it+rtok_pos));
            
            auto src = Key{line.substr(rtok_pos+6)};

            if (DEBUG) std::cout << "  key=" << key << '\n';
            if (DEBUG) std::cout << "  created a FromLocation "
                                 << "dx,dy=" << dx << ',' << dy
                                 << " src=" << src << '\n';

            return {key, std::make_unique<FromLocation>(dx, dy, src)};
        }

        // Z is between X and Y
        if (line.find(" is between ") != std::string::npos) {
            auto ltok_pos = line.find(" is between ");
            auto key = Key{line.substr(0, ltok_pos)};

            auto it = line.begin();
            auto rtok_pos = line.find(" and ");
            auto k1 = Key{std::string(it+ltok_pos+12, it+rtok_pos)};
            auto k2 = Key{line.substr(rtok_pos+5)};

            if (DEBUG) std::cout << "  key=" << key << '\n';
            if (DEBUG) std::cout << "  created a BetweenLocation "
                                 << "k1,k2=" << k1 << ',' << k2 << '\n';

            return {key, std::make_unique<BetweenLocation>(k1, k2)};
        }

        // X is at 123,456
        auto tok_pos = line.find(" is at ");
        auto key = Key{line.substr(0, tok_pos)};
        auto [x, y] = parse_int_pair(line.substr(tok_pos+7));

        if (DEBUG) std::cout << "  key=" << key << '\n';
        if (DEBUG) std::cout << "  created a KnownLocation "
                             << "x,y=" << x << ',' << y << '\n';

        return {key, std::make_unique<KnownLocation>(x, y)};
    }

private:
    /* Parse a separated pair of numbers a,b.
     * It may not necessarily be a Point. */
    auto parse_int_pair(std::string const& raw) -> std::pair<int, int> {
        auto reader = std::stringstream(raw);
        auto buff = std::string{};

        std::getline(reader, buff, ',');
        auto x = std::stoi(buff);
        std::getline(reader, buff, ',');
        auto y = std::stoi(buff);

        return {x, y};
    }
};

auto main(int argc, char* argv[]) -> int {
    DEBUG = argc >= 2 && argv[1] == std::string{"--debug"};

    auto locations = Locations{};
    auto factory = Factory{};

    for (auto line = std::string{}; std::getline(std::cin, line); ) {
        locations.emplace(factory.create(line));
    }

    if (DEBUG) {
        std::cout << "#locations=" << locations.size() << '\n';

        auto sorted = std::set<Key>{};
        for (auto const& [key, _] : locations) sorted.emplace(key);

        std::cout << "keys are\n";
        for (auto s : sorted) std::cout << "  - " << s << '\n';

        std::cout << "SHOVEL is in locations="
                  << std::boolalpha << locations.contains("SHOVEL") << '\n';
    }

    auto [x, y] = locations.at("SHOVEL")->locate(locations);
    std::cout << "shovel location=" << x << ',' << y << '\n';
}
