/******************************************************************************
 * File:        day06.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-06
 *****************************************************************************/

#ifndef DAY06_HPP_5MH4WOH6
#define DAY06_HPP_5MH4WOH6

#include "ds/grid.hpp"    // for Grid
#include "gauss_elim.hpp" // for gauss_jordan_floating_point
#include "lib.hpp"        // for read_csv, expect_input, Pos
#include "unit_test/pretty_print.hpp"
#include <array>         // for array
#include <cmath>         // for sqrt, round
#include <iostream>      // for istream
#include <optional>      // for optional
#include <set>           // for set
#include <string>        // for string, getline
#include <unordered_map> // for unordered_map
#include <vector>        // for vector

namespace aoc::day06 {

using Key = int;

struct LightInfo {
    std::set<Key> neighbors{};
    std::optional<Pos> position{};
};

struct LightGraph {
    static LightGraph read(std::istream &is);
    Key find_center() const;
    Key find_corner() const;
    void assign_positions(const std::array<Key, 3> &keys,
                          const std::array<Pos, 3> &positions);

    const LightInfo &get_light(Key k) const { return lights.at(k); }

  private:
    std::unordered_map<Key, LightInfo> lights{};
    int side_length{};

    void add_edge(Key a, Key b) {
        lights[a].neighbors.insert(b);
        lights[b].neighbors.insert(a);
    }
};

LightGraph LightGraph::read(std::istream &is) {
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
    graph.side_length = std::round(std::sqrt(graph.lights.size()));
    return graph;
}

Key LightGraph::find_corner() const {
    for (const auto &[node, info] : lights) {
        if (info.neighbors.size() == 2) {
            return node;
        }
    }
    assert(false);
    return -1;
}

Key LightGraph::find_center() const {
    // 1. start from a corner (only has 2 adjacent lights)
    // 2. find the two adjacent lights that haven't been visited
    // 3. find the light that is adjacent to both of those from the previous
    //    step and hasn't been visited yet
    // 4. repeat steps 2-3 `side_length / 2` times

    // walk along the diagonal
    Key diagonal = find_corner();
    std::vector<Key> prev_neighbors{}, neighbors{};
    for (int i = 0; i < side_length / 2; ++i) {
        if constexpr (aoc::DEBUG)
            std::cerr << "visiting " << diagonal << ":";
        neighbors.clear();
        // find the two lights adjacent to the diagonal that we didn't just
        // visit
        std::ranges::set_difference(lights.at(diagonal).neighbors,
                                    prev_neighbors,
                                    std::back_inserter(neighbors));
        if constexpr (aoc::DEBUG)
            std::cerr << " neighbors: " << pretty_print::repr(neighbors);
        assert(neighbors.size() == 2);

        // find the lights that are adjacent to both neighbors (on the diagonal)
        std::vector<Key> tmp;
        std::ranges::set_intersection(lights.at(neighbors[0]).neighbors,
                                      lights.at(neighbors[1]).neighbors,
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

/**
 * A mathematical vector of numbers. Supports standard arithmetic operations.
 */
template <typename T>
    requires std::is_arithmetic_v<T>
struct ArithVector {
    using value_type = T;
    using size_type = size_t;

    using container_type = std::conditional_t<std::same_as<value_type, bool>,
                                              std::basic_string<value_type>,
                                              std::vector<value_type>>;

    using reference = typename container_type::reference;
    using const_reference = typename container_type::const_reference;

    using iterator = typename container_type::iterator;
    using const_iterator = typename container_type::const_iterator;

  protected:
    container_type m_data;

    void check_size(const ArithVector &other) const {
        if (size() != other.size()) {
            throw std::invalid_argument("ArithVector sizes must match");
        }
    }

  public:
    // construct with the same value everywhere
    constexpr explicit ArithVector(size_type size,
                                   const value_type &value = value_type())
        : m_data(size, value) {}

    // construct from a range
    template <util::concepts::any_convertible_range<value_type> R>
    constexpr explicit ArithVector(R &&range)
        : m_data(std::begin(range), std::end(range)) {}

    constexpr ArithVector(const ArithVector &other) = default;
    constexpr ArithVector(ArithVector &&other) noexcept = default;

    constexpr ArithVector &operator=(const ArithVector &other) = default;
    constexpr ArithVector &operator=(ArithVector &&other) noexcept = default;

    constexpr size_type size() const { return m_data.size(); }

    constexpr iterator begin() noexcept { return m_data.begin(); }
    constexpr const_iterator begin() const noexcept { return m_data.begin(); }
    constexpr const_iterator cbegin() const noexcept { return m_data.cbegin(); }

    constexpr iterator end() noexcept { return m_data.end(); }
    constexpr const_iterator end() const noexcept { return m_data.end(); }
    constexpr const_iterator cend() const noexcept { return m_data.cend(); }

    constexpr reference at(size_type index) { return m_data.at(index); }
    constexpr const_reference at(size_type index) const {
        return m_data.at(index);
    }
    constexpr reference operator[](size_type index) { return m_data[index]; }
    constexpr const_reference operator[](size_type index) const {
        return m_data[index];
    }

    // arithmetic operations needed by gauss_jordan_floating_point
    constexpr ArithVector &operator-=(const ArithVector &other) {
        check_size(other);
        for (size_type i = 0; i < size(); ++i) {
            m_data[i] -= other[i];
        }
        return *this;
    }
    constexpr ArithVector &operator*=(value_type other) {
        for (size_type i = 0; i < size(); ++i) {
            m_data[i] *= other;
        }
        return *this;
    }
    constexpr ArithVector &operator/=(value_type other) {
        for (size_type i = 0; i < size(); ++i) {
            m_data[i] /= other;
        }
        return *this;
    }

    template <class U>
    friend std::ostream &print_repr(std::ostream &os, const ArithVector<U> &vec,
                                    const pretty_print::repr_state state);
};
template <typename T>
constexpr ArithVector<T> operator*(T a, ArithVector<T> b) {
    b *= a;
    return b;
}

template <class T>
std::ostream &print_repr(std::ostream &os, const ArithVector<T> &vec,
                         const pretty_print::repr_state state) {
    os << "[";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        if (it != vec.begin()) {
            os << ", ";
        }
        os << pretty_print::repr(*it, state);
    }
    os << "]";
    return os;
}

} // namespace aoc::day06

template <class T>
struct pretty_print::has_custom_print_repr<aoc::day06::ArithVector<T>>
    : pretty_print::has_any_print_repr<T> {};

namespace aoc::day06 {

void LightGraph::assign_positions(const std::array<Key, 3> &keys,
                                  const std::array<Pos, 3> &positions) {
    aoc::ds::Grid<Key> grid(side_length, side_length, -1);
    {
        // walk along an edge and assign placeholder coordinates
        Pos pos{0, 0};
        Key corner = find_corner();
        lights.at(corner).position = pos;
        grid[pos] = corner;
        ++pos.x;
        // pick the direction arbitrarily (this will be resolved with an affine
        // transformation to the expected coordinates after assigning all
        // positions)
        Key curr = *lights.at(corner).neighbors.begin();
        while (true) {
            auto &info = lights.at(curr);
            // assign the next position
            info.position = pos;
            grid[pos] = curr;
            ++pos.x;

            // stop when we reach the next corner
            if (info.neighbors.size() == 2)
                break;

            // find the adjacent unvisited node with < 4 neighbors
            auto it = std::ranges::find_if(info.neighbors, [this](Key k) {
                const auto &info = lights.at(k);
                return !info.position.has_value() && info.neighbors.size() < 4;
            });
            assert(it != info.neighbors.end());
            curr = *it;
        }
    }

    // walk along the edge we just assigned, and find the single unvisited
    // adjacent node
    for (int y = 1; y < grid.height; ++y) {
        for (int x = 0; x < grid.width; ++x) {
            Key above = grid.at(x, y - 1);
            Key curr = *std::ranges::find_if(
                lights.at(above).neighbors,
                [this](Key k) { return !lights.at(k).position.has_value(); });
            Pos pos(x, y);
            lights.at(curr).position = pos;
            grid[pos] = curr;
        }
    }

    // solve for the affine transformation between the placeholder frame and
    // the actual coordinates:
    //
    // T * A = B -> T = B * inv(A)
    //
    //           [ x1  x2  x3 ]      [ x1' x2' x3' ]
    // where A = [ y1  y2  y3 ], B = [ y1' y2' y3' ]
    //           [  1   1   1 ]      [  1   1   1  ]
    aoc::ds::Grid<double> A(3, 3), B(3, 3);
    for (int i = 0; i < 3; ++i) {
        const auto &info = lights.at(keys[i]);
        A.at(i, 0) = info.position->x;
        A.at(i, 1) = info.position->y;
        A.at(i, 2) = 1.0f;

        B.at(i, 0) = positions[i].x;
        B.at(i, 1) = positions[i].y;
        B.at(i, 2) = 1.0f;
    }
    if constexpr (aoc::DEBUG) {
        std::cerr << "A:\n" << pretty_print::repr(A) << "\n";
        std::cerr << "B:\n" << pretty_print::repr(B) << "\n";
    }

    // calculate the inverse of A, by doing Gauss-Jordan elimination on the
    // augmented matrix [A | I] to get [I | Ainv]
    std::vector<ArithVector<double>> Ainv(3, ArithVector(3, 0.0));
    for (size_t i = 0; i < Ainv.size(); ++i) {
        Ainv[i][i] = 1.0;
    }
    aoc::math::gauss_jordan_floating_point(A, Ainv);

    if constexpr (aoc::DEBUG) {
        std::cerr << "Ainv:\n" << pretty_print::repr(Ainv) << "\n";
    }

    // multiply the matrices B and Ainv to get T
    aoc::ds::Grid<int> T(3, 3);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double sum = 0.0;
            for (int k = 0; k < 3; ++k) {
                sum += B.at(k, i) * Ainv[k][j];
            }
            int rsum = std::round(sum);
            // we should only get integer values out
            assert(std::abs(sum - rsum) < 1e-8);
            T.at(j, i) = rsum;
        }
    }
    if constexpr (aoc::DEBUG) {
        std::cerr << "T:\n" << pretty_print::repr(T) << "\n";
    }
    if constexpr (!aoc::FAST) {
        // check that the determinant of the 2x2 rotation/flip matrix is +/-1
        // (it doesn't do any scaling)
        double det = T.at(0, 0) * T.at(1, 1) - T.at(1, 0) * T.at(0, 1);
        assert(std::abs(det) == 1);
    }

    // transform all the positions
    for (auto &[_, info] : lights) {
        Pos pos = *info.position;
        info.position =
            Pos(pos.x * T.at(0, 0) + pos.y * T.at(1, 0) + T.at(2, 0),
                pos.x * T.at(0, 1) + pos.y * T.at(1, 1) + T.at(2, 1));
    }
}

} // namespace aoc::day06

#endif /* end of include guard: DAY06_HPP_5MH4WOH6 */
