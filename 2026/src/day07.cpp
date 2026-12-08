/******************************************************************************
 * File:        day07.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-07
 *****************************************************************************/

#include "day07.hpp"
#include "lib.hpp"
#include <iostream> // for cout

int main(int argc, char **argv) {
    auto args = aoc::parse_args(argc, argv);
    auto location_instructions =
        aoc::day07::LocationInstructions::read(args.infile);

    location_instructions.solve_system();
    aoc::Pos shovel = location_instructions.get_position("SHOVEL");
    std::cout << shovel.x << "," << shovel.y << "\n";

    if (args.input_type != aoc::InputType::EXAMPLE) {
        aoc::Pos x = location_instructions.get_position("X");
        std::cout << x.x << "," << x.y << "\n";
    }

    return 0;
}
