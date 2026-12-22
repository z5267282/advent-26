#include <iostream>
#include <iterator>
#include <queue>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// it's dirty but you can store nodes as strings to prevent parsing
using Vertex = std::string;
using Edges = std::unordered_set<Vertex>;
using Graph = std::unordered_map<Vertex, Edges>;
using Grid = std::vector<std::vector<Vertex>>;
// (x, y)
using Point = std::pair<int, int>;

// cannot start enum variant with leading number in C++
enum class Rotation { Deg90, Deg180, Deg270, Deg0 };

auto DEBUG = false;

auto create_graph() -> Graph;
auto find_corner(Graph const& graph) -> Vertex;
auto find_center(Graph graph) -> Vertex;
auto compute_side_length(Graph const& graph, Vertex const& corner) -> int;
auto fill_grid(Graph const& graph, int side_length,
               Vertex const& corner) -> Grid;
auto print_grid(Grid const& grid) -> void;
auto rotate_point(Point const& point, Rotation rotation) -> Point;
auto check_rotation(Graph const& graph, Grid const& grid,
                    Point const& point,
                    Rotation rotation) -> bool;
auto find_in_grid(Grid const& grid, int side_length,
                  Vertex const& target) -> Point;

auto main(int argc, char* argv[]) -> int {
    DEBUG = argc >= 2 && argv[1] == std::string{"--debug"};

    auto anchors = std::unordered_map<Vertex, Point>{{Vertex{"1"}, {47, 30}},
                                                     {Vertex{"2"}, {29, 59}},
                                                     {Vertex{"3"}, {56, 35}}};
    auto target = Vertex{"2026"};

    auto graph = create_graph();
    if (DEBUG) std::cout << "#nodes in graph=" << graph.size() << '\n';

    auto corner = find_corner(graph);
    if (DEBUG) std::cout << "working on corner " << corner << '\n';

    auto side_length = compute_side_length(graph, corner);
    if (DEBUG) std::cout << "side length=" << side_length << '\n';

    auto grid = fill_grid(graph, side_length, corner);
    if (DEBUG) print_grid(grid);

    auto loc = find_in_grid(grid, side_length, target);

    for (auto rotation : std::vector<Rotation>{Rotation::Deg0,
                                               Rotation::Deg90,
                                               Rotation::Deg180,
                                               Rotation::Deg270}) {
        auto sol = check_rotation(graph, grid, loc, rotation);
        if (sol) {
            auto [x, y] = rotate_point(loc, rotation);
            std::cout << x << ',' << y << '\n';
            return 0;
        }
    }

    std::cout << "no solution found :(\n";
    return 1;
}

auto create_graph() -> Graph {
    auto graph = Graph{};

    // build graph
    for (auto line = std::string{}; std::cin >> line; ) {
        auto linestream = std::stringstream{line};

        auto node = std::string{};
        std::getline(linestream, node, '-');

        auto rest = std::string{};
        std::getline(linestream, rest, '-');
        auto reststream = std::stringstream{rest};

        for (auto other = std::string{};
             std::getline(reststream, other, ','); ) {

            // undirected graph
            graph[node].emplace(other);
            graph[other].emplace(node);
        }
    }

    return graph;
}

auto find_corner(Graph const& graph) -> Vertex {
    for (auto const& [node, edges] : graph) {
        if (edges.size() == 2) {
            return node;
        }
    }
    // unreachable
    return Vertex{};
}

/* Take in a Graph by copy so we can freely modify it */
auto find_center(Graph graph) -> Vertex {
    // taken from part 1
    // keep removing vertices with degree 2 or 3 until middle is left
    while (graph.size() != 1) {
        auto rem = std::vector<std::string>{};
        for (auto const& [node, edges] : graph) {
            auto d = static_cast<int>(edges.size());
            if (d == 2 || d == 3) rem.emplace_back(node);
        }

        for (auto const& r : rem) {
            for (auto const& v : graph[r]) graph[v].erase(r);
            graph.erase(r);
        }
    }

    return graph.begin()->first;
}

