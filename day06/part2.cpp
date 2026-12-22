#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// it's dirty but you can store nodes as strings to prevent parsing
using Vertex = std::string;
using Edges = std::unordered_set<Vertex>;
using Graph = std::unordered_map<Vertex, Edges>;

auto DEBUG = false;

auto create_graph() -> Graph;
auto find_corner(Graph const& graph) -> Vertex;
auto find_center(Graph graph) -> Vertex;
/* dist(center, corner) = side_length - 1 */
auto compute_side_length(Graph const& graph, Vertex const& corner) -> int;

auto main(int argc, char* argv[]) -> int {
    DEBUG = argc >= 2 && argv[1] == std::string{"--debug"};

    auto graph = create_graph();
    if (DEBUG) std::cout << "#nodes in graph=" << graph.size() << '\n';

    auto corner = find_corner(graph);
    if (DEBUG) std::cout << "working on corner " << corner << '\n';

    auto side_length = compute_side_length(graph, corner);
    if (DEBUG) std::cout << "side length=" << side_length << '\n';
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
    auto seen = std::unordered_set<Vertex>{};
    auto dist = std::unordered_map<Vertex, int>{};
    auto q = std::queue<std::pair<Vertex, int>>{};
    q.emplace(find_center(graph), 0);
    while (!q.empty()) {
        auto [curr, d] = q.front();
        q.pop();
        if (seen.contains(curr)) continue;

        seen.emplace(curr);
        for (auto const& v : graph[curr]) q.emplace(v, d+1);
    }

    return dist[corner]+1;
}
