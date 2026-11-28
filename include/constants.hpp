#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace aag {
constexpr std::string_view epsilon{"."};
constexpr std::string_view arrow = " -> ";

using Symbol = std::string;
using Production = std::vector<Symbol>;
} // namespace aag