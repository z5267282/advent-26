#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

auto main(int argc, char* argv[]) -> int {
    auto debug = argc >= 2 && argv[1] == std::string{"--debug"};

    // assume there are no repeated adjacencies
    // it's dirty but you can store nodes as strings to prevent parsing
    using Vertex = std::string;
    using Edges = std::vector<Vertex>;
    using Graph = std::unordered_map<Vertex, Edges>;

    auto graph = Graph{};
    // track degree of all vertices
    auto degree = std::unordered_map<Vertex, int>{};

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
            graph[node].emplace_back(other);
            graph[other].emplace_back(node);

            ++degree[node];
            ++degree[other];
        }
    }

    if (debug) std::cout << "#nodes in graph=" << graph.size() << '\n';

    // keep removing vertices with degree 2 or 3 until middle is left
    while (degree.size() != 1) {
        auto rem = std::vector<std::string>{};
        for (auto const& [node, d] : degree) {
            if (d == 2 || d == 3) rem.emplace_back(node);
        }

        for (auto const& r : rem) {
            --degree[r];
            for (auto const& other : graph[r]) --degree[other];
        }

        for (auto const& r : rem) {
            degree.erase(r);
        }
    }

    std::cout << degree.begin()->first << '\n';
}
