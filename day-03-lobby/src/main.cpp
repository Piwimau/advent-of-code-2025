#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <print>
#include <span>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A bank of batteries. */
using Bank = std::vector<isize>;

/**
 * @brief Parses the banks from the standard input stream.
 *
 * @return The banks parsed from the standard input stream, or `std::nullopt` if
 * an error occurred.
 */
static std::optional<std::vector<Bank>> parse_banks() {
    std::vector<Bank> banks;
    std::string line;
    while (std::getline(std::cin, line)) {
        Bank bank;
        for (char c : line) {
            if ((c < '1') || (c > '9')) {
                return std::nullopt;
            }
            bank.push_back(c - '0');
        }
        if (std::ssize(bank) < 2) {
            return std::nullopt;
        }
        banks.push_back(bank);
    }
    return banks;
}

/**
 * @brief Returns the total joltage of the specified banks.
 *
 * @param[in] banks The banks of batteries.
 * @param[in] count The number of batteries to pick per bank.
 * @return The total joltage of the specified banks.
 */
static isize total_joltage(std::span<const Bank> banks, isize count) {
    isize totalJoltage = 0;
    for (const Bank& bank : banks) {
        isize maxJoltage = 0;
        auto start = bank.begin();
        for (isize remaining = count; remaining > 0; remaining--) {
            auto end = bank.end() - (remaining - 1);
            auto best = std::ranges::max_element(start, end);
            maxJoltage = maxJoltage * 10 + *best;
            start = best + 1;
        }
        totalJoltage += maxJoltage;
    }
    return totalJoltage;
}

int main() {
    std::optional<std::vector<Bank>> banks = parse_banks();
    if (!banks) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize totalTwo = total_joltage(*banks, 2);
    isize totalTwelve = total_joltage(*banks, 12);
    std::println(
        "The total joltage with two batteries per bank is {}.",
        totalTwo
    );
    std::println(
        "The total joltage with twelve batteries per bank is {}.",
        totalTwelve
    );
    return EXIT_SUCCESS;
}
