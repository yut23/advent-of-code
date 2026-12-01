/******************************************************************************
 * File:        day01.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-01
 *****************************************************************************/

#include "day01.hpp"
#include "lib.hpp"
#include "unit_test/pretty_print.hpp"
#include <algorithm> // for sort
#include <fstream>   // for ifstream
#include <iostream>  // for cout
#include <numeric>   // for accumulate

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    using namespace aoc::day01;
    auto ids = read_input(infile);
    auto frequencies = count_frequencies(ids);

    if constexpr (aoc::DEBUG) {
        std::cout << "before sorting: " << pretty_print::repr(frequencies)
                  << "\n";
    }

    std::ranges::sort(frequencies, {},
                      &decltype(frequencies)::value_type::second);

    if constexpr (aoc::DEBUG) {
        std::cout << "after sorting:  " << pretty_print::repr(frequencies)
                  << "\n";
    }

    int part1 =
        std::accumulate(frequencies.end() - 3, frequencies.end(), 1,
                        [](int acc, const auto &x) { return acc * x.first; });
    std::cout << part1 << "\n";

    int part2 =
        std::accumulate(frequencies.begin(), frequencies.begin() + 3, 1,
                        [](int acc, const auto &x) { return acc * x.first; });
    std::cout << part2 << "\n";

    return 0;
}
