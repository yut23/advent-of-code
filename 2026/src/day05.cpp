/******************************************************************************
 * File:        day05.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-05
 *****************************************************************************/

#include "day05.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto buttons = aoc::day05::read_input(infile);

    int part1 = aoc::day05::solve<aoc::PART_1>(buttons);
    std::cout << part1 << "\n";

    int part2 = aoc::day05::solve<aoc::PART_2>(buttons);
    std::cout << part2 << "\n";

    return 0;
}
