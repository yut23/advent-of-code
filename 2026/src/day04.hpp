/******************************************************************************
 * File:        day04.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-04
 *****************************************************************************/

#ifndef DAY04_HPP_AUPB4FYQ
#define DAY04_HPP_AUPB4FYQ

#include "lib.hpp"
#include "unit_test/pretty_print.hpp" // for repr
#include <iostream>                   // for istream
#include <optional>                   // for optional

namespace aoc::day04 {

auto read_input(std::istream &is) { return aoc::read_lines(is); }

std::optional<std::string> try_instructions(const std::string &barcode,
                                            size_t len) {
    std::string instructions(len, '?');
    for (size_t i = 0; i < barcode.size(); ++i) {
        char &instr = instructions[i % len];
        if (instr == '?') {
            instr = barcode[i];
        } else if (barcode[i] != '?' && instr != barcode[i]) {
            if constexpr (aoc::DEBUG && false) {
                using pretty_print::repr;
                std::string full_instructions(i + 1, ' ');
                for (size_t j = 0; j <= i; ++j) {
                    full_instructions[j] = instructions[j % len];
                }
                std::cerr << barcode << ", " << len << ": failed at index " << i
                          << " with " << repr(full_instructions) << ": "
                          << repr(instr) << " != " << repr(barcode[i]) << "\n";
            }
            return std::nullopt;
        }
    }
    return instructions;
}

std::string min_instructions(const std::string &barcode) {
    for (size_t len = 1; len <= barcode.size(); ++len) {
        auto result = try_instructions(barcode, len);
        if (result) {
            std::string instructions = result.value();
            if constexpr (aoc::DEBUG) {
                std::cerr << barcode << ", " << instructions.size() << ": "
                          << pretty_print::repr(instructions) << "\n";
            }
            return instructions;
        }
    }
    assert(false);
    return barcode;
}

} // namespace aoc::day04

#endif /* end of include guard: DAY04_HPP_AUPB4FYQ */
