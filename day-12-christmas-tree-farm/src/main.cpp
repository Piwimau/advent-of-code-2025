#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A region under a tree. */
struct Region {

    /** @brief The width of this region. */
    isize width;

    /** @brief The height of this region. */
    isize height;

    /** @brief The number of presents of each shape that need to fit. */
    std::vector<isize> counts;

};

/** @brief The width and height of the bounding box of each present. */
static constexpr isize PRESENT_SIZE = 3;

/**
 * @brief Parses the regions from the standard input stream.
 *
 * @return The parsed regions on success, or `std::nullopt` if an error
 * occurred.
 */
static std::optional<std::vector<Region>> parse_regions() {
    std::vector<Region> regions;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.contains('x')) {
            continue;
        }
        isize width;
        isize height;
        isize offset;
        if (
            (std::sscanf(
                line.c_str(),
                "%tdx%td: %tn",
                &width,
                &height,
                &offset
            ) != 2)
                || (width < 0)
                || (height < 0)
        ) {
            return std::nullopt;
        }
        std::vector<isize> counts;
        std::span<const char> s(line.begin() + offset, line.end());
        for (const auto& part : std::views::split(s, ' ')) {
            isize count;
            auto [ptr, ec] = std::from_chars(
                std::to_address(part.begin()),
                std::to_address(part.end()),
                count
            );
            if (
                (ptr != std::to_address(part.end()))
                    || (ec != std::errc())
                    || (count < 0)
            ) {
                return std::nullopt;
            }
            counts.push_back(count);
        }
        regions.emplace_back(width, height, std::move(counts));
    }
    return regions;
}

/**
 * @brief Returns the number of regions that can fit all of their presents.
 *
 * @param[in] regions The regions to check.
 * @return The number of regions that can fit all of their presents.
 *
 * @warning This approach relies on a property of the actual puzzle input, where
 * every region either has enough space to give each present its own 3x3 area,
 * or is far too small to fit the presents even with a perfect packing. In
 * particular, it does not even work for the example puzzle input.
 */
static constexpr isize fitting_regions(
    std::span<const Region> regions
) noexcept {
    isize fittingRegions = 0;
    for (const Region& region : regions) {
        isize presents = std::ranges::fold_left(
            region.counts,
            0,
            std::plus<isize>()
        );
        isize slots = (region.width / PRESENT_SIZE)
            * (region.height / PRESENT_SIZE);
        if (presents <= slots) {
            fittingRegions++;
        }
    }
    return fittingRegions;
}

int main() {
    std::optional<std::vector<Region>> regions = parse_regions();
    if (!regions) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize fittingRegions = fitting_regions(*regions);
    std::println("{} regions can fit all of their presents.", fittingRegions);
    return EXIT_SUCCESS;
}
