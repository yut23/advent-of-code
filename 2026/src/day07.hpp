/******************************************************************************
 * File:        day07.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-07
 *****************************************************************************/

#ifndef DAY07_HPP_7VQTRHVE
#define DAY07_HPP_7VQTRHVE

#include "ds/grid.hpp"    // for Grid
#include "gauss_elim.hpp" // for gauss_jordan_fraction_free
#include "lib.hpp"        // for Pos, expect_input, read_vector, read_csv
#include <array>          // for array
#include <cassert>        // for assert
#include <iostream>       // for istream, cerr
#include <memory>         // for unique_ptr, make_unique
#include <sstream>        // for istringstream
#include <string>         // for string, getline
#include <unordered_map>  // for unordered_map
#include <utility>        // for pair
#include <vector>         // for vector

namespace aoc::day07 {

struct Instruction {
    // coefficients and variable names for the left-hand side of the pair of
    // equations
    std::vector<std::pair<int, std::string>> lhs;
    // right-hand side of the pair of equations
    Pos rhs;
};

class LocationInstructions {
  private:
    // each position has two columns in the left-hand side
    // each instruction has two rows in the linear system
    std::unordered_map<std::string, aoc::GenericPos<size_t>> loc_cols;

    std::unique_ptr<aoc::ds::Grid<int>> lhs;
    std::vector<int> rhs;

    void add_location(const std::string &key) {
        if (loc_cols.try_emplace(key, next_loc_idx).second) {
            next_loc_idx.x += 2;
            next_loc_idx.y += 2;
        }
    }
    aoc::GenericPos<size_t> get_location(const std::string &key) {
        return loc_cols.at(key);
    }

  public:
    static LocationInstructions read(std::istream &is);
    void solve_system();
    Pos get_position(const std::string &key) const;
    GenericPos<size_t> next_loc_idx{0, 1};
};

LocationInstructions LocationInstructions::read(std::istream &is) {
    // read file line-by-line
    LocationInstructions li;
    std::string line;
    std::vector<Instruction> instructions;
    while (std::getline(is, line)) {
        std::string name;
        std::vector<std::string> rest;
        {
            std::istringstream iss(line);
            iss >> name >> aoc::expect_input("is");
            rest = aoc::read_vector<std::string>(iss);
        }
        li.add_location(name);
        if (rest[0] == "at") {
            std::istringstream iss(rest[1]);
            auto pos_parts = aoc::read_csv<int>(iss);
            // name = shift
            instructions.push_back({
                .lhs = {{1, name}},
                .rhs = {pos_parts[0], pos_parts[1]},
            });
        } else if (rest[1] == "from") {
            std::istringstream iss(rest[0]);
            auto shift_parts = aoc::read_csv<int>(iss);
            const std::string &other = rest[2];
            li.add_location(other);
            instructions.push_back({
                .lhs = {{1, name}, {-1, other}},
                .rhs = {shift_parts[0], shift_parts[1]},
            });
        } else if (rest[0] == "between") {
            const std::string &a = rest[1];
            const std::string &b = rest[3];
            // 2*name == a + b => 2*name - a - b == 0
            li.add_location(a);
            li.add_location(b);
            instructions.push_back({
                .lhs = {{2, name}, {-1, a}, {-1, b}},
                .rhs = {0, 0},
            });
        } else {
            assert(false);
        }
    }
    // convert the instructions to a linear system
    li.lhs = std::make_unique<aoc::ds::Grid<int>>(
        /*width=*/li.loc_cols.size() * 2,
        /*height=*/instructions.size() * 2);
    li.rhs = std::vector<int>(li.lhs->height);
    for (int row = 0; row < li.lhs->height; row += 2) {
        const auto &instr = instructions[row / 2];
        for (const auto &[coeff, name] : instr.lhs) {
            const auto &col = li.get_location(name);
            li.lhs->at(col.x, row + 0) = coeff;
            li.lhs->at(col.y, row + 1) = coeff;
        }
        li.rhs[row + 0] = instr.rhs.x;
        li.rhs[row + 1] = instr.rhs.y;
    }
    return li;
}

void LocationInstructions::solve_system() {
    auto rp = aoc::math::gauss_jordan_fraction_free(*lhs, rhs);
    assert(rp);
    rp->reorder(*lhs);
    rp->reorder(rhs);
}

Pos LocationInstructions::get_position(const std::string &key) const {
    const auto &cols = loc_cols.at(key);
    if constexpr (aoc::DEBUG) {
        std::cerr << "columns of " << key << ": " << cols << "\n";
    }
    // find the rows with 1s in the specified columns
    std::array<size_t, 2> col_arr = {cols.x, cols.y};
    std::array<int, 2> pos_arr;
    for (size_t i = 0; i < 2; ++i) {
        int col = col_arr[i];
        int row;
        for (row = 0; row < lhs->height; ++row) {
            if (lhs->at(col, row) == 1) {
                break;
            }
        }
        assert(row < lhs->height);

        // check that (col, row) is the only non-zero entry in the row
        for (int c = 0; c < lhs->width; ++c) {
            if (c == col)
                continue;
            assert(lhs->at(c, row) == 0);
        }

        pos_arr[i] = rhs[row];
    }
    return {pos_arr[0], pos_arr[1]};
}

} // namespace aoc::day07

#endif /* end of include guard: DAY07_HPP_7VQTRHVE */