auto compute_side_length(Graph const& graph, Vertex const& corner) -> int {
    // note this acts as a seen
    // in an unweighted graph, we always discover the shortest path
    auto dist = std::unordered_map<Vertex, int>{};
    auto q = std::queue<std::pair<Vertex, int>>{};
    q.emplace(find_center(graph), 0);
    while (!q.empty()) {
        auto [curr, d] = q.front();
        q.pop();
        if (dist.contains(curr)) continue;

        dist.emplace(curr, d);
        for (auto const& v : graph.at(curr)) q.emplace(v, d+1);
    }

    return dist[corner]+1;
}

/* It's annoying to fill the grid because the Cartesian plane is not in
   row-major order of a 2D matrix */
auto fill_grid(Graph const& graph, int side_length,
               Vertex const& corner) -> Grid {
    auto grid = Grid(side_length, std::vector<Vertex>(side_length, Vertex{}));
    // follow (x=0, r=0), or (up, right) system
    auto it = graph.at(corner).begin();
    auto c0 = *(it++), r0 = *it;

    grid[side_length-1][0] = corner;
    grid[side_length-2][0] = c0, grid[side_length-1][1] = r0;
    auto seen = std::unordered_set<Vertex>{corner, c0, r0};

    // fill in column 0
    for (auto r = side_length-3; r >= 0; --r) {
        auto const& below = grid[r+1][0];
        for (auto const& v : graph.at(below)) {
            // found the edge
            if (!seen.contains(v) && graph.at(v).size() < 4) {
                grid[r][0] = v;
                seen.emplace(v);
                break;
            }
        }
    }

    if (DEBUG) std::cout << "after filling x=0 this is the grid\n";
    if (DEBUG) print_grid(grid);

    // fill in row 0
    for (auto c = 2; c < side_length; ++c) {
        auto const& left = grid[side_length-1][c-1];
        for (auto const& v : graph.at(left)) {
            // found the edge
            if (!seen.contains(v) && graph.at(v).size() < 4) {
                grid[side_length-1][c] = v;
                seen.emplace(v);
                break;
            }
        }
    }
    if (DEBUG) std::cout << "after filling y=0 this is the grid\n";
    if (DEBUG) print_grid(grid);

    for (auto r = side_length-2; r >= 0; --r) {
        for (auto c = 1; c < side_length; ++c) {
            // grid[r][c] is the unseen node which is adjacdent to both the grid square left and down
            // there can only be two such nodes
            //   lX
            //   Xd
            // here, either X node is adjacent to both l and d, but only the top-right one wouldn't have been filled yet
            auto adj = std::vector<Vertex>{};
            adj.reserve(2);
            auto const& left = grid[r][c-1], down = grid[r+1][c];

            if (DEBUG) std::cout << "at (x,y)=" << r << ',' << c
                                 << " left=" << left
                                 << " down=" << down << '\n';

            for (auto const& u : graph.at(left)) {
                if (graph.at(down).contains(u)) adj.push_back(u);
            }

            auto spot = seen.contains(adj[0]) ? adj[1] : adj[0];
            if (DEBUG) std::cout << "(x,y) was filled as " << spot << '\n';

            seen.emplace(spot);
            grid[r][c] = spot;
        }
    }

    return grid;
}

auto print_grid(Grid const& grid) -> void {
    for (auto const& r  : grid) {
        for (auto const& c : r) std::cout << c << ' ';
        std::cout << '\n';
    }
}

auto rotate_point(Point const& point, Rotation rotation) -> Point {
    switch (rotation) {
        // TODO
        case Rotation::Deg90: return Point{-1, -1};
        case Rotation::Deg180: return Point{-1, -1};
        case Rotation::Deg270: return Point{-1, -1};
        default: return point;
    }
}

auto check_rotation(Graph const& graph, Grid const& grid,
                    Point const& point,
                    Rotation rotation) -> bool {
    return false;
}

auto find_in_grid(Grid const& grid, int side_length,
                  Vertex const& target) -> Point {
    for (auto r = side_length-1; r >= 0; --r) {
        for (auto c = 0; c < side_length; ++c) {
            if (grid[r][c] == target) {
                return Point{r, c};
            }
        }
    }

    throw std::range_error{"point not found"};
}
