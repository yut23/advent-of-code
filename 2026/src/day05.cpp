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
    using namespace aoc::day05;

    auto buttons = read_input(infile);

    auto parents = solve_part_1(buttons);
    int part1 = 0;
    for (const auto &[value, _] : parents) {
        part1 += value;
        if constexpr (aoc::DEBUG) {
            auto path = construct_path(value, parents);
            std::cerr << value << ": ";
            if (path.empty()) {
                std::cerr << "(no buttons pushed)";
            } else {
                for (const auto idx : path) {
                    std::cerr << buttons[idx].desc;
                }
            }
            std::cerr << "\n";
        }
    }

    std::cout << part1 << "\n";

    return 0;
}
