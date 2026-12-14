/******************************************************************************
 * File:        day11.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-13
 *****************************************************************************/

#ifndef DAY11_HPP_T6QYQXSD
#define DAY11_HPP_T6QYQXSD

#include "lib.hpp"       // for read_vector
#include "util/util.hpp" // for from_chars_sv_throwing
#include <cassert>       // for assert
#include <iostream>      // for istream
#include <sstream>       // for istringstream
#include <string>        // for string, getline
#include <vector>        // for vector

namespace aoc::day11 {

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
            util::from_chars_sv_throwing(words[4], i.arg);
        } else if (words[3] == "-") {
            assert(words[4] == "acc");
            i.type = Type::SUB;
            util::from_chars_sv_throwing(words[2], i.arg);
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
            util::from_chars_sv_throwing(words[8], i.cond_val);
        }

        return i;
    }

    long evaluate(long acc) const {
        bool run = true;
        switch (cond) {
        case Condition::NONE:
            break;
        case Condition::LESS:
            run = acc < cond_val;
            break;
        case Condition::GREATER:
            run = acc > cond_val;
            break;
        }
        if (!run) {
            return acc;
        }
        switch (type) {
        case Type::ADD:
            return acc + arg;
        case Type::SUB:
            return arg - acc;
        }
        assert(false);
        return 0;
    }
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
