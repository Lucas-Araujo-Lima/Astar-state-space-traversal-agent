#ifndef __PROBLEM1__
#define __PROBLEM1__

#include "state.h"

class Problem1Action : public Action {
  public:
  char piece;
  int origin_row;
  int origin_column;
  int dest_row;
  int dest_column;

  std::string to_string();

  Problem1Action(char piece_, int origin_row_, int origin_column_,
                 int dest_row_, int dest_column_)
               : piece(piece_), origin_row(origin_row_),
               origin_column(origin_column_), dest_row(dest_row_),
               dest_column(dest_column_), Action(1) {}

  ~Problem1Action() = default;
};

class Problem1State : public State {
  public:
  char board[3][6];

  bool equals(const State* other) const override;
  std::size_t hash() const override;

  // clones the state
  Problem1State(Problem1State* other);
  // creates a starting state
  Problem1State();

  ~Problem1State() = default;
};

std::vector<Action*> p1_get_available_actions(State* s);
State* p1_transition(State* s, Action* a);
bool p1_objective_test(State* s);
int p1_heuristic_evaluation(State* s);

#endif
