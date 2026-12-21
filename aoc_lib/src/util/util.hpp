#ifndef UTIL_HPP
#define UTIL_HPP

#include <charconv>     // for from_chars, to_chars
#include <concepts>     // for floating_point, integral
#include <iostream>     // for ostream, cout, streambuf
#include <sstream>      // for ostringstream
#include <stdexcept>    // for invalid_argument
#include <string>       // for string
#include <string_view>  // for string_view
#include <system_error> // for make_error_code, system_error
#include <type_traits>  // for integral_constant
#include <typeinfo>     // for type_info
#include <utility>      // for forward

template <typename... T>
struct Debug; // IWYU pragma: keep
#define reveal_type(x)                                                         \
    Debug<decltype(x)> {}

namespace util {
// demangle() adapted from https://stackoverflow.com/a/4541470

std::string demangle(const char *name);

std::string demangle(const std::string &name) { return demangle(name.c_str()); }
std::string demangle(const std::type_info &ti) { return demangle(ti.name()); }

template <class T>
std::string type(const T &t) {
    return demangle(typeid(t).name());
}

/**
 * Guard class that redirects an ostream to an arbitary streambuf, and restores
 * it when destroyed.
 *
 * From https://stackoverflow.com/a/5419388
 */
struct StreamRedirector {
    explicit StreamRedirector(std::streambuf *buf,
                              std::ostream &stream = std::cout)
        : captured(stream), old(captured.rdbuf(buf)) {}
    ~StreamRedirector() { captured.rdbuf(old); }

  private:
    std::ostream &captured;
    std::streambuf *old;
};

struct CaptureStream {
    explicit CaptureStream(std::ostream &stream = std::cout)
        : ss(), redir(ss.rdbuf(), stream) {}
    ~CaptureStream() {}
    std::string str() const { return ss.str(); }

  private:
    std::ostringstream ss;
    StreamRedirector redir;
};

// to be used in static_assert inside constexpr if
template <typename...>
inline constexpr bool always_false = false;

template <auto Start, auto End, auto Inc = static_cast<decltype(Start)>(1),
          class F>
constexpr void constexpr_for(F const &f) {
    static_assert(Inc > 0);
    if constexpr (Start < End) {
        f(std::integral_constant<decltype(Start), Start>());
        constexpr_for<Start + Inc, End, Inc>(f);
    }
}

namespace detail {
template <class Fmt>
concept Formatter = requires(Fmt fmt, std::ostream &os) {
                        { fmt(os) };
                    };
}

/**
 * Helper class for cleaner UX around custom printing/formatting.
 */
template <detail::Formatter Fmt>
struct StreamInsertionHelper {
    Fmt fmt;
    explicit StreamInsertionHelper(Fmt &&fmt) : fmt(std::forward<Fmt>(fmt)) {}

    friend std::ostream &operator<<(std::ostream &os,
                                    const StreamInsertionHelper &helper) {
        helper.fmt(os);
        return os;
    }
};

/**
 * Throwing wrapper for std::to_chars.
 */
template <typename... Args>
char *to_chars_throwing(char *first, char *last, Args &&...args) {
    auto [ptr, ec] = std::to_chars(first, last, std::forward<Args>(args)...);
    if (ec != std::errc()) {
        throw std::system_error(std::make_error_code(ec), "to_chars failed");
    }
    if (ptr == first) {
        throw std::invalid_argument("to_chars didn't store any value");
    }
    return ptr;
}

/**
 * Throwing wrapper for std::from_chars.
 */
template <typename T, typename... Args>
    requires(sizeof...(Args) <= 1 &&
             (std::integral<T> || std::floating_point<T>))
const char *from_chars_throwing(const char *first, const char *last, T &value,
                                Args &&...args) {
    auto [ptr, ec] =
        std::from_chars(first, last, value, std::forward<Args>(args)...);
    if (ec != std::errc()) {
        throw std::system_error(std::make_error_code(ec), "from_chars failed");
    }
    if (ptr == first) {
        throw std::invalid_argument("from_chars didn't parse any value");
    }
    return ptr;
}

/**
 * Throwing wrapper for std::from_chars, operating on a std::string_view.
 */
template <typename T, typename... Args>
    requires(sizeof...(Args) <= 1 &&
             (std::integral<T> || std::floating_point<T>))
const char *from_chars_throwing(const std::string_view sv, T &value,
                                Args &&...args) {
    return from_chars_throwing(sv.data(), sv.data() + sv.size(), value,
                               std::forward<Args>(args)...);
}

} // namespace util

#ifdef __GNUG__
#include <cstdlib>  // for free
#include <cxxabi.h> // for __cxa_demangle
#include <memory>   // for unique_ptr

std::string util::demangle(const char *name) {
    int status = -4; // some arbitrary value to eliminate the compiler warning

    // enable c++11 by passing the flag -std=c++11 to g++
    std::unique_ptr<char, void (*)(void *)> res{
        abi::__cxa_demangle(name, nullptr, nullptr, &status), std::free};

    return (status == 0) ? res.get() : name;
}

#else

// does nothing if not g++
std::string util::demangle(const char *name) { return name; }

#endif

#endif /* end of include guard: UTIL_HPP */
