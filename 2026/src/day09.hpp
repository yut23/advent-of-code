/******************************************************************************
 * File:        day09.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-11
 *****************************************************************************/

#ifndef DAY09_HPP_U4F1LAHJ
#define DAY09_HPP_U4F1LAHJ

#include "ds/grid.hpp"
#include "lib.hpp" // for read_vector
#include "unit_test/pretty_print.hpp"
#include <algorithm> // for ranges::set_difference
#include <cassert>   // for assert
#include <iostream>  // for istream
#include <iterator>  // for inserter, next
#include <optional>  // for optional, nullopt
#include <set>       // for set
#include <string>    // for string, getline
#include <vector>    // for vector
// IWYU pragma: no_include <initializer_list>  // for DIRECTIONS
// IWYU pragma: no_include <functional>  // for ranges::set_difference

namespace aoc::day09 {

using Mainboard = aoc::ds::Grid<char>;

auto read_input(std::istream &is) {
    std::vector<std::string> lines = aoc::read_vector<std::string>(is);
    return Mainboard(lines);
}

/**
 * Returns true if a trace entering c from incoming_dir is connected, false if
 * it is blocked, and nullopt if unknown.
 */
std::optional<bool> check_connection(char c, AbsDirection incoming_dir) {
    if (c == '.') {
        return std::nullopt;
    }
    if (c == '#') {
        return false;
    }
    switch (incoming_dir) {
    case AbsDirection::north:
        return c == '|' || c == 'F' || c == '7';
    case AbsDirection::south:
        return c == '|' || c == 'L' || c == 'J';
    case AbsDirection::east:
        return c == '-' || c == '7' || c == 'J';
    case AbsDirection::west:
        return c == '-' || c == 'F' || c == 'L';
    }
    assert(false);
    return std::nullopt;
}

void print_board(std::ostream &os, const Mainboard &mb) {
    mb.custom_print(os, [&os](char c) { os << c; });
}

bool fill_traces(Mainboard &mb) {
    bool did_something = false;

    mb.for_each([&](char &c, const Pos &curr_pos) {
        if (c != '.')
            return;
        std::set<AbsDirection> connected{};
        std::set<AbsDirection> blocked{};

        // check which directions are open or blocked
        for (auto dir : DIRECTIONS) {
            auto pos = curr_pos + Delta(dir, true);
            std::optional<bool> conn;
            if (!mb.in_bounds(pos)) {
                conn = false;
            } else {
                conn = check_connection(mb[pos], dir);
            }
            if (conn.has_value()) {
                if (*conn) {
                    connected.insert(dir);
                } else {
                    blocked.insert(dir);
                }
            }
        }

        assert(connected.size() <= 2);
        if (blocked.size() == 2) {
            // only one option, by process of elimination
            std::ranges::set_difference(
                DIRECTIONS, blocked, std::inserter(connected, connected.end()));
            assert(connected.size() == 2);
        }
        if (connected.size() == 2) {
            if constexpr (aoc::DEBUG)
                std::cerr << curr_pos << ": " << pretty_print::repr(connected)
                          << " -> ";
            //  only one option
            auto d1 = *connected.begin();
            auto d2 = *std::next(connected.begin());
            if (d1 == AbsDirection::north) {
                if (d2 == AbsDirection::east) {
                    c = 'L';
                } else if (d2 == AbsDirection::south) {
                    c = '|';
                } else if (d2 == AbsDirection::west) {
                    c = 'J';
                }
            } else if (d1 == AbsDirection::east) {
                if (d2 == AbsDirection::south) {
                    c = 'F';
                } else if (d2 == AbsDirection::west) {
                    c = '-';
                }
            } else if (d1 == AbsDirection::south && d2 == AbsDirection::west) {
                c = '7';
            }
            assert(c != '.');
            if constexpr (aoc::DEBUG)
                std::cerr << c << "\n";
            did_something = true;
        }
    });

    return did_something;
}

long get_print_time(char c) {
    switch (c) {
    case '.':
    case '#':
        return 0;
    case '|':
        return 2;
    case '-':
        return 3;
    case 'F':
        return 5;
    case '7':
        return 7;
    case 'L':
        return 11;
    case 'J':
        return 13;
    }
    assert(false);
    return -1;
}

long calculate_print_time(const Mainboard &mb) {
    long time = 0;
    mb.for_each([&time](char c, Pos pos) {
        time += get_print_time(c) * (1 + pos.y + pos.x * 1000);
    });
    return time;
}

} // namespace aoc::day09

#endif /* end of include guard: DAY09_HPP_U4F1LAHJ */
