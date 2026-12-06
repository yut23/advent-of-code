/******************************************************************************
 * File:        day06.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-06
 *****************************************************************************/

#include "day06.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto graph = aoc::day06::read_input(infile);

    int part1 = aoc::day06::find_center(graph);
    std::cout << part1 << "\n";

    return 0;
}
