/******************************************************************************
 * File:        day11.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-13
 *****************************************************************************/

#include "day11.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto instructions = aoc::day11::read_input(infile);

    long part1 = 2026;
    for (const auto &instr : instructions) {
        part1 = instr.evaluate(part1);
    }
    std::cout << part1 << "\n";

    return 0;
}
