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

  // auto transitions = aag::DeterministicFiniteAutomaton::CreateTransitions(
  //     {{{"q_0", "1"}, "q_1"}, {{"q_1", "0"}, "q_0"}});

  // aag::DeterministicFiniteAutomaton M(
  //     std::array{"q_0"s, "q_1"s}, std::array{"0"s, "1"s},
  //     std::move(transitions), "q_0", std::array{"q_0"s, "q_1"s});

  // std::println("BEFORE COMPLETION");
  // M.DebugTransitions();
  // M.makeComplete();

  // std::println("AFTER COMPLETION");
  // M.DebugTransitions();

  auto transitions = aag::NonDeterministicFiniteAutomaton::CreateTransitions({
      {{"q_0", "1"}, {"q_1"}},
      {{"q_0", "."}, {"q_1"}},
      {{"q_1", "0"}, {"q_0", "q_3"}},
      {{"q_2", "1"}, {"q_0"}},
      {{"q_3", "1"}, {"q_3"}},
      {{"q_3", "0"}, {"q_3"}},
  });

  aag::NonDeterministicFiniteAutomaton M(
      std::array{"q_0"s, "q_1"s, "q_2"s, "q_3"s}, std::array{"0"s, "1"s},
      std::move(transitions), std::array{"q_0"s}, std::array{"q_1"s});

  std::println("BEFORE REMOVING UNREACHABLE");
  M.DebugTransitions();
  M.RemoveUnreachable();

  std::println("AFTER REMOVING UNREACHABLE");
  M.DebugTransitions();

  M.RemoveDead();
  std::println("AFTER REMOVING DEAD");

  M.DebugTransitions();

  M.RemoveEpsilonTransitions();
  std::println("AFTER REMOVING EPSILON TRANSITIONS");

  M.DebugTransitions();

  std::println("FINAL STATES:");
  M.DebugFinalStates();

  return 0;
}