/******************************************************************************
 * File:        day06.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-06
 *****************************************************************************/

#ifndef DAY06_HPP_5MH4WOH6
#define DAY06_HPP_5MH4WOH6

#include "lib.hpp" // for read_csv
#include "unit_test/pretty_print.hpp"
#include <cmath>         // for sqrt, round
#include <iostream>      // for istream
#include <set>           // for set
#include <string>        // for string, getline
#include <unordered_map> // for unordered_map
#include <vector>        // for vector

namespace aoc::day06 {

using Key = int;
struct LightGraph {
    void add_edge(Key a, Key b) {
        neighbors[a].insert(b);
        neighbors[b].insert(a);
    }

    std::unordered_map<Key, std::set<Key>> neighbors{};
};

auto read_input(std::istream &is) {
    LightGraph graph;
    std::string line;
    while (std::getline(is, line)) {
        std::istringstream iss{line};
        Key key;
        iss >> key >> aoc::expect_input('-');
        for (auto neigh : aoc::read_csv<Key>(iss)) {
            graph.add_edge(key, neigh);
        }
    }
    return graph;
}

int find_center(const LightGraph &graph) {
    // 1. start from a corner (only has 2 adjacent lights)
    // 2. find the two adjacent lights that haven't been visited
    // 3. find the light that is adjacent to both of those from the previous
    //    step and hasn't been visited yet
    // 4. repeat steps 2-3 `side_length / 2` times

    // find a corner
    Key corner = -1;
    for (const auto &[node, neighbors] : graph.neighbors) {
        if (neighbors.size() == 2) {
            corner = node;
            break;
        }
    }
    assert(corner != -1);

    // calculate the size of the square
    int side_length = std::round(std::sqrt(graph.neighbors.size()));

    // walk along the diagonal
    Key diagonal = corner;
    std::vector<Key> prev_neighbors{}, neighbors{};
    for (int i = 0; i < side_length / 2; ++i) {
        if constexpr (aoc::DEBUG)
            std::cerr << "visiting " << diagonal << ":";
        neighbors.clear();
        // find the two lights adjacent to the diagonal that we didn't just
        // visit
        std::ranges::set_difference(graph.neighbors.at(diagonal),
                                    prev_neighbors,
                                    std::back_inserter(neighbors));
        if constexpr (aoc::DEBUG)
            std::cerr << " neighbors: " << pretty_print::repr(neighbors);
        assert(neighbors.size() == 2);

        // find the lights that are adjacent to both neighbors (on the diagonal)
        std::vector<Key> tmp;
        std::ranges::set_intersection(graph.neighbors.at(neighbors[0]),
                                      graph.neighbors.at(neighbors[1]),
                                      std::back_inserter(tmp));
        if constexpr (aoc::DEBUG)
            std::cerr << " tmp: " << pretty_print::repr(tmp);
        assert(tmp.size() == 2);
        // find the light on the diagonal that we didn't just visit
        auto it = std::ranges::find_if(
            tmp, [diagonal](Key k) { return k != diagonal; });
        assert(it != tmp.end());
        diagonal = *it;
        std::swap(neighbors, prev_neighbors);
        if constexpr (aoc::DEBUG)
            std::cerr << "\n";
    }

    return diagonal;
}

} // namespace aoc::day06

#endif /* end of include guard: DAY06_HPP_5MH4WOH6 */
