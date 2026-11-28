#include <algorithm>
#include <constants.hpp>
#include <finite_automata.hpp>
#include <print>
#include <ranges>
#include <span>

namespace aag {

/* ++++++++++++    DETERMINISTIC      ++++++++++++ */

/* ============ PRIVATE IMPLEMENTATION ============ */

bool DeterministicFiniteAutomaton::isLegalTransition(
    const std::pair<State, Symbol> &configuration,
    const State &next_state) const {
  if (!States.contains(next_state))
    return false;

  if (!States.contains(configuration.first))
    return false;

  if (!Alphabet.contains(configuration.second))
    return false;

  if (configuration.first == dead_sink_state && next_state != dead_sink_state)
    return false;

  return true;
}

/* ============ PUBLIC IMPLEMENTATION ============ */

DeterministicFiniteAutomaton::DeterministicFiniteAutomaton(
    std::span<const State> Q, std::span<const Symbol> S,
    std::map<std::pair<State, Symbol>, State> &&D, const State &q_0,
    std::span<const State> F)
    : States(Q | std::ranges::to<StateSet>()),
      Alphabet(S | std::ranges::to<SymbolSet>()),
      FinalStates(F | std::ranges::to<StateSet>()), InitialState(q_0),
      Transitions(std::move(D)) {

  if (States.empty())
    throw std::logic_error("States must be non-empty.");

  if (Alphabet.empty())
    throw std::logic_error("Alphabet must be non-empty.");

  if (!States.contains(InitialState))
    throw std::logic_error("Illegal initial state.");

  if (Alphabet.contains(epsilon))
    throw std::logic_error("Use of reserved epsilon symbol is illegal.");

  if (!std::includes(States.begin(), States.end(), FinalStates.begin(),
                     FinalStates.end()))
    throw std::logic_error("Final states must be a subset of all states");

  for (const auto &[k, v] : Transitions) {
    if (!isLegalTransition(k, v))
      throw std::logic_error("Illegal transition/mapping.");
  }
}

std::map<std::pair<State, Symbol>, State>
DeterministicFiniteAutomaton::CreateTransitions(
    const std::initializer_list<Transition> &input) {
  return {input.begin(), input.end()};
}

void DeterministicFiniteAutomaton::makeComplete() {
  States.insert(State(dead_sink_state));

  for (const auto &st : States) {
    for (const auto &smb : Alphabet) {

      const std::pair<State, Symbol> configuration{st, smb};
      if (Transitions.contains(configuration))
        continue;

      Transitions[configuration] = dead_sink_state;
    }
  }
}

void DeterministicFiniteAutomaton::DebugTransitions() const {
  for (const auto &[configuration, next] : Transitions) {
    std::println("( {} , {} ) -> {}", configuration.first, configuration.second,
                 next);
  }
}

} // namespace aag