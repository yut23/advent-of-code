/******************************************************************************
 * File:        day04.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-04
 *****************************************************************************/

#include "day04.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto barcodes = aoc::day04::read_input(infile);

    size_t part1 = 0;
    std::string instructions, full_barcode;
    for (const auto &barcode : barcodes) {
        instructions = aoc::day04::min_instructions(barcode);
        part1 += instructions.size();
        full_barcode += barcode;
    }
    std::cout << part1 << "\n";

    instructions = aoc::day04::min_instructions(full_barcode);
    std::cout << instructions.size() << "\n";

    return 0;
}
