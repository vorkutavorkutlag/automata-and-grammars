#include <array>
#include <constants.hpp>
#include <finite_automata.hpp>
#include <grammars.hpp>
#include <optional>
#include <print>

using namespace std::string_view_literals;
using namespace std::literals;

int main(void) {
  // auto prod = aag::Grammar::CreateProductionRules(
  //     std::array{"S -> 0 A | 0"sv, "A -> 1 B | 1"sv, "B -> 0 A | 0"sv});
  // aag::Grammar G({"S", "A", "B"}, {"0", "1"}, std::move(*prod), "S");

  // if (G.isRegularGrammar()) {
  //   std::println("G is regular");
  // }

  auto transitions = aag::DeterministicFiniteAutomaton::CreateTransitions(
      {{{"q_0", "1"}, "q_1"}, {{"q_1", "0"}, "q_0"}});

  aag::DeterministicFiniteAutomaton M(
      std::array{"q_0"s, "q_1"s}, std::array{"0"s, "1"s},
      std::move(transitions), "q_0", std::array{"q_0"s, "q_1"s});

  M.DebugTransitions();

  return 0;
}