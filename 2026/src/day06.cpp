/******************************************************************************
 * File:        day06.cpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-06
 *****************************************************************************/

#include "day06.hpp"
#include "lib.hpp"
#include <iostream> // for cout

int main(int argc, char **argv) {
    auto args = aoc::parse_args(argc, argv);
    auto graph = aoc::day06::LightGraph::read(args.infile);

    int part1 = graph.find_center();
    std::cout << part1 << "\n";

    std::array<aoc::day06::Key, 3> known_lights{1, 2, 3};
    std::array<aoc::Pos, 3> known_positions;
    aoc::day06::Key target;
    if (args.input_type == aoc::InputType::EXAMPLE) {
        target = 7;
        known_positions = {
            aoc::Pos(11, 20),
            aoc::Pos(10, 22),
            aoc::Pos(12, 20),
        };
    } else {
        target = 2026;
        known_positions = {
            aoc::Pos(47, 30),
            aoc::Pos(29, 59),
            aoc::Pos(56, 35),
        };
    }
    graph.assign_positions(known_lights, known_positions);
    auto part2 = *graph.get_light(target).position;
    std::cout << part2.x << "," << part2.y << "\n";

    return 0;
}
