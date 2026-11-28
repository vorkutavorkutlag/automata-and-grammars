#include <algorithm>
#include <constants.hpp>
#include <finite_automata.hpp>
#include <print>
#include <queue>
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

DeterministicFiniteAutomaton::DeterministicFiniteAutomaton(
    StateSet &&Q, SymbolSet &&S, std::map<std::pair<State, Symbol>, State> &&D,
    const State &q_0, StateSet &&F)
    : States(std::move(Q)), Alphabet(std::move(S)), Transitions(std::move(D)),
      InitialState(q_0), FinalStates(std::move(F)) {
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

/* ++++++++++++    NON-DETERMINISTIC      ++++++++++++ */

/* ============ PRIVATE IMPLEMENTATION ============ */

bool NonDeterministicFiniteAutomaton::isLegalTransition(
    const std::pair<State, Symbol> &configuration,
    const StateSet &next_states) const {
  if (!Alphabet.contains(configuration.second) &&
      configuration.second != epsilon)
    return false;
  if (!States.contains(configuration.first))
    return false;

  for (const auto st : next_states) {
    if (!States.contains(st))
      return false;
  }

  return true;
}

StateSet
NonDeterministicFiniteAutomaton::EpsilonClosure(const State &st) const {
  // BFS
  StateSet seen{st};
  std::queue<State> squeue;
  squeue.push(st);

  while (!squeue.empty()) {
    const State current_state = squeue.front();
    squeue.pop();

    // trashy string construction
    const auto it = Transitions.find({current_state, Symbol(epsilon)});
    if (it == Transitions.end())
      continue;

    for (const State &next : it->second) {
      if (seen.insert(next).second)
        squeue.push(next);
    }
  }

  return seen;
}
/* ============ PUBLIC IMPLEMENTATION ============ */

NonDeterministicFiniteAutomaton::NonDeterministicFiniteAutomaton(
    std::span<const State> Q, std::span<const Symbol> S,
    std::map<std::pair<State, Symbol>, StateSet> &&D, std::span<const State> I,
    std::span<const State> F)
    : States(Q | std::ranges::to<StateSet>()),
      Alphabet(S | std::ranges::to<SymbolSet>()),
      FinalStates(F | std::ranges::to<StateSet>()),
      InitialStates(I | std::ranges::to<StateSet>()),
      Transitions(std::move(D)) {
  if (States.empty())
    throw std::logic_error("States must be non-empty.");

  if (Alphabet.empty())
    throw std::logic_error("Alphabet must be non-empty.");

  if (InitialStates.empty() ||
      !std::includes(States.begin(), States.end(), InitialStates.begin(),
                     InitialStates.end()))
    throw std::logic_error("Illegal initial states.");

  if (Alphabet.contains(epsilon))
    throw std::logic_error("Use of reserved epsilon symbol is illegal.");

  if (States.contains(dead_sink_state) || States.contains(initial_savior))
    throw std::logic_error("Use of reserved q_null and q_initial is illegal.");

  if (FinalStates.empty() ||
      !std::includes(States.begin(), States.end(), FinalStates.begin(),
                     FinalStates.end()))
    throw std::logic_error("Final states must be a subset of all states");

  for (const auto &[k, v] : Transitions) {
    if (!isLegalTransition(k, v))
      throw std::logic_error("Illegal transition/mapping.");
  }
}

std::map<std::pair<State, Symbol>, StateSet>
NonDeterministicFiniteAutomaton::CreateTransitions(
    const std::initializer_list<ND_Transition> &input) {
  return {input.begin(), input.end()};
}

void NonDeterministicFiniteAutomaton::DebugTransitions() const {
  for (const auto &[configuration, next_states] : Transitions) {
    for (const auto &next : next_states) {
      std::println("( {} , {} ) -> {}", configuration.first,
                   configuration.second, next);
    }
  }
}

/*
    Let M = (Q, Σ, δ, q0, F ) be a finite automaton. A state q ∈ Q is called
    reachable if there exists a string w ∈ Σ∗ such that there exists a
   sequence of moves that leads from the initial state q0 into the state q:
   (q0, w) ⊢∗ (q, ε).

    A state that is not reachable is called an unreachable state
*/
void NonDeterministicFiniteAutomaton::RemoveUnreachable() {
  StateSet Qn = InitialStates;
  for (;;) {
    StateSet Qm = Qn;
    for (const auto &st : Qn) {
      // BFS on states. add all of this state's neighbors
      for (auto it = Transitions.lower_bound({st, ""});
           it != Transitions.end() && it->first.first == st; ++it) {
        Qm.insert(it->second.begin(), it->second.end());
      }
    }

    if (Qm == Qn)
      break;
    Qn = Qm;
  }

  // Qn now contains all reacheable states
  States = Qn;
  StateSet new_finals{};
  std::set_intersection(FinalStates.begin(), FinalStates.end(), States.begin(),
                        States.end(),
                        std::inserter(new_finals, new_finals.begin()));
  FinalStates = new_finals;

  // cleanse map
  for (auto it = Transitions.begin(); it != Transitions.end();) {
    StateSet filtered;
    std::set_intersection(it->second.begin(), it->second.end(), States.begin(),
                          States.end(),
                          std::inserter(filtered, filtered.begin()));
    it->second = std::move(filtered);

    if (!States.contains(it->first.first) || it->second.empty()) {
      it = Transitions.erase(it);
    } else {
      ++it;
    }
  }
}

/*
    Method must only be called after removing unreacheable states!

    Let M = (Q, Σ, δ, q0, F ) be a finite automaton. State q ∈ Q is called a
    dead state, if not ∃w ∈ Σ∗ such that (q, w) ⊢∗ M (qf , ε), qf ∈ F .
*/
void NonDeterministicFiniteAutomaton::RemoveDead() {
  // we assume the final states we have now are all reacheable.
  StateSet Qn = FinalStates;
  for (;;) {
    StateSet Qm = Qn;
    for (const auto &st : Qn) {
      // BFS from direction of final states to initial state

      for (const auto &[k, v] : Transitions) {
        if (v.contains(st))
          Qm.insert(k.first);
      }
    }

    if (Qm == Qn)
      break;
    Qn = Qm;
  }

  // Qn now contains all alive states
  States = Qn;

  // FinalStates does not change, we are guaranteed to have at least them.

  // cleanse map
  for (auto it = Transitions.begin(); it != Transitions.end();) {
    StateSet filtered;
    std::set_intersection(it->second.begin(), it->second.end(), States.begin(),
                          States.end(),
                          std::inserter(filtered, filtered.begin()));
    it->second = filtered;

    if (!States.contains(it->first.first) || it->second.empty()) {
      it = Transitions.erase(it);
    } else {
      ++it;
    }
  }
}

/*
    Function ε-Closure: Q → 2^Q for a finite automaton M = (Q, Σ, δ, q0, F )
   is defined as follows: ε-Closure(q) = {p : (q, ε) ⊢∗ (p, ε), p ∈ Q}

    So, we populate the transitions along with their epsilon closures.
*/
void NonDeterministicFiniteAutomaton::RemoveEpsilonTransitions() {
  decltype(Transitions) new_transitions;

  for (const State &state : States) {
    for (const State &closure_state : EpsilonClosure(state)) {
      // state is final if it can reach a final state through epsilons
      if (FinalStates.contains(closure_state))
        FinalStates.insert(state);

      // inherit all non-epsilon transitions of closure_state
      for (auto it = Transitions.lower_bound({closure_state, ""});
           it != Transitions.end() && it->first.first == closure_state; ++it) {
        const auto &[state, smb] = it->first;
        if (smb == epsilon)
          continue;

        new_transitions[{state, smb}].insert(it->second.begin(),
                                             it->second.end());
      }
    }
  }

  Transitions = std::move(new_transitions);
}

void NonDeterministicFiniteAutomaton::DebugFinalStates() const {
  std::print("( ");
  for (auto it = FinalStates.begin(); it != FinalStates.end(); ++it) {
    std::print("{}", *it);
    if (std::next(it) != FinalStates.end())
      std::print(" , ");
  }
  std::println(" )");
}

void NonDeterministicFiniteAutomaton::MakeSingleInitial() {
  if (InitialStates.size() == 1)
    return;

  State new_initial{initial_savior};
  States.insert(new_initial);

  for (const auto &initial_state : InitialStates) {
    for (auto it = Transitions.lower_bound({initial_state, ""});
         it != Transitions.end() && it->first.first == initial_state; ++it) {

      const std::pair<State, Symbol> configuration{new_initial,
                                                   it->first.second};

      Transitions[configuration].insert(it->second.begin(), it->second.end());
    }
  }

  StateSet final_initial_intersection{};
  std::set_intersection(FinalStates.begin(), FinalStates.end(),
                        InitialStates.begin(), InitialStates.end(),
                        std::inserter(final_initial_intersection,
                                      final_initial_intersection.begin()));

  if (!final_initial_intersection.empty())
    FinalStates.insert(new_initial);

  InitialStates.clear();
  InitialStates.insert(new_initial);
}

/*
    Theorem
    For every nondeterministic finite automaton M there exists an equivalent
    deterministic finite automaton M
*/
DeterministicFiniteAutomaton
NonDeterministicFiniteAutomaton::Determinize() const {
  auto copy = *this;
  copy.RemoveEpsilonTransitions();
  copy.RemoveUnreachable();
  copy.RemoveDead();

  std::map<StateSet, State> names; // NFA state set -> DFA state
  std::queue<StateSet> squeue;
  StateSet Qn;
  StateSet Fn;
  std::map<std::pair<State, Symbol>, State> DTransitions;

  // returns the name of a set, registering it if it's new
  auto add_state = [&](const StateSet &set) -> State {
    auto [it, inserted] =
        names.try_emplace(set, std::format("q_{}", names.size()));

    if (inserted) {
      Qn.insert(it->second);
      if (std::ranges::any_of(set, [&](const State &q) {
            return copy.FinalStates.contains(q);
          }))
        Fn.insert(it->second);
      squeue.push(set);
    }

    return it->second;
  };

  const State start = add_state(copy.InitialStates);

  while (!squeue.empty()) {
    const StateSet current = squeue.front();
    squeue.pop();
    const State current_name = names.at(current);

    for (const auto &symbol : copy.Alphabet) {
      StateSet next;
      for (const auto &state : current) {
        auto it = copy.Transitions.find({state, symbol});
        if (it != copy.Transitions.end())
          next.insert(it->second.begin(), it->second.end());
      }

      DTransitions[{current_name, symbol}] = add_state(next);
    }
  }

  return DeterministicFiniteAutomaton(std::move(Qn), std::move(copy.Alphabet),
                                      std::move(DTransitions), start,
                                      std::move(Fn));
}

} // namespace aag