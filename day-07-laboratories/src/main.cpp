#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <optional>
#include <print>
#include <ranges>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A position in a grid. */
struct Position {

    /** @brief The x-coordinate of this position. */
    isize x;

    /** @brief The y-coordinate of this position. */
    isize y;

    /**
     * @brief Determines whether two positions are equal.
     *
     * @param[in] lhs The first position.
     * @param[in] rhs The second position.
     * @return `true` if the two positions are equal, `false` otherwise.
     */
    friend constexpr bool operator==(
        const Position& lhs,
        const Position& rhs
    ) noexcept = default;

};

template<>
struct std::hash<Position> {
    usize operator()(const Position& position) const noexcept {
        usize hash = std::hash<isize>()(position.x);
        hash ^= std::hash<isize>()(position.y) + 0x9E3779B9 + (hash << 6)
            + (hash >> 2);
        return hash;
    }
};

/** @brief A diagram of the tachyon manifold. */
class Grid final {
private:

    /** @brief A tile in a grid. */
    enum class Tile { EMPTY, SPLITTER };

    /** @brief The tiles of this grid. */
    std::vector<Tile> _tiles;

    /** @brief The number of tiles in each row. */
    isize _width;

    /** @brief The number of tiles in each column. */
    isize _height;

    /** @brief The starting position of the beam. */
    Position _start;

    /**
     * @brief Constructs a grid with the specified tiles, width, height, and
     * starting position of the beam.
     *
     * @param[in] tiles  The tiles of the grid.
     * @param[in] width  The number of tiles in each row.
     * @param[in] height The number of tiles in each column.
     * @param[in] start  The starting position of the beam.
     */
    constexpr Grid(
        std::vector<Tile> tiles,
        isize width,
        isize height,
        Position start
    ) noexcept
        : _tiles(std::move(tiles)),
          _width(width),
          _height(height),
          _start(start) {
        assert(_width >= 0);
        assert(_height >= 0);
        assert(std::ssize(_tiles) == _width * _height);
        assert(exists(_start));
    }

    /**
     * @brief Determines whether a position exists on this grid.
     *
     * @param[in] position The position to check.
     * @return `true` if the position exists on this grid, `false` otherwise.
     */
    constexpr bool exists(Position position) const noexcept {
        return (position.x >= 0) && (position.x < _width)
            && (position.y >= 0) && (position.y < _height);
    }

public:

    /**
     * @brief Parses a grid from the standard input stream.
     *
     * @return The parsed grid on success, or `std::nullopt` if an error
     * occurred.
     */
    static std::optional<Grid> parse() {
        std::vector<Tile> tiles;
        isize width;
        isize height = 0;
        Position start;
        bool foundWidth = false;
        bool foundStart = false;
        std::string line;
        while (std::getline(std::cin, line)) {
            if (!foundWidth) {
                width = std::ssize(line);
                foundWidth = true;
            } else if (std::ssize(line) != width) {
                return std::nullopt;
            }
            for (
                const auto& [idx, c]
                    : std::views::enumerate(line) | std::views::as_const
            ) {
                switch (c) {
                    case '.':
                        tiles.push_back(Tile::EMPTY);
                        break;
                    case '^':
                        tiles.push_back(Tile::SPLITTER);
                        break;
                    case 'S':
                        if (!foundStart) {
                            tiles.push_back(Tile::EMPTY);
                            start = { .x = idx, .y = height };
                            foundStart = true;
                        } else {
                            return std::nullopt;
                        }
                        break;
                    default:
                        return std::nullopt;
                }
            }
            height++;
        }
        if (!foundWidth || !foundStart) {
            return std::nullopt;
        }
        return Grid(std::move(tiles), width, height, start);
    }

    /**
     * @brief Returns the number of times a beam splits while passing through
     * this grid.
     *
     * @return The number of times the beam splits while passing through this
     * grid.
     */
    isize splits() const {
        std::unordered_set<Position> splits;
        std::unordered_set<Position> prev;
        prev.insert(_start);
        std::unordered_set<Position> next;
        while (!prev.empty()) {
            for (const Position& position : prev) {
                Position down = { .x = position.x, .y = position.y + 1 };
                if (!exists(down)) {
                    continue;
                }
                Tile tile = _tiles[down.y * _width + down.x];
                if (tile == Tile::EMPTY) {
                    next.insert(down);
                } else {
                    splits.insert(down);
                    Position downLeft = {
                        .x = position.x - 1,
                        .y = position.y + 1
                    };
                    if (exists(downLeft)) {
                        next.insert(downLeft);
                    }
                    Position downRight = {
                        .x = position.x + 1,
                        .y = position.y + 1
                    };
                    if (exists(downRight)) {
                        next.insert(downRight);
                    }
                }
            }
            std::swap(prev, next);
            next.clear();
        }
        return std::ssize(splits);
    }

    /**
     * @brief Returns the number of timelines a beam ends up on while passing
     * through this grid.
     *
     * @return The number of timelines the beam ends up on while passing through
     * this grid.
     */
    isize timelines() const {
        std::vector<isize> prev(_width, 0);
        prev[_start.x] = 1;
        std::vector<isize> next(_width, 0);
        isize lost = 0;
        for (isize y = _start.y + 1; y < _height; y++) {
            for (isize x = 0; x < _width; x++) {
                isize count = prev[x];
                if (count == 0) {
                    continue;
                }
                if (_tiles[y * _width + x] == Tile::EMPTY) {
                    next[x] += count;
                } else {
                    if (x > 0) {
                        next[x - 1] += count;
                    } else {
                        lost += count;
                    }
                    if (x + 1 < _width) {
                        next[x + 1] += count;
                    } else {
                        lost += count;
                    }
                }
            }
            std::swap(prev, next);
            std::ranges::fill(next, 0);
        }
        return std::ranges::fold_left(prev, 0, std::plus<isize>()) + lost;
    }

};

int main() {
    std::optional<Grid> grid = Grid::parse();
    if (!grid) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize splits = grid->splits();
    isize timelines = grid->timelines();
    std::println("The beam splits {} times.", splits);
    std::println("The beam ends up on {} timelines.", timelines);
    return EXIT_SUCCESS;
}
