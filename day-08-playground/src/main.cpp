#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A box. */
struct Box {

    /** @brief The x-coordinate of this box. */
    isize x;

    /** @brief The y-coordinate of this box. */
    isize y;

    /** @brief The z-coordinate of this box. */
    isize z;

    /**
     * @brief Returns the squared distance between this and another box.
     *
     * @param[in] rhs The other box.
     * @return The squared distance between this and the other box.
     */
    constexpr isize squared_distance(const Box& rhs) const noexcept {
        isize dx = rhs.x - x;
        isize dy = rhs.y - y;
        isize dz = rhs.z - z;
        return dx * dx + dy * dy + dz * dz;
    }

};

/** @brief An edge between two boxes. */
struct Edge {

    /** @brief The index of the first box. */
    isize src;

    /** @brief The index of the second box. */
    isize dst;

    /** @brief The squared distance between the two boxes. */
    isize distSquared;

};

/** @brief A union-find structure. */
class UnionFind final {
public:

    /** @brief A node in a union-find structure. */
    struct Node {

        /** @brief The index of the parent. */
        isize parent;

        /** @brief The size of this subtree (only relevant for root nodes). */
        isize size;

    };

private:

    /** @brief The nodes of this union-find structure. */
    std::vector<Node> _nodes;

    /** @brief The number of disjoint sets. */
    isize _sets;

public:

    /**
     * @brief Constructs a union-find structure.
     *
     * @param[in] n The number of nodes in the union-find structure.
     */
    constexpr explicit UnionFind(isize n)
        : _nodes(
              std::views::iota(0, n)
                | std::views::transform(
                    [](isize i) { return Node { .parent = i, .size = 1 }; }
                )
                | std::ranges::to<std::vector>()
          ),
          _sets(n) { }

    /**
     * @brief Returns the nodes of this union-find structure.
     *
     * @return The nodes of this union-find structure.
     */
    constexpr std::span<const Node> nodes() const noexcept {
        return _nodes;
    }

    /**
     * @brief Returns the number of disjoint sets in this union-find structure.
     *
     * @return The number of disjoint sets in this union-find structure.
     */
    constexpr isize sets() const noexcept {
        return _sets;
    }

    /**
     * @brief Finds the root of a node with a specified index.
     *
     * @param[in] idx The index of the node.
     * @return The root of the node with the specified index.
     */
    constexpr isize find(isize idx) noexcept {
        assert((idx >= 0) && (idx < std::ssize(_nodes)));
        if (_nodes[idx].parent != idx) {
            _nodes[idx].parent = find(_nodes[idx].parent);
        }
        return _nodes[idx].parent;
    }

    /**
     * @brief Merges two nodes with specified indices.
     *
     * @param[in] lhs The index of the first node.
     * @param[in] rhs The index of the second node.
     * @return `true` if the two nodes were merged, or `false` if they were
     * already part of the same set.
     */
    constexpr bool merge(isize lhs, isize rhs) noexcept {
        assert((lhs >= 0) && (lhs < std::ssize(_nodes)));
        assert((rhs >= 0) && (rhs < std::ssize(_nodes)));
        isize rootLhs = find(lhs);
        isize rootRhs = find(rhs);
        if (rootLhs == rootRhs) {
            return false;
        }
        if (_nodes[rootLhs].size < _nodes[rootRhs].size) {
            std::swap(rootLhs, rootRhs);
        }
        _nodes[rootRhs].parent = rootLhs;
        _nodes[rootLhs].size += _nodes[rootRhs].size;
        _sets--;
        return true;
    }

};

/**
 * @brief Parses the boxes from the standard input stream.
 *
 * @return The parsed boxes on success, or `std::nullopt` if an error occurred.
 */
static std::optional<std::vector<Box>> parse_boxes() {
    std::vector<Box> boxes;
    std::string line;
    while (std::getline(std::cin, line)) {
        isize x;
        isize y;
        isize z;
        if (
            (std::sscanf(line.c_str(), "%td,%td,%td", &x, &y, &z) != 3)
                || (x < 0)
                || (y < 0)
                || (z < 0)
        ) {
            return std::nullopt;
        }
        boxes.emplace_back(x, y, z);
    }
    return boxes;
}

/**
 * @brief Connects a set of boxes.
 *
 * @param[in] boxes The set of boxes to connect.
 * @return A pair containing the product of the three largest circuits after
 * making 1000 connections, and the product of the x-coordinates of the last
 * two boxes that caused all boxes to become one circuit.
 */
static std::pair<isize, isize> connect_boxes(std::span<const Box> boxes) {
    std::vector<Edge> edges;
    for (const auto& [lhsIdx, lhs] : std::views::enumerate(boxes)) {
        for (
            const auto& [rhsOffset, rhs]
                : std::views::drop(boxes, lhsIdx + 1) | std::views::enumerate
        ) {
            isize rhsIdx = lhsIdx + 1 + rhsOffset;
            edges.emplace_back(lhsIdx, rhsIdx, lhs.squared_distance(rhs));
        }
    }
    std::ranges::sort(edges, std::less<isize>(), &Edge::distSquared);
    UnionFind uf(std::ssize(boxes));
    isize connections = 0;
    isize productOfThreeLargestCircuits = -1;
    isize productOfLastXCoordinates = -1;
    for (const auto& [src, dst, _] : edges) {
        uf.merge(src, dst);
        connections++;
        if (connections == 1000) {
            std::vector<isize> sizes;
            for (const auto& [idx, node] : std::views::enumerate(uf.nodes())) {
                if (node.parent == idx) {
                    sizes.push_back(node.size);
                }
            }
            assert(std::ssize(sizes) >= 3);
            std::ranges::nth_element(
                sizes,
                sizes.begin() + 3,
                std::greater<isize>()
            );
            productOfThreeLargestCircuits = sizes[0] * sizes[1] * sizes[2];
        }
        if (uf.sets() == 1) {
            productOfLastXCoordinates = boxes[src].x * boxes[dst].x;
            break;
        }
    }
    return { productOfThreeLargestCircuits, productOfLastXCoordinates };
}

int main() {
    std::optional<std::vector<Box>> boxes = parse_boxes();
    if (!boxes) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    auto [productOfThreeLargestCircuits, productOfLastXCoordinates] =
        connect_boxes(*boxes);
    std::println(
        "The product of the three largest circuits is {}.",
        productOfThreeLargestCircuits
    );
    std::println(
        "The product of the last x-coordinates is {}.",
        productOfLastXCoordinates
    );
    return EXIT_SUCCESS;
}
