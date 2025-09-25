#ifndef __AGENT__
#define __AGENT__

#include <vector>
#include <unordered_set>
#include "state.h"
#include "queue.h"

class Agent {
  protected:
  // these must be given by the user
  State* start;
  std::function<std::vector<Action*>(State* s)> get_available_actions_ptr;
  std::function<State*(State* s, Action* a)> transition_ptr;
  std::function<bool(State* s)> objective_test_ptr;
  std::function<int(State* s)> heuristic_evaluation_ptr;

  public:
  Agent(State* start,
    std::function<std::vector<Action*>(State*)> get_available_actions,
    std::function<State*(State*, Action*)> transition,
    std::function<bool(State*)> objective_test,
    std::function<int(State*)> heuristic_evaluation)
    : start(start),
    get_available_actions_ptr(get_available_actions),
    transition_ptr(transition),
    objective_test_ptr(objective_test),
    heuristic_evaluation_ptr(heuristic_evaluation) {}

  int expanded_nodes = 0;

  virtual ~Agent();
};


// solves the problem using the A* algorithm
class AStarAgent : public Agent {
  public:
  // returns final, objective, state, that may be used to find the path
  // of states and actions that led to it
  State* solve();
  AStarAgent(State* start,
    std::function<std::vector<Action*>(State*)> get_available_actions,
    std::function<State*(State*, Action*)> transition,
    std::function<bool(State*)> objective_test,
    std::function<int(State*)> heuristic_evaluation)
    : Agent(start, get_available_actions, transition, objective_test, heuristic_evaluation) {}

  ~AStarAgent() { for (State* s : owned_states) delete s; }

  // internal structures
  private:
  Queue frontier;
  std::vector<State*> owned_states;

  struct PtrHash { std::size_t operator()(const State* s) const noexcept { return s->hash(); } };
  struct PtrEq { bool operator()(const State* a, const State* b) const noexcept { return a->equals(b); } };
  std::unordered_set<State*, PtrHash, PtrEq> visited_set;

  State* own(State* s) { owned_states.push_back(s); return s; }
};

#endif
