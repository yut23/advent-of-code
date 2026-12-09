/******************************************************************************
 * File:        day08.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-08
 *****************************************************************************/

#include "day08.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto params = aoc::day08::read_input(infile);

    std::cout << params.get_password() << "\n";

    params.start += 100'000'000'000'000;
    std::cout << params.get_password() << "\n";

    return 0;
}
