/******************************************************************************
 * File:        day02.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-02
 *****************************************************************************/

#include "day02.hpp"
#include "lib.hpp"
#include <algorithm> // for ranges::sort
#include <fstream>   // for ifstream
#include <iostream>  // for cout
#include <numeric>   // for accumulate
#include <string>    // for string
#include <vector>    // for vector

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;
    using namespace aoc::day02;

    std::string program_str;
    infile >> program_str;
    std::vector<int> program(program_str.size());
    std::ranges::transform(program_str, program.begin(), &char_to_index);

    int part1 = std::accumulate(program.begin(), program.end(), 0, &advance);
    std::cout << part1 << "\n";

    // sorting the program in the order rvbgyo gives the longest distance
    std::ranges::sort(program, {},
                      [](int x) { return (MODULUS - x) % MODULUS; });

    int part2 = std::accumulate(program.begin(), program.end(), 0, &advance);
    std::cout << part2 << "\n";

    return 0;
}
