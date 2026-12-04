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

    std::cout << aoc::day03::count_squares(grid) << "\n";
    std::cout << aoc::day03::count_rotated_squares(grid) << "\n";

    return 0;
}
