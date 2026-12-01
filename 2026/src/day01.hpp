/******************************************************************************
 * File:        day01.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-01
 *****************************************************************************/

#ifndef DAY01_HPP_N3EQYOHY
#define DAY01_HPP_N3EQYOHY

#include "lib.hpp"
#include <iostream>      // for istream
#include <unordered_map> // for unordered_map
#include <utility>       // for pair
#include <vector>        // for vector

namespace aoc::day01 {

auto read_input(std::istream &is) { return aoc::read_vector<int>(is); }

std::vector<std::pair<int, size_t>>
count_frequencies(const std::vector<int> &ids) {
    std::unordered_map<int, size_t> freq_map{};
    for (auto id : ids) {
        ++freq_map[id];
    }
    return {freq_map.begin(), freq_map.end()};
}

} // namespace aoc::day01

#endif /* end of include guard: DAY01_HPP_N3EQYOHY */
