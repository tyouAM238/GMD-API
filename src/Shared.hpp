#pragma once

#include <string>
#include <type_traits>
#include <fmt/format.h>

bool handlePlistDataForParsing(std::string& str);

// Turns the error of a Geode Result into a string. Geode 5 used plain strings,
// Geode 6 has its own error types for files, zips and JSON.
template <class E>
std::string gmdErrorToString(E const& e) {
    if constexpr (std::is_convertible_v<E const&, std::string>) {
        return std::string(e);
    }
    else if constexpr (requires { e.message(); }) {
        return std::string(e.message());
    }
    else if constexpr (requires { e.what(); }) {
        return std::string(e.what());
    }
    else if constexpr (fmt::is_formattable<E>::value) {
        return fmt::format("{}", e);
    }
    else {
        return "unknown error";
    }
}
