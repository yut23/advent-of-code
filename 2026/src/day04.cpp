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

    int part1 = 0;
    for (const auto &barcode : barcodes) {
        std::string instructions = aoc::day04::min_instructions(barcode);
        if constexpr (aoc::DEBUG) {
            std::cerr << barcode << ", " << instructions.size() << ": "
                      << pretty_print::repr(instructions) << "\n";
        }
        part1 += instructions.size();
    }
    std::cout << part1 << "\n";

    return 0;
}
