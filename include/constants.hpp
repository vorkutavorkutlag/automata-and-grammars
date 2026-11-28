#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aag {
constexpr std::string_view epsilon{"."};
constexpr std::string_view arrow{" -> "};

constexpr std::string_view dead_sink_state{"q_null"};

using Symbol = std::string;
using Production = std::vector<Symbol>;

using State = Symbol;
using Transition = std::pair<std::pair<State, Symbol>, State>;
using SymbolSet = std::set<Symbol, std::less<>>;
using StateSet = std::set<State, std::less<>>;

} // namespace aag