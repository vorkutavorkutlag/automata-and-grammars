#include <constants.hpp>
#include <map>
#include <set>

namespace aag {
using State = Symbol;

class DeterministicFiniteAutomata {
private:
  std::set<State> States;
  std::set<Symbol> Alphabet;
  std::map<std::pair<State, Symbol>, State> Transitions;
  State InitialState;
  std::set<State> FinalStates;

public:
};

class NonDeterministicFiniteAutomata {};

} // namespace aag