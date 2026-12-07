/******************************************************************************
 * File:        day07.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-07
 *****************************************************************************/

#ifndef DAY07_HPP_7VQTRHVE
#define DAY07_HPP_7VQTRHVE

#include "lib.hpp"    // for Pos, Delta, expect_input, read_vector, read_csv
#include <functional> // for function
#include <iostream>   // for istream
#include <memory>     // for unique_ptr, make_unique
#include <sstream>    // for istringstream
#include <string>     // for string, getline
#include <utility>    // for move, pair

namespace aoc::day07 {

using LookupFunc = std::function<Pos(const std::string &key)>;

struct Instruction {
    virtual ~Instruction() = default;
    virtual Pos get_pos(const LookupFunc &lookup) = 0;
};

struct AtInstruction : public Instruction {
    Pos pos;

    explicit AtInstruction(Pos &&pos_) : pos(std::move(pos_)) {}

    Pos get_pos(const LookupFunc & /*lookup*/) override { return pos; }
};

struct FromInstruction : public Instruction {
    Delta shift;
    std::string start_name;

    FromInstruction(Delta &&shift_, std::string &&start_name_)
        : shift(std::move(shift_)), start_name(std::move(start_name_)) {}

    Pos get_pos(const LookupFunc &lookup) override {
        if (!cached_pos) {
            cached_pos = lookup(start_name) + shift;
        }
        return *cached_pos;
    }

  private:
    std::optional<Pos> cached_pos{};
};

struct BetweenInstruction : public Instruction {
    std::string a_name;
    std::string b_name;

    BetweenInstruction(std::string &&a_name_, std::string &&b_name_)
        : a_name(std::move(a_name_)), b_name(std::move(b_name_)) {}

    Pos get_pos(const LookupFunc &lookup) override {
        if (!cached_pos) {
            Pos a = lookup(a_name);
            Pos b = lookup(b_name);
            cached_pos = Pos((a.x + b.x) / 2, (a.y + b.y) / 2);
        }
        return *cached_pos;
    }

  private:
    std::optional<Pos> cached_pos{};
};

std::pair<std::string, std::unique_ptr<Instruction>>
parse_instruction(const std::string &line) {
    std::string name;
    std::vector<std::string> rest;
    {
        std::istringstream iss(line);
        iss >> name >> aoc::expect_input("is");
        rest = aoc::read_vector<std::string>(iss);
    }
    if (rest[0] == "at") {
        std::istringstream iss(rest[1]);
        auto pos = aoc::read_csv<int>(iss);
        return {name, std::make_unique<AtInstruction>(Pos(pos[0], pos[1]))};
    } else if (rest[1] == "from") {
        std::istringstream iss(rest[0]);
        auto shift = aoc::read_csv<int>(iss);
        return {name, std::make_unique<FromInstruction>(
                          Delta(shift[0], shift[1]), std::move(rest[2]))};
    } else if (rest[0] == "between") {
        return {name, std::make_unique<BetweenInstruction>(std::move(rest[1]),
                                                           std::move(rest[3]))};
    }
    assert(false);
    return {"", nullptr};
}

class InstructionFollower {
    std::unordered_map<std::string, std::unique_ptr<Instruction>> instructions;
    LookupFunc lookup =
        std::bind_front(&InstructionFollower::find_position, this);

  public:
    static InstructionFollower read(std::istream &is);
    Pos find_position(const std::string &key);
};

InstructionFollower InstructionFollower::read(std::istream &is) {
    // read file line-by-line
    InstructionFollower follower;
    std::string line;
    while (std::getline(is, line)) {
        follower.instructions.insert(parse_instruction(line));
    }
    return follower;
}

Pos InstructionFollower::find_position(const std::string &key) {
    return instructions.at(key)->get_pos(lookup);
}

} // namespace aoc::day07

#endif /* end of include guard: DAY07_HPP_7VQTRHVE */
