/******************************************************************************
 * File:        day11.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-13
 *****************************************************************************/

#ifndef DAY11_HPP_T6QYQXSD
#define DAY11_HPP_T6QYQXSD

#include "lib.hpp" // for read_vector, DEBUG
#include "unit_test/pretty_print.hpp"
#include "util/util.hpp" // for from_chars_throwing
#include <cassert>       // for assert
#include <cstddef>       // for size_t
#include <iostream>      // for istream, ostream, cerr
#include <iterator>      // for prev
#include <optional>      // for optional, nullopt
#include <set>           // for set
#include <sstream>       // for istringstream
#include <string>        // for string, getline
#include <utility>       // for pair, swap
#include <vector>        // for vector

namespace aoc::day11 {

using ValueRange = std::pair<long, long>;

class RangeSet {
    using container_type = std::set<ValueRange>;

  public:
    using const_iterator = typename container_type::const_iterator;

    void insert(long val) { emplace(val, val); }
    void insert(const ValueRange &rng) { emplace(rng.first, rng.second); }
    void emplace(long lo, long hi);

    void clear() { m_data.clear(); }
    void swap(RangeSet &other) { m_data.swap(other.m_data); }

    const_iterator begin() const { return m_data.cbegin(); }
    const_iterator end() const { return m_data.cend(); }

    size_t size() const { return m_data.size(); }
    size_t total_size() const;

    friend std::ostream &operator<<(std::ostream &os, const RangeSet &rs);

  private:
    container_type m_data{};
};

void RangeSet::emplace(long lo, long hi) {
    assert(lo <= hi);
    auto it = m_data.lower_bound({lo, hi});
    // check for an adjacent range before
    if (it != m_data.begin()) {
        auto prev_it = std::prev(it);
        assert(prev_it->second < lo);
        if (prev_it->second == lo - 1) {
            // update lo and erase the previous range
            lo = prev_it->first;
            m_data.erase(prev_it);
        }
    }
    // check for an adjacent range after
    if (it != m_data.end()) {
        assert(it->first > hi);
        if (it->first == hi + 1) {
            // update hi and erase the next range
            hi = it->second;
            m_data.erase(it);
        }
    }
    assert(lo <= hi);
    bool inserted = m_data.emplace(lo, hi).second;
    assert(inserted);
}

size_t RangeSet::total_size() const {
    size_t total = 0;
    for (auto &[lo, hi] : m_data) {
        total += hi - lo + 1;
    }
    return total;
}

std::ostream &operator<<(std::ostream &os, const RangeSet &rs) {
    return os << pretty_print::repr(rs.m_data);
}

struct Instruction {
    enum class Type { ADD, SUB };
    enum class Condition { NONE, LESS, GREATER };

    Type type;
    long arg;
    Condition cond{Condition::NONE};
    long cond_val{0};

    static Instruction parse(const std::string &s) {
        auto words = aoc::read_vector<std::string>(std::istringstream{s});
        assert(words[0] == "acc" && words[1] == "=");

        Instruction i;
        if (words[3] == "+") {
            assert(words[2] == "acc");
            i.type = Type::ADD;
            util::from_chars_throwing(words[4], i.arg);
        } else if (words[3] == "-") {
            assert(words[4] == "acc");
            i.type = Type::SUB;
            util::from_chars_throwing(words[2], i.arg);
        } else {
            assert(false);
        }

        if (words.size() == 9) {
            assert(words[5] == "if" && words[6] == "acc");
            if (words[7] == "<") {
                i.cond = Condition::LESS;
            } else if (words[7] == ">") {
                i.cond = Condition::GREATER;
            } else {
                assert(false);
            }
            util::from_chars_throwing(words[8], i.cond_val);
        }

        return i;
    }

    bool check_cond(long acc) const {
        switch (cond) {
        case Condition::NONE:
            return true;
        case Condition::LESS:
            return acc < cond_val;
        case Condition::GREATER:
            return acc > cond_val;
        }
        assert(false);
        __builtin_unreachable();
    }

