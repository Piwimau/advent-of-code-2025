#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <print>
#include <span>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A direction of a rotation. */
enum class Direction { LEFT, RIGHT };

/** @brief A rotation of a dial. */
struct Rotation {

    /** @brief The direction to rotate toward. */
    Direction direction;

    /** @brief The number of clicks to rotate. */
    isize clicks;

};

/** @brief When to check the dial. */
enum class Check { END, DURING_AND_END };

/** @brief The initial value of the dial. */
static constexpr isize DIAL_START = 50;

/** @brief The maximum value of the dial. */
static constexpr isize DIAL_MAX = 100;

/**
 * @brief Parses the rotations from the standard input stream.
 *
 * @return The rotations parsed from the standard input stream, or
 * `std::nullopt` if an error occurred.
 */
static std::optional<std::vector<Rotation>> parse_rotations() {
    std::vector<Rotation> rotations;
    std::string line;
    while (std::getline(std::cin, line)) {
        char direction;
        isize clicks;
        if (
            (std::sscanf(line.c_str(), "%c%td", &direction, &clicks) != 2)
                || ((direction != 'L') && (direction != 'R'))
                || (clicks < 0)
        ) {
            return std::nullopt;
        }
        rotations.emplace_back(
            (direction == 'L') ? Direction::LEFT : Direction::RIGHT,
            clicks
        );
    }
    return rotations;
}

/**
 * @brief Counts the number of times a dial reaches zero while following a
 * series of rotations.
 *
 * @param[in] rotations The series of rotations.
 * @param[in] when      When to check the dial.
 * @return The number of times the dial reaches zero.
 */
static isize count_zeros(
    std::span<const Rotation> rotations,
    Check when = Check::END
) noexcept {
    isize dial = DIAL_START;
    isize zeros = 0;
    for (const auto& [direction, clicks] : rotations) {
        if (when == Check::DURING_AND_END) {
            zeros += (direction == Direction::LEFT)
                ? (clicks + ((dial == 0) ? 0 : DIAL_MAX - dial)) / DIAL_MAX
                : (dial + clicks) / DIAL_MAX;
        }
        if (direction == Direction::LEFT) {
            dial = ((dial - clicks) % DIAL_MAX + DIAL_MAX) % DIAL_MAX;
        } else {
            dial = ((dial + clicks) % DIAL_MAX + DIAL_MAX) % DIAL_MAX;
        }
        if ((when == Check::END) && (dial == 0)) {
            zeros++;
        }
    }
    return zeros;
}

int main() {
    std::optional<std::vector<Rotation>> rotations = parse_rotations();
    if (!rotations) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize zerosEnd = count_zeros(*rotations);
    isize zerosDuringAndEnd = count_zeros(*rotations, Check::DURING_AND_END);
    std::println("Checking only at the end, the password is {}.", zerosEnd);
    std::println(
        "Checking during and at the end, the password is {}.",
        zerosDuringAndEnd
    );
    return EXIT_SUCCESS;
}
