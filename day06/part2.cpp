#include <algorithm>
#include <iostream>
#include <map> // TODO: remove
#include <queue>
#include <sstream>
#include <string>
#include <tuple>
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
// these are implicity ordered in number of 90 degree rotations
// i.e. 0, 1, 2 and 3
enum class Rotation { Deg0, Deg90, Deg180, Deg270 };
using Anchor = std::pair<Vertex, Point>;
// three non-colinear points
using Anchors = std::tuple<Anchor, Anchor, Anchor>;

auto create_graph() -> Graph;
auto find_corner(Graph const& graph) -> Vertex;
auto find_center(Graph graph) -> Vertex;
auto compute_side_length(Graph const& graph, Vertex const& corner) -> int;
auto fill_grid(Graph const& graph, int side_length,
               Vertex const& corner) -> Grid;
auto print_grid(Grid const& grid) -> void;
// perform a clockwise 90 degree rotation once
auto rotate_once(Grid grid, int side_length) -> Grid;
auto transpose(Grid grid, int side_length) -> Grid;
auto rotate_grid(Grid grid, int side_length, Rotation rotation) -> Grid;
auto map_grid_to_cartesian(Grid const& grid,
                           int side_length) -> std::unordered_map<Vertex, Point>;
auto verify_anchor(std::unordered_map<Vertex, Point> const& cartesian,
                   Anchor const& anchor, int dx, int dy) -> bool;
auto check_grid(Grid const& grid, int side_length, Rotation rotation,
                Anchors const& anchors, Vertex const& target) -> bool;
// translate cartesian to array row
auto tcar(int cr, int side_length) -> int;
// Cartesian transpose
auto ctranspose(Grid grid, int side_length) -> Grid;

auto DEBUG = false;

auto main(int argc, char* argv[]) -> int {
    DEBUG = argc >= 2 && argv[1] == std::string{"--debug"};

    auto anchors = Anchors{{Vertex{"1"}, {11, 20}},
                           {Vertex{"2"}, {10, 22}},
                           {Vertex{"3"}, {12, 20}}};
    auto target = Vertex{"7"};

    auto graph = create_graph();
    if (DEBUG) std::cout << "#nodes in graph=" << graph.size() << '\n';

    auto corner = find_corner(graph);

    auto side_length = compute_side_length(graph, corner);
    if (DEBUG) std::cout << "side length=" << side_length << '\n';

    auto grid = fill_grid(graph, side_length, corner);
    if (DEBUG) print_grid(grid);

    for (auto rotation : std::vector<Rotation>{Rotation::Deg0,
                                               Rotation::Deg90,
                                               Rotation::Deg180,
                                               Rotation::Deg270}) {
        if (check_grid(grid, side_length, rotation, anchors, target)) return 0;

        if (DEBUG) std::cout << "checking transpose\n";
        if (check_grid(ctranspose(grid, side_length),
                       side_length, rotation, anchors, target)) {
            return 0;
        }
    }

    std::cout << "target=" << target << " was not found :(\n";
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

            for (auto const& u : graph.at(left)) {
                if (graph.at(down).contains(u)) adj.push_back(u);
            }

            auto spot = seen.contains(adj[0]) ? adj[1] : adj[0];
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

auto rotate_once(Grid grid, int side_length) -> Grid {
    // vertically reverse column
    for (auto c = 0; c < side_length; ++c) {
        for (auto r = 0; r < side_length/2; ++r) {
            std::swap(grid[r][c], grid[side_length-1-r][c]);
        }
    }
    return transpose(grid, side_length);
}

auto transpose(Grid grid, int side_length) -> Grid {
    for (auto r = 1; r < side_length; ++r) {
        for (auto c = 0; c < r; ++c) {
            std::swap(grid[r][c], grid[c][r]);
        }
    }
    return grid;
}

auto rotate_grid(Grid grid, int side_length, Rotation rotation) -> Grid {
    for (int _ = 0; _ < static_cast<int>(rotation); ++_) {
        grid = rotate_once(grid, side_length);
    }
    return grid;
}

auto map_grid_to_cartesian(Grid const& grid,
                           int side_length) -> std::unordered_map<Vertex, Point> {
    // the grid is in Array row major
    //   (0,0) ->
    //     |
    //     v
    //
    // the Cartesian plane looks like this
    //
    //     ^
    //     |
    //   (0,0) ->
    // 
    // so the cols are the same but the bottom row in the grid becomes Cartesian y=0
    if (DEBUG) std::cout << "preparing Cartesian translation\n";

    auto cartesian = std::unordered_map<Vertex, Point>{};
    for (auto r = side_length-1; r >= 0; --r) {
        for (auto c = 0; c < side_length; ++c) {
            auto y = side_length-1-r;
            cartesian.emplace(grid[r][c], Point{c, y});
        }
    }

    if (DEBUG) {
        // order the points for easy lookup
        for (auto [v, p] : std::map<Vertex, Point>(cartesian.begin(),
                                                   cartesian.end())) {
            auto [x, y] = p;
            std::cout << v << " : " << x << ',' << y << '\n';
        }
    }

    return cartesian;
}

auto verify_anchor(std::unordered_map<Vertex, Point> const& cartesian,
                   Anchor const& anchor, int dx, int dy) -> bool {
    auto [vertex, point] = anchor;
    auto [cx, cy] = cartesian.at(vertex);

    if (DEBUG) std::cout << "verify(anchor=" << vertex << ')'
                         << " x,y=" << point.first << ',' << point.second
                         << " cx,cy=" << cx << ',' << cy
                         << " cx+dx,cy+dy=" << cx+dx << ',' << cy+dy << '\n';

    return Point{cx+dx, cy+dy} == point;
}

auto check_grid(Grid const& grid, int side_length, Rotation rotation,
                Anchors const& anchors, Vertex const& target) -> bool {
        auto rotated = rotate_grid(grid, side_length, rotation);
        if (DEBUG) {

            std::cout << "rotation of grid clockwise rotated "
                      << static_cast<int>(rotation) << " times\n";
            print_grid(rotated);
        }
        auto const cartesian = map_grid_to_cartesian(grid, side_length);
        auto [a1, a2, a3] = anchors;

        // this might not work with negatives i'm not sure
        auto [v1, p1] = a1;
        auto [x1, y1] = p1;
        auto [cx1, cy1] = cartesian.at(v1);
        auto dx = x1-cx1, dy = y1-cy1;

        if (DEBUG) std::cout << "a1=" << v1
                             << " x1,y1=" << x1 << ',' << y1
                             << " cx1,cy1=" << cx1 << ',' << cy1
                             << " dx,dy=" << dx << ',' << dy << '\n';

        if (verify_anchor(cartesian, a2, dx, dy)
            && verify_anchor(cartesian, a3, dx, dy)) {
            auto [x, y] = cartesian.at(target);
            std::cout << "target=" << target
                      << " at location=" << x+dx << ',' << y+dy << '\n';
            return true;
        }
        return false;
}


auto tcar(int cr, int side_length) -> int {
    return side_length-1-cr;
}

auto ctranspose(Grid grid, int side_length) -> Grid {
    for (auto cr = 1; cr < side_length; ++cr) {
        for (auto c = 0; c < cr; ++c) {
            // Cartesian point is in the form (c, cr)
            // this will be at grid[tcar(cr), c]
            //
            // inverted Cartesian point at (cr, c)
            // this is at grid[tcar(c)][cr]
            std::swap(grid[tcar(cr, side_length)][c],
                      grid[tcar(c, side_length)][cr]);
        }
    }
    return grid;
}
