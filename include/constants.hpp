#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aag {
constexpr std::string_view epsilon{"."};
constexpr std::string_view arrow{" -> "};

constexpr std::string_view dead_sink_state{"q_null"};
constexpr std::string_view initial_savior{"q_initial"};

using Symbol = std::string;
using Production = std::vector<Symbol>;

using State = Symbol;
using SymbolSet = std::set<Symbol, std::less<>>;
using StateSet = std::set<State, std::less<>>;

using Transition = std::pair<std::pair<State, Symbol>, State>;
using ND_Transition =
    std::pair<std::pair<State, Symbol>, std::initializer_list<State>>;

} // namespace aag