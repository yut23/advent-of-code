/******************************************************************************
 * File:        day02.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-02
 *****************************************************************************/

#ifndef DAY02_HPP_UQLCYR2G
#define DAY02_HPP_UQLCYR2G

#include <stdexcept>   // for out_of_range
#include <string_view> // for string_view

namespace aoc::day02 {

constexpr std::string_view lookup = "roygbv";
constexpr size_t MODULUS = lookup.size();

int char_to_index(char c) {
    size_t value = lookup.find(c);
    if (value == lookup.npos) {
        throw std::out_of_range("char must be one of roygbv");
    }
    return static_cast<int>(value);
}

int advance(int current, int next) {
    return current + (next - (current % MODULUS) - 1 + MODULUS) % MODULUS + 1;
}

} // namespace aoc::day02

#endif /* end of include guard: DAY02_HPP_UQLCYR2G */
