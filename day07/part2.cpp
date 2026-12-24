#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <map>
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

/* Two lines on a Cartesian plane that meet at a 45 degree angle.
 * The points are laid of as such.
 *   ^
 *   |34
 *   |12
 *    -->
 * This ordering makes it easier for us to go through the points
 *   - they will come in order of (x, y)
 *
 * We measure its length the square distance of one diagonal.
 * A cross is indentifiable by (p1, size)
 *   - i.e. for a p1 there is only 1 cross with length=size
 * Use a std::pair for easy comparisons */
using Cross = std::pair<int, std::array<Point, 4>>;

using Rows = std::map<int, std::set<int>>;
using Columns = std::map<int, std::set<int>>;

// this will allow us to traverse and query an unbounded Cartesian plane
struct Grid { Rows rows; Columns cols; };

// forward declare to allow us to
//   1. make aliases
//   2. have main() as the first major code definition

class Location;
using Locations = std::unordered_map<Key, std::unique_ptr<Location>>;
class KnownLocation;
class FromLocation;
class BetweenLocation;
class Factory;
struct State;

auto translate_points_to_grid(std::set<Point> const& points) -> Grid;
auto find_all_crosses(State const& state) -> std::set<Cross>;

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
}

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

auto translate_points_to_grid(std::set<Point> const& points) -> Grid {
    auto grid = Grid{{}, {}};
    for (auto [x, y] : points) {
        grid.rows[y].insert(x);
        grid.cols[x].insert(y);
    }
    return grid;
}

/* Need at least 4 points for this to work */
auto find_all_crosses(std::set<Point> const& points) -> std::set<Cross> {
    auto crosses = std::set<Cross>{};
    auto grid = translate_points_to_grid(points);

    for (auto rit = grid.rows.begin(); rit != grid.rows.end(); ++rit) {
        auto const& [r1, cols] = *rit;
        for (auto cit = cols.begin(); cit != cols.end(); ++cit) {
            auto c1 = *cit;
            for (auto c2it = std::next(cit, 1); c2it != cols.end(); ++c2it) {
                auto c2 = *c2it;
                // go all rows up
                for (auto r2it = std::next(rit, 1);
                     r2it != grid.rows.end();
                     ++r2it) {
                    auto const& [r2, cols2] = *r2it;
                    if (cols2.contains(c1) && cols2.contains(c2)) {
                        // square distance
                        auto sd = (r2-r1)*(r2-r1) + (c2-c1)*(c2-c1);
                        crosses.emplace(sd,
                                        std::array<Point, 4>{Point{r1, c1},
                                                             Point{r1, c2},
                                                             Point{r2, c1},
                                                             Point{r2, c2}});
                    }
                }
            }
        }
    }

    return crosses;
}
