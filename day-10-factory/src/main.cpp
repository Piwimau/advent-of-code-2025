#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief A machine to be initialized. */
class Machine final {
private:

    /** @brief The effect of pressing a subset of buttons exactly once. */
    struct Pattern {

        /** @brief The resulting joltage levels. */
        std::vector<isize> joltages;

        /** @brief The number of button presses. */
        isize presses;

    };

    /** @brief The required indicator lights. */
    u64 _lights;

    /** @brief The available buttons. */
    std::vector<u64> _buttons;

    /** @brief The required joltage levels. */
    std::vector<isize> _joltages;

    /**
     * @brief Constructs a machine with the specified required indicator lights,
     * available buttons, and required joltage levels.
     *
     * @param[in] lights   The required indicator lights.
     * @param[in] buttons  The available buttons.
     * @param[in] joltages The required joltage levels.
     */
    constexpr Machine(
        u64 lights,
        std::vector<u64> buttons,
        std::vector<isize> joltages
    ) noexcept
        : _lights(lights),
          _buttons(std::move(buttons)),
          _joltages(std::move(joltages)) { }

    /**
     * @brief Returns the fewest number of button presses required to configure
     * the indicator lights.
     *
     * @param[in] idx     The index of the current button.
     * @param[in] lights  The current indicator lights.
     * @param[in] presses The current number of button presses.
     * @return The fewest number of button presses required to configure the
     * indicator lights, or `std::nullopt` if this is impossible.
     */
    std::optional<isize> fewest_presses_lights(
        isize idx,
        u64 lights,
        isize presses
    ) const noexcept {
        if (lights == _lights) {
            return presses;
        }
        if (idx >= std::ssize(_buttons)) {
            return std::nullopt;
        }
        std::optional<isize> dontPressAndContinue = fewest_presses_lights(
            idx + 1,
            lights,
            presses
        );
        std::optional<isize> pressAndContinue = fewest_presses_lights(
            idx + 1,
            lights ^ _buttons[idx],
            presses + 1
        );
        if (!dontPressAndContinue) {
            return pressAndContinue;
        }
        if (!pressAndContinue) {
            return dontPressAndContinue;
        }
        return std::min(*dontPressAndContinue, *pressAndContinue);
    }

    /**
     * @brief Returns the effects of pressing each possible subset of buttons
     * exactly once, grouped by the parity of the resulting joltage levels.
     *
     * @return The effects of all subsets of buttons, grouped by parity.
     */
    std::unordered_map<u64, std::vector<Pattern>> patterns() const {
        std::unordered_map<u64, std::vector<Pattern>> patterns;
        for (u64 subset = 0; subset < 1ULL << std::ssize(_buttons); subset++) {
            Pattern pattern = {
                .joltages = std::vector<isize>(std::ssize(_joltages), 0),
                .presses = 0
            };
            u64 parity = 0;
            for (isize button = 0; button < std::ssize(_buttons); button++) {
                if (((subset >> button) & 1) == 0) {
                    continue;
                }
                pattern.presses++;
                for (isize idx = 0; idx < std::ssize(_joltages); idx++) {
                    if (((_buttons[button] >> idx) & 1) != 0) {
                        pattern.joltages[idx]++;
                        parity ^= 1ULL << idx;
                    }
                }
            }
            patterns[parity].emplace_back(std::move(pattern));
        }
        return patterns;
    }

    /**
     * @brief Returns the fewest number of button presses required to configure
     * the specified joltages.
     *
     * @param[in] joltages The required joltage levels.
     * @param[in] patterns The effects of all subsets of buttons, grouped by
     *                     parity.
     * @param[in] cache    The already known results for joltage levels.
     * @return The fewest number of button presses required to configure the
     * joltages, or `std::nullopt` if this is impossible.
     */
    std::optional<isize> fewest_presses_joltages(
        const std::vector<isize>& joltages,
        const std::unordered_map<u64, std::vector<Pattern>>& patterns,
        std::map<std::vector<isize>, std::optional<isize>>& cache
    ) const {
        if (std::ranges::all_of(joltages, [](isize j) { return j == 0; })) {
            return 0;
        }
        if (auto it = cache.find(joltages); it != cache.end()) {
            return it->second;
        }
        u64 parity = 0;
        for (const auto& [idx, joltage] : std::views::enumerate(joltages)) {
            parity |= static_cast<u64>(joltage & 1) << idx;
        }
        std::optional<isize> fewestPresses;
        if (auto it = patterns.find(parity); it != patterns.end()) {
            std::vector<isize> remaining(std::ssize(joltages));
            for (const auto& [effect, presses] : it->second) {
                bool isPossible = true;
                for (isize idx = 0; idx < std::ssize(joltages); idx++) {
                    isize difference = joltages[idx] - effect[idx];
                    if (difference < 0) {
                        isPossible = false;
                        break;
                    }
                    remaining[idx] = difference / 2;
                }
                if (!isPossible) {
                    continue;
                }
                std::optional<isize> result = fewest_presses_joltages(
                    remaining,
                    patterns,
                    cache
                );
                if (result) {
                    isize totalPresses = presses + (2 * *result);
                    if (!fewestPresses || (totalPresses < *fewestPresses)) {
                        fewestPresses = totalPresses;
                    }
                }
            }
        }
        cache.try_emplace(joltages, fewestPresses);
        return fewestPresses;
    }

public:

