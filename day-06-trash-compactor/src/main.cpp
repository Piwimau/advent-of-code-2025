#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
#include <print>
#include <ranges>
#include <string>
#include <vector>
#include "aoc/types.hpp"

using namespace aoc;

/** @brief An operation. */
enum class Operation { ADD, MULTIPLY };

/** @brief An order for interpreting a number. */
enum class Order { HUMAN, CEPHALOPOD };

/** @brief A problem. */
struct Problem {

    /** @brief The rows of this problem. */
    std::vector<std::string> rows;

    /** @brief The operation to apply in this problem. */
    Operation operation;

    /**
     * @brief Returns the solution of this problem.
     *
     * @param[in] order The order for interpreting numbers.
     * @return The solution of this problem.
     */
    constexpr isize solution(Order order = Order::HUMAN) const {
        std::vector<isize> numbers;
        if (order == Order::HUMAN) {
            for (const std::string& row : rows) {
                isize number = 0;
                for (char c : row) {
                    if (c != ' ') {
                        number = number * 10 + (c - '0');
                    }
                }
                numbers.push_back(number);
            }
        } else {
            for (isize col = 0; col < std::ssize(rows.front()); col++) {
                isize number = 0;
                for (const std::string& row : rows) {
                    if (row[col] != ' ') {
                        number = number * 10 + (row[col] - '0');
                    }
                }
                numbers.push_back(number);
            }
        }
        return (operation == Operation::ADD)
            ? std::ranges::fold_left(numbers, 0, std::plus<isize>())
            : std::ranges::fold_left(numbers, 1, std::multiplies<isize>());
    }

};

/**
 * @brief Parses the problems from the standard input stream.
 *
 * @return The parsed problems on success, or `std::nullopt` if an error
 * occurred.
 */
static std::optional<std::vector<Problem>> parse_problems() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(std::move(line));
    }
    if (std::ssize(lines) < 2) {
        return std::nullopt;
    }
    isize width = std::ranges::max(
        std::views::transform(
            lines,
            [](const std::string& line) { return std::ssize(line); }
        )
    );
    for (std::string& line : lines) {
        line.resize(width, ' ');
    }
    const std::string& operations = lines.back();
    std::vector<isize> starts;
    for (isize i = 0; i < width; i++) {
        if ((operations[i] == '+') || (operations[i] == '*')) {
            starts.push_back(i);
        } else if (operations[i] != ' ') {
            return std::nullopt;
        }
    }
    if (starts.empty() || (starts.front() != 0)) {
        return std::nullopt;
    }
    std::vector<Problem> problems;
    for (isize i = 0; i < std::ssize(starts); i++) {
        isize begin = starts[i];
        isize end = (i + 1 < std::ssize(starts)) ? starts[i + 1] - 1 : width;
        Problem problem = {
            .rows = { },
            .operation = (operations[begin] == '+')
                ? Operation::ADD
                : Operation::MULTIPLY
        };
        for (isize j = 0; j + 1 < std::ssize(lines); j++) {
            problem.rows.push_back(lines[j].substr(begin, end - begin));
        }
        problems.push_back(std::move(problem));
    }
    return problems;
}

int main() {
    std::optional<std::vector<Problem>> problems = parse_problems();
    if (!problems) {
        std::println(stderr, "An error occurred while reading the input file.");
        return EXIT_FAILURE;
    }
    isize totalHuman = std::transform_reduce(
        problems->begin(),
        problems->end(),
        static_cast<isize>(0),
        std::plus<isize>(),
        [](const Problem& problem) { return problem.solution(Order::HUMAN); }
    );
    isize totalCephalopod = std::transform_reduce(
        problems->begin(),
        problems->end(),
        static_cast<isize>(0),
        std::plus<isize>(),
        [](const Problem& problem) {
            return problem.solution(Order::CEPHALOPOD);
        }
    );
    std::println("The total in human order is {}.", totalHuman);
    std::println("The total in cephalopod order is {}.", totalCephalopod);
    return EXIT_SUCCESS;
}
