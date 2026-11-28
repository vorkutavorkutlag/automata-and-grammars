#pragma once

#include <constants.hpp>
#include <initializer_list>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <vector>

namespace aag {

/*
    Class implementing Context Free & Regular Grammars.
    Epsilon (empty string) is replaced by a period sentinel: .

    Symbols are strings, separated by a whitespace.
    Example of a rule:

    S -> a B a
*/
class Grammar {
private:
  SymbolSet NonTerminals;                                    // N
  SymbolSet Terminals;                                       // alphabet (Sigma)
  std::map<Symbol, std::vector<Production>> ProductionRules; // P
  Symbol StartingSymbol;                                     // S

  /*
    We only support grammars where LHS is a single symbol, and RHS exists (could
    be epsilon). So, all grammars we will have will be AT LEAST context free.
    Only thing left to check is whether they are regular.
  */

  bool isRegular{true};

  bool isLegalProductionRule(const auto &LHS, const auto &RHS) const;
  // bool isContextFreeRule(const auto &LHS, const auto &RHS) const;
  bool hasStartSymbonOnRHS(const auto &RHS) const;
  bool isRegularRule(const auto &LHS, const auto &RHS, bool S_on_LHS) const;

  static Production split_symbols(std::string_view sv);

public:
  Grammar(const std::initializer_list<Symbol> &N,
          const std::initializer_list<Symbol> &T,
          std::map<Symbol, std::vector<Production>> &&P, const Symbol &S);

  bool isRegularGrammar() const;

  static std::optional<std::map<Symbol, std::vector<Production>>>
  CreateProductionRules(std::span<const std::string_view> input);

  static void DebugRules(
      const std::map<aag::Symbol, std::vector<aag::Production>> &prod_rules);
};
} // namespace aag