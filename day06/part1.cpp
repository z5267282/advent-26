#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

auto main(int argc, char* argv[]) -> int {
    auto debug = argc >= 2 && argv[1] == std::string{"--debug"};

    // it's dirty but you can store nodes as strings to prevent parsing
    using Vertex = std::string;
    using Edges = std::unordered_set<Vertex>;
    using Graph = std::unordered_map<Vertex, Edges>;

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

    if (debug) std::cout << "#nodes in graph=" << graph.size() << '\n';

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

    std::cout << graph.begin()->first << '\n';
}
