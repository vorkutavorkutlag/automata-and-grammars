#include <constants.hpp>
#include <map>
#include <set>
#include <span>

namespace aag {
using State = Symbol;

class DeterministicFiniteAutomaton {
private:
  std::set<State, std::less<>> States;                   // Q
  std::set<Symbol, std::less<>> Alphabet;                // Sigma
  std::map<std::pair<State, Symbol>, State> Transitions; // delta
  State InitialState;                                    // q_0
  std::set<State, std::less<>> FinalStates;              // F

public:
  DeterministicFiniteAutomaton(std::span<const State> Q,
                               std::span<const Symbol> S,
                               std::map<std::pair<State, Symbol>, State> &&D,
                               const State &q_0, std::span<const State> F);

  void makeComplete();
};

class NonDeterministicFiniteAutomaton {
private:
  std::set<State> States;                                          // Q
  std::set<Symbol> Alphabet;                                       // Sigma
  std::map<std::pair<State, Symbol>, std::set<State>> Transitions; // delta
  State InitialState;                                              // q_0
  std::set<State> FinalStates;                                     // F

public:
};

} // namespace aag