/******************************************************************************
 * File:        day09.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-11
 *****************************************************************************/

#include "day09.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;
    using namespace aoc::day09;

    auto mb = read_input(infile);

    if constexpr (aoc::DEBUG) {
        std::cerr << "Initial state:\n";
        print_board(std::cerr, mb);
        std::cerr << "\n";
    }
    int iteration = 1;
    while (fill_traces(mb)) {
        if constexpr (aoc::DEBUG) {
            std::cerr << "Iteration " << iteration << ":\n";
            print_board(std::cerr, mb);
            std::cerr << "\n";
        }
        iteration++;
    }

    std::cout << calculate_print_time(mb) << "\n";

    return 0;
}
