/******************************************************************************
 * File:        day07.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-07
 *****************************************************************************/

#include "day07.hpp"
#include "lib.hpp"
#include <fstream>  // for ifstream
#include <iostream> // for cout

int main(int argc, char **argv) {
    std::ifstream infile = aoc::parse_args(argc, argv).infile;

    auto instruction_follower = aoc::day07::InstructionFollower::read(infile);

    aoc::Pos shovel = instruction_follower.find_position("SHOVEL");
    std::cout << shovel.x << "," << shovel.y << "\n";

    return 0;
}
