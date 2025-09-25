#include "problem1.h"
#include "agent.h"
#include <iostream>

void print_board(const Problem1State& s) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 6; ++j) {
            std::cout << s.board[i][j];
        }
        std::cout << "\n";
    }
}


int main() {
  auto start = Problem1State();
  print_board(start);

  auto agent = AStarAgent(
    &start,
    p1_get_available_actions,
    p1_transition,
    p1_objective_test,
    p1_heuristic_evaluation
  );

  auto result = (Problem1State*) agent.solve();
  std::cout << result->g << std::endl;
  std::cout << agent.expanded_nodes << std::endl;
  print_board(*result);
}
