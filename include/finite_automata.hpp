#include <constants.hpp>
#include <map>
#include <set>
#include <span>

/*
    "q_null" is a name reserved for dead sink states.
*/

namespace aag {

class DeterministicFiniteAutomaton {
private:
  StateSet States;                                       // Q
  SymbolSet Alphabet;                                    // Sigma
  std::map<std::pair<State, Symbol>, State> Transitions; // delta
  State InitialState;                                    // q_0
  StateSet FinalStates;                                  // F

  bool isLegalTransition(const std::pair<State, Symbol> &configuration,
                         const State &next) const;

public:
  DeterministicFiniteAutomaton(std::span<const State> Q,
                               std::span<const Symbol> S,
                               std::map<std::pair<State, Symbol>, State> &&D,
                               const State &q_0, std::span<const State> F);

  DeterministicFiniteAutomaton::DeterministicFiniteAutomaton(
      StateSet &&Q, SymbolSet &&S,
      std::map<std::pair<State, Symbol>, State> &&D, const State &q_0,
      StateSet &&F);

  void makeComplete();
  void DebugTransitions() const;

  static std::map<std::pair<State, Symbol>, State>
  CreateTransitions(const std::initializer_list<Transition> &ls);
};

class NonDeterministicFiniteAutomaton {
private:
  StateSet States;                                          // Q
  SymbolSet Alphabet;                                       // Sigma
  std::map<std::pair<State, Symbol>, StateSet> Transitions; // delta
  StateSet InitialStates;                                   // I or q_0
  StateSet FinalStates;                                     // F

  bool isLegalTransition(const std::pair<State, Symbol> &configuration,
                         const StateSet &nexts) const;

  StateSet EpsilonClosure(const State &st) const;

public:
  NonDeterministicFiniteAutomaton(
      std::span<const State> Q, std::span<const Symbol> S,
      std::map<std::pair<State, Symbol>, StateSet> &&D,
      std::span<const State> I, std::span<const State> F);

  static std::map<std::pair<State, Symbol>, StateSet>
  CreateTransitions(const std::initializer_list<ND_Transition> &ls);

  void DebugTransitions() const;
  void DebugFinalStates() const;

  void RemoveUnreachable();
  void RemoveDead();
  void RemoveEpsilonTransitions();
  void MakeSingleInitial();

  DeterministicFiniteAutomaton Determinize() const;
};

} // namespace aag