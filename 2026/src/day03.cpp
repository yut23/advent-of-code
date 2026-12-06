/******************************************************************************
 * File:        day03.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-03
 *****************************************************************************/

#include "day03.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto grid = aoc::day03::read_input(infile);

    auto [part1, part2] = aoc::day03::count_squares(grid);
    std::cout << part1 << "\n";
    std::cout << part2 << "\n";

    return 0;
}
