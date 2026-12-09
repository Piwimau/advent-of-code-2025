#include <array>
#include <cassert>
#include <cstdlib>
#include <generator>
#include <iostream>
#include <optional>
#include <print>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A grid of the printing department. */
class Grid final {
private:

    /** @brief A tile in a grid. */
    enum class Tile { EMPTY, PAPER_ROLL };

    /** @brief A two-dimensional vector. */
    struct Vector {

        /** @brief The x-component of this vector. */
        isize x;

        /** @brief The y-component of this vector. */
        isize y;

    };

    /** @brief The offsets for adjacent positions. */
    static constexpr std::array<Vector, 8> OFFSETS = {
        Vector { .x = -1, .y = -1 },
        Vector { .x = 0, .y = -1 },
        Vector { .x = 1, .y = -1 },
        Vector { .x = 1, .y = 0 },
        Vector { .x = 1, .y = 1 },
        Vector { .x = 0, .y = 1 },
        Vector { .x = -1, .y = 1 },
        Vector { .x = -1, .y = 0 }
    };

    /**
     * @brief The maximum number of adjacent rolls for a roll to count as
     * accessible.
     */
    static constexpr isize MAX_ADJACENT_ROLLS = 3;

    /** @brief The tiles of this grid. */
    std::vector<Tile> _tiles;

    /** @brief The number of tiles in each row. */
    isize _width;

    /** @brief The number of tiles in each column. */
    isize _height;

    /**
     * @brief Constructs a grid with the specified tiles, width, and height.
     *
     * @param[in] tiles  The tiles of the grid.
     * @param[in] width  The number of tiles in each row.
     * @param[in] height The number of tiles in each column.
     *
     * @warning The behavior is undefined if `width` or `height` is negative, or
     * if the number of tiles in `tiles` is not equal to `width * height`.
     */
    constexpr Grid(std::vector<Tile> tiles, isize width, isize height) noexcept
        : _tiles(std::move(tiles)),
          _width(width),
          _height(height) {
        assert(_width >= 0);
        assert(_height >= 0);
        assert(std::ssize(_tiles) == _width * _height);
    }

    /**
     * @brief Returns all existing neighbors of a position.
     *
     * @param[in] position The position.
     * @return All existing neighbors of the position.
     */
    std::generator<Vector> neighbors(Vector position) const noexcept {
        auto exists = [&](const Vector& p) {
            return (p.x >= 0) && (p.x < _width)
                && (p.y >= 0) && (p.y < _height);
        };
        for (const auto& [x, y] : OFFSETS) {
            Vector neighbor = { .x = position.x + x, .y = position.y + y };
            if (exists(neighbor)) {
                co_yield neighbor;
            }
        }
    }

    /**
     * @brief Determines if a tile at a specified position is an accessible
     * roll.
     *
     * @param[in] position The position to check.
     * @return `true` if the tile is an accessible roll, `false` otherwise.
     */
    bool is_accessible_roll(Vector position) const noexcept {
        if (_tiles[position.y * _width + position.x] != Tile::PAPER_ROLL) {
            return false;
        }
        isize adjacentRolls = 0;
        for (Vector neighbor : neighbors(position)) {
            Tile tile = _tiles[neighbor.y * _width + neighbor.x];
            if (tile == Tile::PAPER_ROLL) {
                adjacentRolls++;
                if (adjacentRolls > MAX_ADJACENT_ROLLS) {
                    return false;
                }
            }
        }
        return true;
    }

public:

    /**
     * @brief Parses a grid from the standard input stream.
     *
     * @return The grid parsed from the standard input stream, or `std::nullopt`
     * if an error occurred.
     */
    static std::optional<Grid> parse() {
        std::vector<Tile> tiles;
        isize width = 0;
        isize height = 0;
        bool foundWidth = false;
        std::string line;
        while (std::getline(std::cin, line)) {
            if (!foundWidth) {
                width = std::ssize(line);
                foundWidth = true;
            } else if (std::ssize(line) != width) {
                return std::nullopt;
            }
            for (char c : line) {
                switch (c) {
                    case '.':
                        tiles.push_back(Tile::EMPTY);
                        break;
                    case '@':
                        tiles.push_back(Tile::PAPER_ROLL);
                        break;
                    default:
                        return std::nullopt;
                }
            }
            height++;
        }
        if (!foundWidth) {
            return std::nullopt;
        }
        return Grid(std::move(tiles), width, height);
    }

    /**
     * @brief Returns the number of accessible rolls in this grid.
     *
     * @return The number of accessible rolls in this grid.
     */
    isize accessible_rolls() const noexcept {
        isize accessibleRolls = 0;
        for (isize y = 0; y < _height; y++) {
            for (isize x = 0; x < _width; x++) {
                Vector position = { .x = x, .y = y };
                if (is_accessible_roll(position)) {
                    accessibleRolls++;
                }
            }
        }
        return accessibleRolls;
    }

    /**
     * @brief Recursively removes all accessible rolls in this grid.
     *
     * @return The number of removed rolls.
     */
    isize remove_accessible_rolls() noexcept {
        isize removedRolls = 0;
        std::vector<Vector> queue;
        do {
            for (isize y = 0; y < _height; y++) {
                for (isize x = 0; x < _width; x++) {
                    Vector position = { .x = x, .y = y };
                    if (is_accessible_roll(position)) {
                        queue.push_back(position);
                    }
                }
            }
            if (queue.empty()) {
                break;
            }
            for (const Vector& position : queue) {
                _tiles[position.y * _width + position.x] = Tile::EMPTY;
            }
            removedRolls += std::size(queue);
            queue.clear();
        } while (true);
        return removedRolls;
    }

};

int main() {
    std::optional<Grid> grid = Grid::parse();
    if (!grid) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize accessibleRolls = grid->accessible_rolls();
    isize removedRolls = grid->remove_accessible_rolls();
    std::println("There are {} accessible rolls of paper.", accessibleRolls);
    std::println("{} rolls of paper can be removed.", removedRolls);
    return EXIT_SUCCESS;
}
