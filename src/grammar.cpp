#include <algorithm>
#include <array>
#include <constants.hpp>
#include <grammars.hpp>
#include <limits>
#include <map>
#include <optional>
#include <print>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aag {

/* ============ PRIVATE IMPLEMENTATION ============ */

bool Grammar::isLegalProductionRule(const auto &LHS, const auto &RHS) const {
  if (!NonTerminals.contains(LHS))
    return false;
  for (const auto &smb : RHS) {
    if (!(NonTerminals.contains(smb) || Terminals.contains(smb) ||
          smb == epsilon))
      return false;
  }

  return !RHS.empty();
}

// /*
//   A -> a where A is non-terminal, and a is in (N union T)*
// */
// bool Grammar::isContextFreeRule(const auto &LHS, const auto &RHS) const {
//   return NonTerminals.contains(LHS) && !RHS.empty();
//   // we don't check for the second condition, because that the previous
//   // legality check already guarantees that all symbols are in (N union T)*
// }

/* EVERY GRAMMAR WE ARE SUPPORTING IS GOING TO BE CONTEXT FREE! */

/*
  A -> aB|a where A,B are non-terminal, and a is terminal
  S -> . in the case that S is not on the RHS of any rule.

  This complicates output. We should reprimend the second case.
 */
bool Grammar::isRegularRule(const auto &LHS, const auto &RHS,
                            bool S_on_RHS) const {

  // LHS in non-terminals handled by legality check

  switch (RHS.size()) {
  case 1:
    if (LHS == StartingSymbol && RHS[0] == epsilon)
      return !S_on_RHS;
    if (Terminals.contains(RHS[0]))
      return true;
    break;

  case 2:
    if (Terminals.contains(RHS[0]) && NonTerminals.contains(RHS[1]))
      return true;
    break;

  default:
    return false;
  }

  return false;
}

bool Grammar::hasStartSymbonOnRHS(const auto &RHS) const {
  for (const auto &smb : RHS)
    if (smb == StartingSymbol)
      return true;
  return false;
}

Production Grammar::split_symbols(std::string_view sv) {
  Production prod;
  std::size_t pos = 0;

  while (pos < sv.size()) {
    const std::size_t start = sv.find_first_not_of(' ', pos);
    if (start == std::string_view::npos) {
      break;
    }

    const std::size_t end = sv.find(' ', start);
    if (end == std::string_view::npos) {
      prod.emplace_back(sv.substr(start));
      break;
    }

    prod.emplace_back(sv.substr(start, end - start));
    pos = end + 1;
  }
  return prod;
}

/* ============ PUBLIC IMPLEMENTATION ============ */

Grammar::Grammar(const std::initializer_list<Symbol> &N,
                 const std::initializer_list<Symbol> &T,
                 std::map<Symbol, std::vector<Production>> &&P, const Symbol &S)
    : NonTerminals(N), Terminals(T), ProductionRules(P), StartingSymbol(S) {
  if (NonTerminals.empty())
    throw std::logic_error("Non-Terminal set must be non-empty");

  if (Terminals.empty())
    throw std::logic_error("Terminal set must be non-empty");

  if (!NonTerminals.contains(S))
    throw std::logic_error("Starting symbol must be a non-terminal symbol.");

  if (NonTerminals.contains(epsilon) || Terminals.contains(epsilon))
    throw std::logic_error("Use of reserved epsilon symbol is illegal.");

  {
    std::set<Symbol> intersect;
    std::set_intersection(NonTerminals.begin(), NonTerminals.end(),
                          Terminals.begin(), Terminals.end(),
                          std::inserter(intersect, intersect.begin()));

    if (!intersect.empty())
      throw std::logic_error(
          "Terminal, Non-Terminal intersection must be empty.");
  }

  bool S_on_RHS{false};
  for (const auto &[LHS, PROD] : ProductionRules) {
    for (const auto &RHS : PROD) {
      if (!isLegalProductionRule(LHS, RHS))
        throw std::logic_error("Illegal production rule (unknown symbol).");
      S_on_RHS = S_on_RHS || hasStartSymbonOnRHS(RHS);
    }
  }

  for (const auto &[LHS, PROD] : ProductionRules) {
    for (const auto &RHS : PROD) {
      if (!isRegularRule(LHS, RHS, S_on_RHS) && isRegular)
        isRegular = false;
    }
  }
}

std::optional<std::map<Symbol, std::vector<Production>>>
Grammar::CreateProductionRules(std::span<const std::string_view> input) {

  std::map<Symbol, std::vector<Production>> prod_rules{};

  for (const auto &line : input) {

    const std::size_t arrow_pos = line.find(arrow);
    if (arrow_pos == std::string_view::npos) {
      return std::nullopt;
    }

    std::string LHS(line.substr(0, arrow_pos));
    std::string_view RHS = line.substr(arrow_pos + arrow.size());

    if (LHS.empty() || RHS.empty()) {
      return std::nullopt;
    }

    std::size_t start = 0;
    for (;;) {

      const std::size_t pipe_pos = RHS.find('|', start);
      if (pipe_pos == std::string_view::npos) {
        prod_rules[LHS].push_back(split_symbols(RHS.substr(start)));
        break;
      }
      prod_rules[LHS].push_back(
          split_symbols(RHS.substr(start, pipe_pos - start)));
      start = pipe_pos + 1;
    }
  }

  return prod_rules;
}

void Grammar::DebugRules(
    const std::map<aag::Symbol, std::vector<aag::Production>> &prod_rules) {
  for (const auto &[LHS, prod] : prod_rules) {
    std::print("{} -> ", LHS);
    for (auto RHS = prod.begin(); RHS != prod.end(); ++RHS) {

      for (auto smb = RHS->begin(); smb != RHS->end(); ++smb) {
        std::print("{}", *smb);

        if (std::next(smb) != RHS->end())
          std::print(" ");
      }

      if (std::next(RHS) != prod.end())
        std::print("|");
    }
    std::println();
  }
}

bool Grammar::isRegularGrammar() const { return isRegular; }

} // namespace aag