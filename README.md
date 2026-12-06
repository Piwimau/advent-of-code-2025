# 🎄 Advent of Code 2025 🎄

This repository contains my solutions for [Advent of Code
2025](https://adventofcode.com/2025), my fifth year of participation.

## What Is Advent of Code?

[Advent of Code](https://adventofcode.com/) is a series of small programming
puzzles created by [Eric Wastl](http://was.tl/). Every day from December 1st to
12th, a puzzle is released alongside an engaging fictional Christmas story. Each
puzzle consists of two parts, the second of which usually contains some
interesting twist or changing requirements and is only unlocked after completing
the first one. The objective is to solve all parts and collect stars ⭐ until
December 25th to save Christmas.

Personally, I see Advent of Code as a fun exercise to do during the Advent
season while waiting for Christmas. I often use it to learn a new programming
language or some advanced programming concepts. I can only encourage you to
participate as well – of course in a way that you find fun. Just get started and
learn more about Advent of Code [here](https://adventofcode.com/2025/about).

## About This Project

For this year of Advent of Code, I decided to go with `C++` again (like in the
previous year), as I really grew to like the language. Despite its complexities
and a few "ugly warts" here and there, I really appreciate the improved type
safety and language features like templates, operator overloading, and RAII,
which proved to be enormously helpful during the development of a few personal
projects. At the same time, `C++` still offers a lot of low-level control over
things like allocations and memory layout, such that I don't really miss `C` in
most cases. Overall, I think I've found a perfect middle ground and I'm looking
forward to improve my systems programming skills with projects like this in the
coming years.

The general structure of this project is as follows:

```plaintext
day-01-secret-entrance/
  resources/
    .gitkeep
  src/
    main.cpp
day-02-gift-shop/
  resources/
    .gitkeep
  src/
    main.cpp
...
day-12-christmas-tree-farm/
  ...
include/
  ...
.clang-format
.gitignore
LICENSE
meson.build
meson.options
README.md
```

The repository contains 12 standalone projects for the days of the Advent
calendar, organized into separate directories. Each one provides a `src`
directory with a `main.cpp` file in which the execution begins. In addition,
there is a `resources` directory which contains the puzzle description and my
personal input for that day. However, [as
requested](https://adventofcode.com/2025/about) by the creator of Advent of
Code, these are only present in my own private copy of the repository and
therefore not publicly available.

> If you're posting a code repository somewhere, please don't include parts of
> Advent of Code like the puzzle text or your inputs.

As a consequence, you will have to provide your own inputs for the days, as
described in more detail in the following section.

## Dependencies and Usage

If you want to try out one of my solutions, simply follow these steps below:

1. Ensure you have a compiler supporting the `C++23` standard (such as `GCC`,
   `Clang` or `MSVC`) installed on your machine.

2. Clone the repository (or download the source code) to a directory of your
   choice.

   ```shell
   git clone https://github.com/Piwimau/advent-of-code-2025 ./advent-of-code-2025
   cd ./advent-of-code-2025
   ```

3. Once you have downloaded the source code, you can configure the build
   process:

   ```shell
   meson setup build
   ```

   By default, this will configure the build process to produce unoptimized
   debug executables. To build optimized release executables instead, specify
   the `--buildtype=release` option:

   ```shell
   meson setup build --buildtype=release
   ```

   To build the solution for a specific day, run the following command, where
   `<day>` corresponds to the directory of the day (e.g.,
   `day-01-secret-entrance`):

   ```shell
   meson compile -C build <day>
   ```

4. To run the solution for a specific day, run the following command:

   ```shell
   meson compile -C build run-<day>
   ```

   Again, `<day>` corresponds to the directory of the day (e.g.,
   `day-01-secret-entrance`). Note that the solutions read the puzzle input from
   the standard input stream. The `run-<day>` target expects a file called
   `input.txt` in the `resources` directory of the selected day, which is used
   to redirect the standard input stream. [As explained
   above](#about-this-project), my input files are not included in the
   repository, so you'll have to create them yourself and paste your puzzle
   input into them. You can find your input for each day
   [here](https://adventofcode.com/2025) if you haven't downloaded it already.

## License

This project is licensed under the [MIT License](LICENSE). Feel free to
experiment with the code, adapt it to your own preferences, and share it with
others.
