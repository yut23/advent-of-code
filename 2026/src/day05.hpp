/******************************************************************************
 * File:        day05.hpp
 *
 * Author:      Eric T. Johnson (yut23)
 * Created:     2026-12-05
 *****************************************************************************/

#ifndef DAY05_HPP_JM8CGCLF
#define DAY05_HPP_JM8CGCLF

#include "graph_traversal.hpp"
#include "util/util.hpp"
#include <algorithm>   // for ranges::reverse
#include <functional>  // for function
#include <iostream>    // for istream
#include <map>         // for map
#include <string>      // for string
#include <string_view> // for string_view
#include <vector>      // for vector

namespace aoc::day05 {

using ButtonFunc = std::function<int(int)>;

int append_button(int arg, int value) { return value * 10 + arg; }
int multiply_button(int arg, int value) { return value * arg; }
int divide_button(int arg, int value) { return value / arg; }

int replace_button(char a, char b, int value) {
    constexpr size_t buf_size = 8;
    char buf[buf_size]{};
    auto end = util::to_chars_throwing(buf, buf + buf_size, value, 10);
    for (char *it = buf; it < end; ++it) {
        if (*it == a) {
            *it = b;
        }
    }
    util::from_chars_throwing(buf, buf + buf_size, value, 10);
    return value;
}

int oct_button(int value) {
    int octal = 0;
    int place_factor = 1;
    while (value > 0) {
        octal += (value % 8) * place_factor;
        place_factor *= 10;
        value /= 8;
    }
    return octal;
}

int bksp_button(int value) { return value / 10; }

struct Button {
    std::string desc;
    std::function<int(int)> apply;
};

Button parse_button(const std::string &desc) {
    if (desc.starts_with('[') && desc.ends_with(']')) {
        std::string_view cmd{desc.begin() + 1, desc.end() - 1};
        if (cmd.size() == 1) {
            int arg = cmd[0] - '0';
            if (arg >= 0 && arg <= 9) {
                return {desc, std::bind_front(append_button, arg)};
            }
        } else if (cmd.front() == '*' && cmd.size() == 2) {
            int arg = cmd[1] - '0';
            if (arg >= 0 && arg <= 9) {
                return {desc, std::bind_front(multiply_button, arg)};
            }
        } else if (cmd.front() == '/' && cmd.size() == 2) {
            int arg = cmd[1] - '0';
            if (arg >= 0 && arg <= 9) {
                return {desc, std::bind_front(divide_button, arg)};
            }
        } else if (cmd.substr(1, 2) == "->" && cmd.size() == 4) {
            return {desc, std::bind_front(replace_button, cmd[0], cmd[3])};
        } else if (cmd == "oct") {
            return {desc, oct_button};
        } else if (cmd == "bksp") {
            return {desc, bksp_button};
        }
    }
    std::cerr << "unhandled button: " << desc << "\n";
    throw std::invalid_argument("unhandled button");
}

auto read_input(std::istream &is) {
    std::vector<Button> buttons;
    std::string desc;
    while (is >> desc) {
        buttons.push_back(parse_button(desc));
    }
    return buttons;
}

using Key = int;
struct ParentInfo {
    size_t button_idx;
    Key parent;
};

constexpr Key ROOT = 0;
template <aoc::Part PART>
std::map<Key, ParentInfo> run_bfs(const std::vector<Button> &buttons) {
    std::map<Key, ParentInfo> parents{{ROOT, {static_cast<size_t>(-1), ROOT}}};
    const auto process_neighbors = [&buttons, &parents](Key value,
                                                        const auto &process) {
        for (size_t i = 0; i < buttons.size(); ++i) {
            int new_value = buttons[i].apply(value);
            if constexpr (PART == aoc::PART_2) {
                if (new_value > 9999) {
                    continue;
                }
            }
            if (parents.try_emplace(new_value, ParentInfo{i, value}).second) {
                process(new_value);
            }
        }
    };
    const auto visit = [](Key /*value*/, int distance) {
        if constexpr (PART == aoc::PART_2) {
            return true;
        }
        return distance < 3;
    };
    graph::bfs_manual_dedupe(/*source=*/ROOT, process_neighbors,
                             /*is_target=*/{}, visit);
    return parents;
}

std::vector<size_t> construct_path(Key node,
                                   const std::map<Key, ParentInfo> &parents) {
    std::vector<size_t> path{};
    while (node != ROOT) {
        const auto &info = parents.at(node);
        path.push_back(info.button_idx);
        node = info.parent;
    }
    std::ranges::reverse(path);
    return path;
}

template <aoc::Part PART>
int solve(const std::vector<Button> &buttons) {
    int total = 0;
    auto parents = run_bfs<PART>(buttons);
    for (const auto &[value, _] : parents) {
        total += value;
        if constexpr (aoc::DEBUG) {
            auto path = construct_path(value, parents);
            std::cerr << value << ": ";
            if (path.empty()) {
                std::cerr << "(no buttons pushed)";
            } else {
                for (const auto idx : path) {
                    std::cerr << buttons[idx].desc;
                }
            }
            std::cerr << "\n";
        }
    }
    return total;
}

} // namespace aoc::day05

#endif /* end of include guard: DAY05_HPP_JM8CGCLF */
