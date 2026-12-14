/******************************************************************************
 * File:        day10.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-12
 *****************************************************************************/

#include "day10.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iomanip>  // for setw
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto regions = aoc::day10::read_input(infile);

    long part1 = 1;
    for (size_t i = 0; i < regions.size(); ++i) {
        const auto &region = regions[i];
        int length = region.shortest_path_length();
        if constexpr (!aoc::FAST) {
            std::cerr << "region " << i + 1 << ": length = " << length << "\n";
        }
        if constexpr (aoc::DEBUG && false) {
            region.distances.custom_print(std::cerr, [&](auto value) {
                if (value == std::numeric_limits<int>::max()) {
                    std::cerr << "   ";
                } else {
                    std::cerr << std::setw(2) << value << ' ';
                }
            });
        }
        part1 *= length;
    }
    std::cout << part1 << "\n";

    long part2 = 1;
    for (size_t i = 0; i < regions.size(); ++i) {
        int length = regions[i].shortest_instrs_broadcast();
        if constexpr (!aoc::FAST) {
            std::cerr << "region " << i + 1 << ": length = " << length << "\n";
        }
        part2 *= length;
    }
    std::cout << part2 << "\n";

    return 0;
}
