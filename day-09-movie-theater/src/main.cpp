#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A tile in a grid. */
struct Tile {

    /** @brief The x-coordinate of this tile. */
    isize x;

    /** @brief The y-coordinate of this tile. */
    isize y;

};

/**
 * @brief Parses the tiles from the standard input stream.
 *
 * @return The parsed tiles on success, or `std::nullopt` if an error occurred.
 */
static std::optional<std::vector<Tile>> parse_tiles() {
    std::vector<Tile> tiles;
    std::string line;
    while (std::getline(std::cin, line)) {
        isize x;
        isize y;
        if (
            (std::sscanf(line.c_str(), "%td,%td", &x, &y) != 2)
                || (x < 0)
                || (y < 0)
        ) {
            return std::nullopt;
        }
        tiles.emplace_back(x, y);
    }
    return tiles;
}

/**
 * @brief Returns the area of the largest rectangle that can be formed by using
 * two tiles as opposite corners.
 *
 * @param[in] tiles The tiles to form rectangles out of.
 * @return The area of the largest rectangle.
 */
static constexpr isize largest_area(std::span<const Tile> tiles) noexcept {
    isize largestArea = -1;
    for (const auto& [idx, lhs] : std::views::enumerate(tiles)) {
        for (const Tile& rhs : std::views::drop(tiles, idx + 1)) {
            auto [xMin, xMax] = std::minmax(lhs.x, rhs.x);
            auto [yMin, yMax] = std::minmax(lhs.y, rhs.y);
            isize dx = xMax - xMin + 1;
            isize dy = yMax - yMin + 1;
            isize area = dx * dy;
            largestArea = std::max(largestArea, area);
        }
    }
    return largestArea;
}

/**
 * @brief Returns the area of the largest rectangle that can be formed only on
 * the inside by using two tiles as opposite corners.
 *
 * @param[in] tiles The tiles to form rectangles out of.
 * @return The area of the largest rectangle on the inside.
 */
static constexpr isize largest_area_inside(
    std::span<const Tile> tiles
) noexcept {
    isize largestArea = -1;
    for (const auto& [idx, lhs] : std::views::enumerate(tiles)) {
        for (const Tile& rhs : std::views::drop(tiles, idx + 1)) {
            auto [xMin, xMax] = std::minmax(lhs.x, rhs.x);
            auto [yMin, yMax] = std::minmax(lhs.y, rhs.y);
            isize dx = xMax - xMin + 1;
            isize dy = yMax - yMin + 1;
            isize area = dx * dy;
            if (area <= largestArea) {
                continue;
            }
            bool isValid = true;
            for (isize i = 0; i < std::ssize(tiles); i++) {
                const Tile& src = tiles[i];
                const Tile& dst = tiles[(i + 1) % std::ssize(tiles)];
                auto [xEdgeMin, xEdgeMax] = std::minmax(src.x, dst.x);
                auto [yEdgeMin, yEdgeMax] = std::minmax(src.y, dst.y);
                if (
                    (xEdgeMax > xMin) && (xEdgeMin < xMax)
                        && (yEdgeMax > yMin) && (yEdgeMin < yMax)
                ) {
                    isValid = false;
                }
            }
            if (isValid) {
                largestArea = area;
            }
        }
    }
    return largestArea;
}

int main() {
    std::optional<std::vector<Tile>> tiles = parse_tiles();
    if (!tiles) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize largestArea = largest_area(*tiles);
    isize largestAreaInside = largest_area_inside(*tiles);
    std::println("The area of the largest rectangle is {}.", largestArea);
    std::println(
        "The area of the largest rectangle inside is {}.",
        largestAreaInside
    );
    return EXIT_SUCCESS;
}
