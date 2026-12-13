/******************************************************************************
 * File:        day10.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-12
 *****************************************************************************/

#include "day10.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto regions = aoc::day10::read_input(infile);

    long part1 = 1;
    for (const auto &region : regions) {
        part1 *= region.shortest_path_length();
    }

    std::cout << part1 << "\n";

    return 0;
}
