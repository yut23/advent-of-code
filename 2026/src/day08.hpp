/******************************************************************************
 * File:        day08.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-08
 *****************************************************************************/

#ifndef DAY08_HPP_GBBKM6LZ
#define DAY08_HPP_GBBKM6LZ

#include "lib.hpp"   // for expect_input
#include <algorithm> // for reverse_copy
#include <cassert>   // for assert
#include <cstddef>   // for size_t
#include <iostream>  // for istream
#include <iterator>  // for back_inserter
#include <string>    // for string, getline

namespace aoc::day08 {

struct Params {
    std::string seed;
    size_t start;
    size_t length;
    size_t iter = 1;

    void extend_seed();
    std::string get_password();
};

auto read_input(std::istream &is) {
    Params params;
    is >> std::noskipws;
    assert(is);
    is >> aoc::expect_input("Seed: ");
    assert(is);
    is >> params.seed;
    assert(is);
    is >> aoc::expect_input("\nPassword start: ");
    assert(is);
    is >> params.start;
    assert(is);
    is >> aoc::expect_input("\nPassword length: ");
    assert(is);
    is >> params.length;
    assert(is);
    is >> aoc::expect_input("\n");
    assert(is);
    return params;
}

void Params::extend_seed() {
    std::ranges::reverse_copy(seed.substr(iter - 1, iter),
                              std::back_inserter(seed));
    ++iter;
}

std::string Params::get_password() {
    if constexpr (aoc::DEBUG) {
        std::cerr << "Step 0:\n" << seed << "\n\n";
    }
    while (seed.size() < start + length) {
        if constexpr (aoc::DEBUG) {
            if (iter < 12) {
                std::cerr << "Step " << iter << ":\n";
            }
        }
        extend_seed();
        if constexpr (aoc::DEBUG) {
            if (iter < 12) {
                std::cerr << seed << "\n\n";
            }
        }
    }

    return seed.substr(start - 1, length);
}

} // namespace aoc::day08

#endif /* end of include guard: DAY08_HPP_GBBKM6LZ */
