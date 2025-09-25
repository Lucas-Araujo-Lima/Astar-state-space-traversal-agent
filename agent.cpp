#include "agent.h"
#include "queue.h"

Agent::~Agent() = default;

State* AStarAgent::solve() {
  if (!start) return nullptr;

  start->g = 0;
  start->h = heuristic_evaluation_ptr(start);
  frontier.push(start);

  while (!frontier.empty()) {
    const State* current = frontier.pop();

    if (objective_test_ptr((State*) current)) {
      return (State*) current;
    }

    visited_set.insert((State*) current);
    expanded_nodes++;

    auto actions = get_available_actions_ptr((State*) current);
    for (Action* a : actions) {
      State* succesor = transition_ptr((State*) current, a);

      // check if succesor was already seen
      if (visited_set.find(succesor) != visited_set.end()) {
        delete succesor;
        continue;
      }

      succesor->g = current->g + a->cost;
      succesor->h = heuristic_evaluation_ptr(succesor);
      succesor->parent = (State*) current;
      succesor->action = a;

      frontier.push(succesor);
    }
  }

  // not found
  return nullptr;
}
