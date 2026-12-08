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

/** @brief A range of product IDs. */
struct Range {

    /** @brief The first product ID. */
    isize low;

    /** @brief The last product ID (inclusive). */
    isize high;

};

/** @brief A condition indicating when a product ID is invalid. */
enum class Condition { REPEATING_TWICE, REPEATING_AT_LEAST_TWICE };

/**
 * @brief Parses the ranges of product IDs from the standard input stream.
 *
 * @return The ranges of product IDs parsed from the standard input stream, or
 * `std::nullopt` if an error occurred.
 */
static std::optional<std::vector<Range>> parse_ranges() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        return std::nullopt;
    }
    std::vector<Range> ranges;
    for (auto part : std::views::split(line, ',')) {
        isize low;
        isize high;
        if (
            (std::sscanf(part.data(), "%td-%td", &low, &high) != 2)
                || (low < 0)
                || (high < 0)
                || (low > high)
        ) {
            return std::nullopt;
        }
        ranges.emplace_back(low, high);
    }
    return ranges;
}

/**
 * @brief Returns the sum of invalid product IDs in the specified ranges.
 *
 * @param[in] ranges    The ranges of product IDs to check.
 * @param[in] condition When a product ID counts as invalid.
 * @return The sum of invalid product IDs in the specified ranges.
 */
static isize sum_invalid(
    std::span<const Range> ranges,
    Condition condition = Condition::REPEATING_TWICE
) {
    isize sum = 0;
    for (const auto& [low, high] : ranges) {
        for (isize i = low; i <= high; i++) {
            std::string s = std::to_string(i);
            usize size = s.size();
            if (size < 2) {
                continue;
            }
            bool isInvalid;
            if (condition == Condition::REPEATING_TWICE) {
                if (size % 2 != 0) {
                    continue;
                }
                isInvalid = std::ranges::equal(
                    s.begin(),
                    s.begin() + size / 2,
                    s.begin() + size / 2,
                    s.end()
                );
            } else {
                isInvalid = (s + s).find(s, 1) != size;
            }
            if (isInvalid) {
                sum += i;
            }
        }
    }
    return sum;
}

int main() {
    std::optional<std::vector<Range>> ranges = parse_ranges();
    if (!ranges) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize sumTwice = sum_invalid(*ranges);
    isize sumAtLeastTwice = sum_invalid(
        *ranges,
        Condition::REPEATING_AT_LEAST_TWICE
    );
    std::println("The sum of the IDs repeating twice is {}.", sumTwice);
    std::println(
        "The sum of the IDs repeating at least twice is {}.",
        sumAtLeastTwice
    );
    return EXIT_SUCCESS;
}
