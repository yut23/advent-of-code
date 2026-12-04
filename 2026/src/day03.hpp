/******************************************************************************
 * File:        day03.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-03
 *****************************************************************************/

#ifndef DAY03_HPP_IAUX60LO
#define DAY03_HPP_IAUX60LO

#include "ds/grid.hpp" // for Grid
#include "lib.hpp"     // for read_lines
#include <iostream>    // for istream

namespace aoc::day03 {

auto read_input(std::istream &is) {
    return aoc::ds::Grid<char>{aoc::read_lines(is)};
}

int count_squares(const aoc::ds::Grid<char> &grid) {
    assert(grid.width == grid.height);

    int count = 0;
    for (int s = 1; s < grid.width; ++s) {
        for (int x = 0; x < grid.width - s; ++x) {
            for (int y = 0; y < grid.height - s; ++y) {
                if (grid.at(x, y) == '#' && grid.at(x + s, y) == '#' &&
                    grid.at(x, y + s) == '#' && grid.at(x + s, y + s) == '#') {
                    ++count;
                }
            }
        }
    }

    return count;
}

} // namespace aoc::day03

#endif /* end of include guard: DAY03_HPP_IAUX60LO */
