#include <cstdlib>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;
using namespace std::literals;

/** @brief A state in a graph traversal. */
struct State {

    /** @brief The current node. */
    std::string node;

    /** @brief Whether the node `dac` was visited. */
    bool visitedDac;

    /** @brief Whether the node `fft` was visited. */
    bool visitedFft;

    friend constexpr bool operator==(const State&, const State&) noexcept =
        default;

};

template<>
struct std::hash<State> {
    constexpr usize operator()(const State& state) const noexcept {
        return std::hash<std::string>()(state.node)
            ^ (static_cast<usize>(state.visitedDac) << 1)
            ^ (static_cast<usize>(state.visitedFft) << 2);
    }
};

/** @brief A graph of devices. */
class Graph final {
private:

    /** @brief The nodes of this graph. */
    std::unordered_map<std::string, std::vector<std::string>> _nodes;

    /**
     * @brief Constructs a graph with the specified nodes.
     *
     * @param[in] nodes The nodes of the graph.
     */
    explicit Graph(
        std::unordered_map<std::string, std::vector<std::string>> nodes
    ) noexcept
        : _nodes(std::move(nodes)) { }

    /**
     * @brief Returns the number of different paths to the node `out`.
     *
     * @param[in]      state The current state.
     * @param[in, out] cache A cache of visited states.
     * @return The number of different paths to the node `out`.
     */
    isize paths(State state, std::unordered_map<State, isize>& cache) const {
        const auto& [node, visitedDac, visitedFft] = state;
        if (node == "out") {
            return (visitedDac && visitedFft) ? 1 : 0;
        }
        if (auto it = cache.find(state); it != cache.end()) {
            return it->second;
        }
        isize totalPaths = 0;
        for (const std::string& output : _nodes.at(node)) {
            totalPaths += paths(
                State {
                    .node = output,
                    .visitedDac = visitedDac || (output == "dac"),
                    .visitedFft = visitedFft || (output == "fft")
                },
                cache
            );
        }
        cache.try_emplace(std::move(state), totalPaths);
        return totalPaths;
    }

public:

    /**
     * @brief Parses a graph from the standard input stream.
     *
     * @return The parsed graph on success, or `std::nullopt` if an error
     * occurred.
     */
    static std::optional<Graph> parse() {
        std::unordered_map<std::string, std::vector<std::string>> nodes;
        std::string line;
        while (std::getline(std::cin, line)) {
            std::vector<std::string> parts = std::views::split(line, ": "sv)
                | std::views::transform(
                    [](const auto& p) {
                        return std::string(p.begin(), p.end());
                    }
                )
                | std::ranges::to<std::vector>();
            if (std::ssize(parts) != 2) {
                return std::nullopt;
            }
            const std::string& node = parts[0];
            for (const auto& output : std::views::split(parts[1], ' ')) {
                nodes[node].emplace_back(output.begin(), output.end());
            }
        }
        if (!nodes.contains("you")) {
            return std::nullopt;
        }
        return Graph(std::move(nodes));
    }

    /**
     * @brief Returns the number of different paths to the node `out`.
     *
     * @return The number of different paths to the node `out`.
     */
    isize paths() const {
        State state = {
            .node = "you",
            .visitedDac = true,
            .visitedFft = true
        };
        std::unordered_map<State, isize> cache;
        return paths(state, cache);
    }

    /**
     * @brief Returns the number of different paths to the node `out` that visit
     * both the node `dac` and `fft` (in any order).
     *
     * @return The number of different paths to the node `out` that visit both
     * the node `dac` and `fft` (in any order).
     */
    isize paths_dac_and_fft() const {
        State state = {
            .node = "svr",
            .visitedDac = false,
            .visitedFft = false
        };
        std::unordered_map<State, isize> cache;
        return paths(state, cache);
    }

};

int main() {
    std::optional<Graph> graph = Graph::parse();
    if (!graph) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize paths = graph->paths();
    isize pathsDacAndFft = graph->paths_dac_and_fft();
    std::println("{} different paths lead from you to out.", paths);
    std::println(
        "{} different paths lead from svr to out visiting both dac and fft.",
        pathsDacAndFft
    );
    return EXIT_SUCCESS;
}
