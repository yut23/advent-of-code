/******************************************************************************
 * File:        day02.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-02
 *****************************************************************************/

#include "day02.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;
    using namespace aoc::day02;

    std::string program;
    infile >> program;

    int position = 0;
    for (char c : program) {
        uint8_t idx = char_to_index(c);
        position += distance(position, idx);
    }

    std::cout << position << "\n";

    return 0;
}
