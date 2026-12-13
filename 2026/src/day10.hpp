/******************************************************************************
 * File:        day10.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-12
 *****************************************************************************/

#ifndef DAY10_HPP_LDW3NDRL
#define DAY10_HPP_LDW3NDRL

#include "ds/grid.hpp"
#include "graph_traversal.hpp"
#include "lib.hpp"
#include <iostream> // for istream
#include <string>   // for string, getline
#include <vector>   // for vector

namespace aoc::day10 {

struct CrystalRegion {
    aoc::ds::Grid<char> grid;
    std::vector<Pos> robots;

    explicit CrystalRegion(aoc::ds::Grid<char> &&grid_)
        : grid(std::move(grid_)) {
        grid.for_each([this](char c, const Pos &pos) {
            if (c == '@') {
                robots.push_back(pos);
            }
        });
    }

    int shortest_path_length() const {
        const auto process_neighbors = [this](const Pos &pos, auto &&process) {
            grid.manhattan_kernel(pos, [&process](char c, const Pos &p) {
                if (c != '#') {
                    process(p);
                }
            });
        };
        const auto is_target = [this](const Pos &pos) {
            return grid[pos] == 'S';
        };
        int total = 0;
        for (const Pos &start : robots) {
            total += aoc::graph::bfs(start, process_neighbors, is_target,
                                     /*visit=*/{});
        }
        return total;
    }
};
std::ostream &operator<<(std::ostream &os, const CrystalRegion &region) {
    return region.grid.custom_print(os, [&os](char c) { os << c; });
}

auto read_input(std::istream &is) {
    std::vector<CrystalRegion> regions;
    // read file line-by-line
    std::string line;
    std::vector<std::string> lines;
    while (true) {
        std::getline(is, line);
        if (line.empty() || !is) {
            regions.emplace_back(aoc::ds::Grid<char>(lines));
            lines.clear();
            if (!is) {
                break;
            }
            continue;
        }
        lines.push_back(line);
    }
    return regions;
}

} // namespace aoc::day10

#endif /* end of include guard: DAY10_HPP_LDW3NDRL */
