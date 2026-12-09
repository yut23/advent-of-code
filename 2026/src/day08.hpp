/******************************************************************************
 * File:        day08.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-08
 *****************************************************************************/

#ifndef DAY08_HPP_GBBKM6LZ
#define DAY08_HPP_GBBKM6LZ

#include "lib.hpp"     // for expect_input
#include <algorithm>   // for reverse_copy
#include <cassert>     // for assert
#include <cmath>       // for ceil, sqrt
#include <cstddef>     // for size_t
#include <iostream>    // for istream
#include <string>      // for string
#include <string_view> // for string_view

namespace aoc::day08 {

struct Params {
    std::string seed;
    size_t start;
    size_t length;
    size_t initial_size;

    size_t offset = 0;
    size_t curr_iter = 1;

    /*
     * The total length of the seed after iteration N is:
     *   L = initial_size + sum(1..N)
     *     = initial_size + (N*(N+1))/2
     */
    constexpr size_t seed_size_after_iter(size_t iter) const {
        return initial_size + (iter * (iter + 1)) / 2;
    }

    constexpr size_t seed_size_before_iter(size_t iter) const {
        assert(iter > 0);
        return seed_size_after_iter(iter - 1);
    }

    /*
     * We need L >= target_size:
     *   target_size - initial_size = (N * (N+1))/2
     *   2*(target_size - initial_size) = N * (N+1)
     *   N^2 + N - 2*(target_size - initial_size) = 0
     *
     *   N = ceil((sqrt(8*(target_size - initial_size) + 1) - 1) / 2)
     */
    constexpr size_t iterations_required(size_t target_size) const {
        return std::ceil(
            (std::sqrt(8.0 * (target_size - initial_size) + 1) - 1) / 2);
    }

    template <typename Iter>
    size_t extend_seed(size_t iteration, Iter dest) const;
    std::string get_password();
};

auto read_input(std::istream &is) {
    Params params;
    is >> std::noskipws;
    is >> aoc::expect_input("Seed: ") >> params.seed;
    is >> aoc::expect_input("\nPassword start: ") >> params.start;
    is >> aoc::expect_input("\nPassword length: ") >> params.length;
    assert(is);
    params.initial_size = params.seed.size();
    return params;
}

template <typename Iter>
size_t Params::extend_seed(size_t iteration, Iter dest) const {
    std::ranges::reverse_copy(
        std::string_view(seed).substr(iteration - 1, iteration), dest);
    return iteration + 1;
}

std::string Params::get_password() {
    if constexpr (aoc::DEBUG) {
        if (curr_iter == 1) {
            std::cerr << "Step 0:\n" << seed << "\n\n";
        }
    }

    size_t target_size = start + length;
    size_t final_iter = iterations_required(target_size);
    // To generate the password, we have to read up through seed[2*N-2], so we
    // need to run normally until the seed is long enough.
    size_t intermediate_iter = iterations_required(2 * final_iter - 1);
    // std::back_inserter() has awful performance, so resize the seed buffer
    // (filling with '!' so I notice when debugging) and write to a normal
    // iterator
    seed.resize(seed_size_after_iter(intermediate_iter), '!');
    while (curr_iter <= intermediate_iter) {
        if constexpr (aoc::DEBUG) {
            if (curr_iter < 12) {
                std::cerr << "Step " << curr_iter << ":\n";
            }
        }
        curr_iter = extend_seed(
            curr_iter, seed.begin() + seed_size_before_iter(curr_iter));
        if constexpr (aoc::DEBUG) {
            if (curr_iter < 13) {
                std::cerr << seed.substr(0, seed_size_before_iter(curr_iter))
                          << "\n\n";
            }
        }
    }
    assert(seed.size() >= 2 * final_iter - 1);

    // jump directly to right before the final iteration (in case the password
    // is split between the two)
    if constexpr (aoc::DEBUG) {
        std::cerr << "Extended seed up to iteration " << curr_iter - 1
                  << ", now jumping to output of iteration " << final_iter - 1
                  << "...\n";
    }
    size_t buffer_start = seed_size_before_iter(final_iter - 1);
    std::string password_buffer(seed_size_after_iter(final_iter) - buffer_start,
                                '!');
    extend_seed(final_iter - 1, password_buffer.begin());
    extend_seed(final_iter, password_buffer.begin() + final_iter - 1);

    return password_buffer.substr(start - buffer_start - 1, length);
}

} // namespace aoc::day08

#endif /* end of include guard: DAY08_HPP_GBBKM6LZ */
