/* I made a mistake in reference to all "rings".
 * Any logical reference to a ring is actually one to a cross (or 'X' shape).
 * It's just that the crosses are incremented in rings. */
 
#include <algorithm>
#include <array>
#include <iostream>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

auto DEBUG = false;

using Key = std::string;
// (x, y)
using Point = std::pair<int, int>;
// (dist >= 0,key)
using Ring = std::pair<int, Key>;

// forward declare to allow us to make an alias
class Location;
using Locations = std::unordered_map<Key, std::unique_ptr<Location>>;

class Location {
public:
    virtual ~Location() = default;
    virtual auto locate(Locations const& locations) -> std::optional<Point> = 0;
};

class KnownLocation: public Location {
public:
    KnownLocation(int x, int y): point_{x, y} {}
    virtual auto locate(Locations const&) -> std::optional<Point> override {
        if (DEBUG) std::cout << "locating a KnownLocation with dx,dy="
                             << point_.first << ',' << point_.second << '\n';

        return point_;
    }
private:
    Point point_;
};

class FromLocation: public Location {
public:
    FromLocation(int dx, int dy, Key const& src):
        dx_{dx}, dy_{dy}, src_{src} {}
    virtual auto locate(Locations const& locations) -> std::optional<Point> override {
        if (DEBUG) std::cout << "locating a FromLocation with dx,dy="
                             << dx_ << ',' << dy_ 
                             << " src=" << src_ << '\n';

        if (!locations.contains(src_)) {
            if (DEBUG) std::cout << "  cannot locate FromLocation because src missing\n";
            return std::nullopt;
        }

        auto maybe = locations.at(src_)->locate(locations);
        if (!maybe) return std::nullopt;

        auto [x, y] = maybe.value();
        return Point{x+dx_, y+dy_};
    }
private:
    int dx_, dy_; Key src_;
};

class BetweenLocation: public Location {
public:
    BetweenLocation(Key k1, Key k2): k1_{k1}, k2_{k2} {}
    virtual auto locate(Locations const& locations) -> std::optional<Point> override {
        if (DEBUG) std::cout << "locating a BetweenLocation with k1,k2="
                             << k1_ << ',' << k2_ << '\n';
        
        if (!locations.contains(k1_) || !locations.contains(k2_)) {
            if (DEBUG) std::cout << "  cannot locate BetweenLocation because k1 or k2 missing\n";
            return std::nullopt;
        }

        auto maybe1 = locations.at(k1_)->locate(locations);
        auto maybe2 = locations.at(k2_)->locate(locations);

        if (!maybe1 || !maybe2) return std::nullopt;

        auto [x1, y1] = maybe1.value();
        auto [x2, y2] = maybe2.value();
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

struct State {
    State(Locations const& locations) {
        for (auto const& [key, location] : locations) {
            if (DEBUG) std::cout << "trying to locate " << key << '\n';

            auto maybe = location->locate(locations);
            if (maybe) {
                auto spot = maybe.value();
                dots.emplace(spot);
                spots.emplace(key, spot);
            }
        }

        if (DEBUG) std::cout << "state created with\n"
                             << "  - #dots=" << dots.size() << '\n'
                             << "  - #spots=" << spots.size() << '\n';
    }

    // for existence queries 
    std::set<Point> dots = {};
    // for lookup queries
    std::unordered_map<Key, Point> spots = {};
};

auto ring_size(Key const& key, std::set<Point>) -> int;
auto find_all_non_trivial_rings(State const& state) -> std::set<Ring>;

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
    }

    auto state = State(locations);
    if (DEBUG) {
        std::cout << "all points dumped for visual graphing\n"
                  << "--- POINTS START ---\n";
        // print tab-delimited for easy transfer into a spreadsheet
        for (auto const& [x, y] : state.dots) std::cout << x << '\t' << y << '\n';
        std::cout << "--- POINTS END ---\n";
    }

    auto rings = find_all_non_trivial_rings(state);

    if (rings.empty()) {
        std::cout << "all rings were trivial (i.e. size 0 singleton points)\n"
                  << "no solution found :(\n";
        return 1;
    }

    if (DEBUG) {
        std::cout << "these rings were found in order of biggest to smallest size\n";
        for (auto [ring, key] : rings) std::cout << "  - "
                                                 << ring << ':'
                                                 << key << '\n';
    }

    auto [ring, ans] = *rings.rbegin();
    std::cout << "the ring of the largest size with the greatest key is "
              << ans << " with size=" << ring << '\n';

    auto [x, y] = state.spots.at(ans);
    std::cout << "answer@" << x << ',' << y << '\n';
}

auto ring_size(Point const& center, State const& state) -> int {
    // top left, top right, bot right and bot left
    using Corners = std::array<Point, 4>;
    auto ring = Corners{center, center, center, center};
    auto dist = 0;

    auto inc = [&ring]() -> void {
        auto& [tl, tr, br, bl] = ring;

        auto& [tlx, tly] = tl;
        --tlx, ++tly;

        // underscore needed because try is a reserved word
        auto& [trx, try_] = tr;
        ++trx, ++try_;

        auto& [brx, bry] = br;
        ++brx, --bry;

        auto& [blx, bly] = bl;
        --blx, --bly;
    };

    for (inc();
         std::all_of(ring.begin(), ring.end(),
                     [&state](Point const& point){
                        return state.dots.contains(point);
                     });
         inc()) {
        ++dist;
    }

    return dist;
}

/* A non-trivial ring is one with at least size 1.
 * We do this to ignore singleton points from being considered rings of size 0. */
auto find_all_non_trivial_rings(State const& state) -> std::set<Ring> {
    auto rings = std::set<Ring>{};
    for (auto const& [spot, center] : state.spots) {
        auto ring = ring_size(center, state);
        if (ring > 0) rings.emplace(ring, spot);
    }
    return rings;
}
