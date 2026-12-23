#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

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
        auto reader = std::stringstream{line};
        auto key = Key{};
        reader >> key;
        if (line.find(" from ") != std::string::npos) {
            // move off "is "
            reader.seekg(3);
        }

        if (line.find(" is between ") != std::string::npos) {

        }

        // [key] is at [x],[y]
        // move off "is at "
        reader.seekg(6);
        auto [x, y] = parse_int_pair(reader.str());
        return {key, std::make_unique<KnownLocation>(x, y)};
    }

private:
    /* Parse a separated pair of numbers a,b.
     * It may not necessarily be a Point. */
    auto parse_int_pair(std::string const& raw) -> std::pair<int, int> {
        auto reader = std::stringstream(raw);
        auto buff = std::string{};
        auto x = int{}, y = int{};

        std::getline(reader, buff, ',');
        auto x = std::stoi(buff);
        std::getline(reader, buff, ',');
        auto y = std::stoi(buff);

        return {x, y};
    }
};

auto main() -> int {}
