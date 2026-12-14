/******************************************************************************
 * File:        day10.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-12
 *****************************************************************************/

#ifndef DAY10_HPP_LDW3NDRL
#define DAY10_HPP_LDW3NDRL

#include "ds/grid.hpp"         // for Grid
#include "graph_traversal.hpp" // for dfs_rec, a_star
#include "lib.hpp"             // for GenericPos, Pos, DIRECTIONS, GenericDelta
#include "util/hash.hpp"       // for murmurhash2_combine, murmurhash2_finalize
#include "util/util.hpp"       // for constexpr_for
#include <algorithm>           // for ranges::all_of, ranges::max
#include <array>               // for array, operator==
#include <bit>                 // for bit_cast
#include <cassert>             // for assert
#include <compare>             // for operator==, strong_ordering
#include <cstddef>             // for size_t
#include <cstdint>             // for int8_t, uint8_t, uint16_t
#include <functional>          // for hash
#include <iostream>            // for istream, ostream, cerr
#include <iterator>            // for begin, end
#include <limits>              // for numeric_limits
#include <numeric>             // for accumulate
#include <ranges>              // for input_range
#include <string>              // for string, getline
#include <utility>             // for move
#include <vector>              // for vector
// IWYU pragma: no_include <initializer_list>  // for DIRECTIONS

namespace aoc::day10 {

template <size_t N>
struct BroadcastKey {
    std::array<GenericPos<int8_t>, N> robots;

    explicit BroadcastKey(const std::vector<Pos> &robots_) {
        assert(robots_.size() == N);
        for (size_t i = 0; i < N; ++i) {
            robots[i].x = robots_[i].x;
            robots[i].y = robots_[i].y;
        }
    }

    constexpr std::strong_ordering
    operator<=>(const BroadcastKey &) const = default;
};

} // namespace aoc::day10

template <size_t N>
struct std::hash<aoc::day10::BroadcastKey<N>> {
    std::size_t
    operator()(const aoc::day10::BroadcastKey<N> &key) const noexcept {
        // random number (hexdump -n8 -e '"0x" 8/1 "%02x" "ull\n"'</dev/urandom)
        std::size_t seed = 0x38af41587c394157ull;
        for (const auto &pos : key.robots) {
            util::hash::murmurhash2_combine(
                seed, static_cast<uint16_t>(std::bit_cast<uint8_t>(pos.x))
                              << 8 |
                          std::bit_cast<uint8_t>(pos.y));
        }
        util::hash::murmurhash2_finalize(seed);
        return seed;
    }
};

namespace aoc::day10 {

struct CrystalRegion {
    aoc::ds::Grid<char> grid;
    aoc::ds::Grid<int> distances;
    std::vector<Pos> robots;

    explicit CrystalRegion(aoc::ds::Grid<char> &&grid_)
        : grid(std::move(grid_)),
          distances(grid, std::numeric_limits<int>::max()) {
        // fill out distances from shelters
        const auto process_neighbors = [this](const Pos &pos, auto &&process) {
            grid.manhattan_kernel(pos, [this, &process](char c, const Pos &p) {
                if (c != '#' &&
                    distances[p] == std::numeric_limits<int>::max()) {
                    process(p);
                }
            });
        };
        const auto visit_with_parent =
            [this](const Pos &pos, const Pos & /*parent*/, int depth) {
                distances[pos] = depth;
            };

        grid.for_each([this, &process_neighbors,
                       &visit_with_parent](char c, const Pos &pos) {
            if (c == '@') {
                robots.push_back(pos);
            }
            if (c == 'S') {
                aoc::graph::dfs_rec(pos, process_neighbors, {},
                                    visit_with_parent);
            }
        });
    }

    int shortest_path_length() const { return total_distance(robots); }

    template <size_t N>
    BroadcastKey<N> broadcast_move(BroadcastKey<N> key,
                                   AbsDirection dir) const {
        GenericDelta<int8_t> shift(dir, true);
        for (auto &pos : key.robots) {
            if (grid[pos + shift] != '#') {
                // cppcheck-suppress useStlAlgorithm // not applicable
                pos += shift;
            }
        }
        return key;
    }

    template <std::ranges::input_range R>
    int total_distance(R &&r) const {
        return std::accumulate(
            std::begin(r), std::end(r), 0,
            [this](int acc, const auto &pos) { return acc + distances[pos]; });
    }

    template <size_t N>
    int shortest_instrs_broadcast_impl() const {
        using Key = BroadcastKey<N>;
        Key start(robots);
        const auto process_neighbors = [this](const Key &key, auto &&process) {
            for (AbsDirection dir : DIRECTIONS) {
                process(this->broadcast_move(key, dir));
            }
        };
        const auto is_target = [this](const Key &key) {
            return std::ranges::all_of(key.robots, [this](const auto &pos) {
                return grid[pos] == 'S';
            });
        };
        int visits = 0;
        const auto visit = [&visits](const Key & /*key*/, int /*dist*/) {
            ++visits;
        };
        int dist =
            aoc::graph::a_star(
                start, process_neighbors,
                /*get_distance=*/[](const Key &, const Key &) { return 1; },
                is_target,
                /*heuristic=*/
                [this](const Key &key) {
                    return distances[std::ranges::max(
                        key.robots, {},
                        [this](const auto &pos) { return distances[pos]; })];
                },
                visit)
                .first;
        if constexpr (!aoc::FAST)
            std::cerr << "  visits: " << visits << "\n";
        return dist;
    }

    int shortest_instrs_broadcast() const {
        int result = 0;
        assert(grid.height <= 127 && grid.width <= 127);
        assert(robots.size() >= 2 && robots.size() <= 12);
        util::constexpr_for<2, 12 + 1>([this, &result](auto N) {
            size_t n = N;
            if (robots.size() == n) {
                result = shortest_instrs_broadcast_impl<N>();
            }
        });
        assert(result != 0);
        return result;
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
