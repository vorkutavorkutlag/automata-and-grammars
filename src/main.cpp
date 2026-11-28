#include <array>
#include <constants.hpp>
#include <grammar.hpp>
#include <optional>
#include <print>

using namespace std::string_view_literals;

int main(void) {
  auto prod = aag::Grammar::CreateProduction(
      std::array{"S -> 0 A | 0"sv, "A -> 1 B | 1"sv, "B -> 0 A | 0"sv});
  aag::Grammar G({"S", "A", "B"}, {"0", "1"}, *prod, "S");

  if (G.isRegularGrammar()) {
    std::println("G is regular");
  }

  return 0;
}