    long evaluate(long acc) const {
        if (!check_cond(acc)) {
            return acc;
        }
        switch (type) {
        case Type::ADD:
            return acc + arg;
        case Type::SUB:
            return arg - acc;
        }
        assert(false);
        __builtin_unreachable();
    }

    std::pair<std::optional<long>, std::optional<long>>
    invert(long result) const {
        std::optional<long> passthru{};
        if (!check_cond(result)) {
            // result doesn't satisfy the condition, so it could have been
            // passed through
            passthru = result;
        }
        std::optional<long> input{};
        switch (type) {
        case Type::ADD:
            input = result - arg;
            break;
        case Type::SUB:
            input = arg - result;
            break;
        }
        if (!check_cond(*input)) {
            // discard this input if it doesn't satisfy the condition
            input = std::nullopt;
        }
        return {input, passthru};
    }

    void invert(const ValueRange &result_range, RangeSet &rs) const {
        auto &[lo, hi] = result_range;
        auto [lo_applied, lo_passthru] = invert(lo);
        auto [hi_applied, hi_passthru] = invert(hi);

        if (lo_passthru || hi_passthru) {
            if (lo_passthru && hi_passthru) {
                // both ends are valid
                assert(*lo_passthru == lo);
                assert(*hi_passthru == hi);
                rs.insert(result_range);
            } else if (lo_passthru) {
                assert(*lo_passthru == lo);
                // low end could have been passed through (doesn't satisfy
                // cond), but high end couldn't (does satisfy cond)
                assert(cond == Condition::GREATER);
                assert(hi > cond_val);
                assert(lo <= cond_val);
                if constexpr (aoc::DEBUG)
                    std::cerr << "lo_passthru only: [" << lo << ", " << cond_val
                              << "]\n";
                // add [lo, cond_val]
                rs.emplace(lo, cond_val);
            } else if (hi_passthru) {
                assert(*hi_passthru == hi);
                if constexpr (aoc::DEBUG)
                    std::cerr << "hi_passthru only: [" << cond_val << ", " << hi
                              << "]\n";
                // high end could have been passed through (doesn't satisfy
                // cond), but low end couldn't (does satisfy cond)
                assert(cond == Condition::LESS);
                assert(lo < cond_val);
                assert(hi >= cond_val);
                // add [cond_val, hi]
                rs.emplace(cond_val, hi);
            }
        }
        if (lo_applied || hi_applied) {
            if (lo_applied && hi_applied) {
                // both ends of the input range are valid
                if (type == Type::SUB) {
                    // swap lo and hi
                    std::swap(lo_applied, hi_applied);
                }
                rs.emplace(*lo_applied, *hi_applied);
            } else if (lo_applied) {
                // only the low end of the input range is valid
                // add [lo, cond_val]
                if constexpr (aoc::DEBUG)
                    std::cerr << "lo_applied only: [" << *lo_applied << ", "
                              << cond_val - 1 << "]\n";
                assert(cond == Condition::LESS);
                rs.emplace(*lo_applied, cond_val - 1);
            } else if (hi_applied) {
                // only the high end of the input range is valid
                // add [cond_val, hi]
                if constexpr (aoc::DEBUG)
                    std::cerr << "hi_applied only: [" << cond_val + 1 << ", "
                              << *hi_applied << "]\n";
                assert(cond == Condition::GREATER);
                rs.emplace(cond_val + 1, *hi_applied);
            }
        }
    }

    // qalculate-ish inversion code:
    // "values" = [...];
    // "op" = x + 48;
    // "cond" = (x < 460);
    // "eqn" = (n == "op" && "cond");
    // "valid" = select("values", !representsNumber("eqn"), n);
    // "xform" = process(solve("eqn", x), n, "valid");
    // "passthru" = select("values", !"cond", x);
    // "new_values" = unique(mergevectors("xformed", "passthru"));
};

auto read_input(std::istream &is) {
    // read file line-by-line
    std::vector<Instruction> instrs;
    std::string line;
    while (std::getline(is, line)) {
        instrs.push_back(Instruction::parse(line));
    }
    return instrs;
}

} // namespace aoc::day11

#endif /* end of include guard: DAY11_HPP_T6QYQXSD */
