#include <finite_automata.hpp>
#include <ranges>
#include <span>

namespace aag {

/* ++++++++++++    DETERMINISTIC      ++++++++++++ */

/* ============ PUBLIC IMPLEMENTATION ============ */

DeterministicFiniteAutomaton::DeterministicFiniteAutomaton(
    std::span<const State> Q, std::span<const Symbol> S,
    std::map<std::pair<State, Symbol>, State> &&D, const State &q_0,
    std::span<const Symbol> F)
    : States(Q | std::ranges::to<std::set>()),
      Alphabet(S | std::ranges::to<std::set>()),
      FinalStates(F | std::ranges::to<std::set>()), InitialState(q_0),
      Transitions(D) {

  if (States.empty())
    throw std::logic_error("States must be non-empty.");

  if (Alphabet.empty())
    throw std::logic_error("Alphabet must be non-empty.");

  if (!States.contains(InitialState))
    throw std::logic_error("Illegal initial state.");

  if (Alphabet.contains(epsilon))
    throw std::logic_error("Use of reserved epsilon symbol is illegal.");
}

} // namespace aag