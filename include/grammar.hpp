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
  std::set<Symbol> NonTerminals;
  std::set<Symbol> Terminals; // alphabet (Sigma)
  std::map<Symbol, std::vector<Production>> ProductionRules;
  Symbol StartingSymbol;

  /*
    Since a grammar could be several types at once, we will encode it with bits.
    It is always unrestricted.
    Some are context-sensitive, but we do not cover those.

    We just need to distinguish between regular, context-free, neither.
    Since regular implies context free, life is slightly easier.

    no bits set <=> neither
    1st bit set <=> Free
    2nd bit set <=> Regular
  */
  unsigned short type_code{std::numeric_limits<unsigned short>::max()};

  bool isLegalProductionRule(const auto &LHS, const auto &RHS) const;
  bool isContextFreeRule(const auto &LHS, const auto &RHS) const;
  bool isRegularRule(const auto &LHS, const auto &RHS, bool &S_on_LHS) const;

  static Production split_symbols(std::string_view sv);

public:
  Grammar(const std::initializer_list<Symbol> &N,
          const std::initializer_list<Symbol> &T,
          const std::map<Symbol, std::vector<Production>> &P, const Symbol &S);

  unsigned short GetType() const;

  void DisplayType() const;

  static std::optional<std::map<Symbol, std::vector<Production>>>
  CreateProduction(std::span<const std::string_view> input);

  static void DebugRules(
      const std::map<aag::Symbol, std::vector<aag::Production>> &prod_rules);
};
} // namespace aag