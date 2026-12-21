/******************************************************************************
 * File:        day11.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-13
 *****************************************************************************/

#include "day11.hpp"
#include "lib.hpp"
#include <algorithm> // for ranges::reverse
#include <chrono>    // for steady_clock, duration
#include <fstream>   // for ifstream
#include <iomanip>   // for setw, setprecision
#include <iostream>  // for cout, cerr, fixed, defaultfloat

int main(int argc, char **argv) {
    auto args = aoc::parse_args(argc, argv);
    using namespace aoc::day11;

    auto instructions = read_input(args.infile);

    long part1 = 2026;
    for (const auto &instr : instructions) {
        part1 = instr.evaluate(part1);
    }
    std::cout << part1 << "\n";

    std::ranges::reverse(instructions);
    RangeSet part2{}, tmp{};
    part2.insert(2026);
    int i = instructions.size() - 1;
    for (const auto &instr : instructions) {
        auto start = std::chrono::steady_clock::now();
        tmp.clear();
        for (auto rng : part2) {
            instr.invert(rng, tmp);
        }
        part2.swap(tmp);
        std::chrono::duration<float> elapsed =
            std::chrono::steady_clock::now() - start;
        if (aoc::DEBUG) {
            if (args.input_type == aoc::InputType::EXAMPLE) {
                std::cerr << i << ": " << part2 << "\n";
            } else {
                std::cerr << std::setw(3) << i << ": " << std::setw(10)
                          << part2.total_size() << ", " << part2.size()
                          << " ranges ";
                if (part2.size() <= 4) {
                    std::cerr << part2 << " ";
                }
                std::cerr << "(" << std::fixed << std::setprecision(2)
                          << elapsed.count() << std::defaultfloat << "s)\n";
            }
        }
        --i;
    }
    // if constexpr (aoc::DEBUG) {
    //     std::cerr << pretty_print::repr(part2) << "\n";
    // }
    std::cout << part2.total_size() << "\n";

    return 0;
}