    /**
     * @brief Parses a machine from a string.
     *
     * @param[in] s The string to parse.
     * @return The parsed machine on success, or `std::nullopt` on failure.
     */
    static std::optional<Machine> parse(const std::string& s) {
        auto parts = std::views::split(s, ' ');
        auto it = parts.begin();
        if (it == parts.end()) {
            return std::nullopt;
        }
        std::span<const char> part = *it;
        if (part.empty() || (part.front() != '[') || (part.back() != ']')) {
            return std::nullopt;
        }
        u64 lights = 0;
        for (
            const auto& [idx, c]
                : std::views::take(part, std::ssize(part) - 1)
                    | std::views::drop(1)
                    | std::views::enumerate
        ) {
            if (idx >= std::numeric_limits<u64>::digits) {
                return std::nullopt;
            }
            if (c == '#') {
                lights |= 1ULL << idx;
            } else if (c != '.') {
                return std::nullopt;
            }
        }
        it++;
        std::vector<u64> buttons;
        std::vector<isize> joltages;
        while (it != parts.end()) {
            part = *it;
            if (part.empty()) {
                return std::nullopt;
            }
            if (part.front() == '(') {
                if ((part.back() != ')') || !joltages.empty()) {
                    return std::nullopt;
                }
                part = part.subspan(1, part.size() - 2);
                if (part.empty()) {
                    return std::nullopt;
                }
                u64 button = 0;
                for (const auto& p : std::views::split(part, ',')) {
                    isize idx;
                    auto [ptr, ec] = std::from_chars(
                        std::to_address(p.begin()),
                        std::to_address(p.end()),
                        idx
                    );
                    if (
                        (ptr != std::to_address(p.end()))
                            || (ec != std::errc())
                            || (idx < 0)
                            || (idx >= std::numeric_limits<u64>::digits)
                    ) {
                        return std::nullopt;
                    }
                    button |= 1ULL << idx;
                }
                buttons.push_back(button);
            } else if (part.front() == '{') {
                if ((part.back() != '}') || buttons.empty()) {
                    return std::nullopt;
                }
                part = part.subspan(1, part.size() - 2);
                if (part.empty()) {
                    return std::nullopt;
                }
                for (const auto& p : std::views::split(part, ',')) {
                    isize joltage;
                    auto [ptr, ec] = std::from_chars(
                        std::to_address(p.begin()),
                        std::to_address(p.end()),
                        joltage
                    );
                    if (
                        (ptr != std::to_address(p.end()))
                            || (ec != std::errc())
                            || (joltage < 0)
                    ) {
                        return std::nullopt;
                    }
                    joltages.push_back(joltage);
                }
            } else {
                return std::nullopt;
            }
            it++;
        }
        return Machine(lights, std::move(buttons), std::move(joltages));
    }

    /**
     * @brief Returns the fewest number of button presses required to configure
     * the indicator lights.
     *
     * @return The fewest number of button presses required to configure the
     * indicator lights.
     */
    isize fewest_presses_lights() const noexcept {
        std::optional<isize> fewestPresses = fewest_presses_lights(0, 0, 0);
        return fewestPresses.value_or(-1);
    }

    /**
     * @brief Returns the fewest number of button presses required to configure
     * the joltages.
     *
     * @return The fewest number of button presses required to configure the
     * joltages.
     */
    isize fewest_presses_joltages() const noexcept {
        std::map<std::vector<isize>, std::optional<isize>> cache;
        std::optional<isize> fewestPresses = fewest_presses_joltages(
            _joltages,
            patterns(),
            cache
        );
        return fewestPresses.value_or(-1);
    }

};

/**
 * @brief Parses the machines from the standard input stream.
 *
 * @return The parsed machines on success, or `std::nullopt` if an error
 * occurred.
 */
static std::optional<std::vector<Machine>> parse_machines() {
    std::vector<Machine> machines;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::optional<Machine> machine = Machine::parse(line);
        if (!machine) {
            return std::nullopt;
        }
        machines.emplace_back(std::move(*machine));
    }
    return machines;
}

int main() {
    std::optional<std::vector<Machine>> machines = parse_machines();
    if (!machines) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize fewestPressesLights = std::transform_reduce(
        machines->begin(),
        machines->end(),
        static_cast<isize>(0),
        std::plus<isize>(),
        [](const Machine& machine) { return machine.fewest_presses_lights(); }
    );
    isize fewestPressesJoltages = std::transform_reduce(
        machines->begin(),
        machines->end(),
        static_cast<isize>(0),
        std::plus<isize>(),
        [](const Machine& machine) { return machine.fewest_presses_joltages(); }
    );
    std::println(
        "The fewest button presses for the indicator lights is {}.",
        fewestPressesLights
    );
    std::println(
        "The fewest button presses for the joltages is {}.",
        fewestPressesJoltages
    );
    return EXIT_SUCCESS;
}
