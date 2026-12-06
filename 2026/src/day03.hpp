/******************************************************************************
 * File:        day03.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-03
 *****************************************************************************/

#ifndef DAY03_HPP_IAUX60LO
#define DAY03_HPP_IAUX60LO

#include "ds/grid.hpp" // for Grid
#include <iostream>    // for istream

namespace aoc::day03 {

auto read_input(std::istream &is) {
    std::vector<std::basic_string<bool>> trees;
    std::string line;
    while (std::getline(is, line)) {
        std::basic_string<bool> tmp(line.size(), false);
        std::ranges::transform(line, tmp.begin(),
                               [](char c) { return c == '#'; });
        trees.push_back(std::move(tmp));
    }
    return aoc::ds::Grid<bool>(trees);
}

std::pair<int, int> count_squares(const aoc::ds::Grid<bool> &grid) {
    assert(grid.width == grid.height);

    int part1 = 0;
    int part2 = 0;
    for (int s = 1; s < grid.width; ++s) {
        for (int x_shift = 0; x_shift < s; ++x_shift) {
            for (int start_x = 0; start_x < grid.width - s; ++start_x) {
                for (int start_y = 0; start_y < grid.height - s; ++start_y) {
                    if (grid.at_unchecked(start_x + x_shift, start_y) &&
                        grid.at_unchecked(start_x + s, start_y + x_shift) &&
                        grid.at_unchecked(start_x + s - x_shift, start_y + s) &&
                        grid.at_unchecked(start_x, start_y + s - x_shift)) {
                        if (x_shift == 0) {
                            ++part1;
                        }
                        ++part2;
                    }
                }
            }
        }
    }

    return {part1, part2};
}

} // namespace aoc::day03

#endif /* end of include guard: DAY03_HPP_IAUX60LO */
