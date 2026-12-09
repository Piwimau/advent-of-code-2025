#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
#include <print>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief An inventory of ingredients. */
class Inventory final {
private:

    /** @brief A range of ingredient IDs. */
    struct Range {

        /** @brief The first ingredient ID. */
        isize low;

        /** @brief The last ingredient ID (inclusive). */
        isize high;

    };

    /** @brief The fresh ingredient ID ranges. */
    std::vector<Range> _fresh;

    /** @brief The available ingredient IDs. */
    std::vector<isize> _ingredients;

    /**
     * @brief Constructs an inventory with the specified fresh ingredient ID
     * ranges and available ingredient IDs.
     *
     * @param[in] fresh       The fresh ingredient ID ranges.
     * @param[in] ingredients The available ingredient IDs.
     */
    constexpr Inventory(
        std::vector<Range> fresh,
        std::vector<isize> ingredients
    ) noexcept
        : _fresh(std::move(fresh)),
          _ingredients(std::move(ingredients)) { }

public:

    /**
     * @brief Parses an inventory from the standard input stream.
     *
     * @return The inventory parsed from the standard input stream, or
     * `std::nullopt` if an error occurred.
     */
    static std::optional<Inventory> parse() {
        std::vector<Range> fresh;
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line.empty()) {
                break;
            }
            isize low;
            isize high;
            if (
                (std::sscanf(line.c_str(), "%td-%td", &low, &high) != 2)
                    || (low < 0)
                    || (high < 0)
                    || (low > high)
            ) {
                return std::nullopt;
            }
            fresh.emplace_back(low, high);
        }
        std::vector<isize> ingredients;
        while (std::getline(std::cin, line)) {
            isize ingredient;
            if (
                (std::sscanf(line.c_str(), "%td", &ingredient) != 1)
                    || (ingredient < 0)
            ) {
                return std::nullopt;
            }
            ingredients.push_back(ingredient);
        }
        return Inventory(std::move(fresh), std::move(ingredients));
    }

    /**
     * @brief Returns the number of available fresh ingredients in this
     * inventory.
     *
     * @return The number of available fresh ingredients in this inventory.
     */
    constexpr isize available_fresh_ingredients() const noexcept {
        isize availableFreshIngredients = 0;
        for (isize ingredient : _ingredients) {
            for (const Range& range : _fresh) {
                if ((ingredient >= range.low) && (ingredient <= range.high)) {
                    availableFreshIngredients++;
                    break;
                }
            }
        }
        return availableFreshIngredients;
    }

    /**
     * @brief Returns the number of fresh ingredients in this inventory.
     *
     * @return The number of fresh ingredients in this inventory.
     */
    constexpr isize fresh_ingredients() const noexcept {
        std::vector<Range> fresh = _fresh;
        std::ranges::sort(fresh, std::less<isize>(), &Range::low);
        std::vector<Range> merged;
        for (const Range& range : fresh) {
            if (merged.empty() || (range.low > merged.back().high)) {
                merged.push_back(range);
            } else {
                merged.back().high = std::max(merged.back().high, range.high);
            }
        }
        return std::transform_reduce(
            merged.begin(),
            merged.end(),
            static_cast<isize>(0),
            std::plus<isize>(),
            [](const Range& range) { return range.high - range.low + 1; }
        );
    }

};

int main() {
    std::optional<Inventory> inventory = Inventory::parse();
    if (!inventory) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize availableFreshIngredients = inventory->available_fresh_ingredients();
    isize freshIngredients = inventory->fresh_ingredients();
    std::println(
        "{} available ingredient IDs are fresh.",
        availableFreshIngredients
    );
    std::println("{} ingredient IDs are fresh.", freshIngredients);
    return EXIT_SUCCESS;
}
