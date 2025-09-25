#include "problem1.h"
#include "state.h"
#include <functional>
#include <string>

bool in_board(int i, int j) {
  return i >= 0 && i < 3 && j >= 0 && j < 6;
}

std::string Problem1Action::to_string() {
  return piece + std::to_string(origin_row) + std::to_string(origin_column)
         + std::to_string(dest_row) + std::to_string(dest_column);
}

Problem1State::Problem1State(Problem1State* other) {
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 6; ++j)
      board[i][j] = other->board[i][j];
}

Problem1State::Problem1State() {
  board[0][0] = 'k';
  board[0][1] = 'b';
  board[0][2] = 'b';
  board[0][3] = 'b';
  board[0][4] = 'b';
  board[0][5] = 't';
  board[1][0] = 'c';
  board[1][1] = 'c';
  board[1][2] = 'c';
  board[1][3] = 'c';
  board[1][4] = 't';
  board[1][5] = 't';
  board[2][0] = '#';
  board[2][1] = '#';
  board[2][2] = '#';
  board[2][3] = '#';
  board[2][4] = 't';
  board[2][5] = '_';
}


bool Problem1State::equals(const State* other) const {
  auto otherp = (const Problem1State*) other;
  
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 6; ++j)
      if (board[i][j] != otherp->board[i][j])
        return false;

  return true;
}


std::size_t Problem1State::hash() const {
  std::string board_string = std::string();
  board_string.reserve(3*6);
  
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 6; ++j)
      board_string.push_back(board[i][j]);

  return std::hash<std::string>()(board_string);
}


std::vector<Action*> p1_get_available_actions(State* s) {
  auto actions = std::vector<Action*>();
  auto sp = (Problem1State*) s;

  int empty_row, empty_column;
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 6; ++j)
      if (sp->board[i][j] == '_') {
        empty_row = i;
        empty_column = j;
        break;
      }

  // beware many ifs

  // check for rooks that can move to the empty space
  if (in_board(empty_row, empty_column + 1) && sp->board[empty_row][empty_column + 1] == 't') 
    actions.push_back((Action*) new Problem1Action(
                        't',
                        empty_row,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row, empty_column - 1) && sp->board[empty_row][empty_column - 1] == 't') 
    actions.push_back((Action*) new Problem1Action(
                        't',
                        empty_row,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 1, empty_column) && sp->board[empty_row + 1][empty_column] == 't') 
    actions.push_back((Action*) new Problem1Action(
                        't',
                        empty_row + 1,
                        empty_column,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column) && sp->board[empty_row - 1][empty_column] == 't') 
    actions.push_back((Action*) new Problem1Action(
                        't',
                        empty_row - 1,
                        empty_column,
                        empty_row,
                        empty_column
                      ));

  // check for bishops that can move to the empty space
  if (in_board(empty_row + 1, empty_column + 1) && sp->board[empty_row + 1][empty_column + 1] == 'b') 
    actions.push_back((Action*) new Problem1Action(
                        'b',
                        empty_row + 1,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 1, empty_column - 1) && sp->board[empty_row + 1][empty_column - 1] == 'b') 
    actions.push_back((Action*) new Problem1Action(
                        'b',
                        empty_row + 1,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column + 1) && sp->board[empty_row - 1][empty_column + 1] == 'b') 
    actions.push_back((Action*) new Problem1Action(
                        'b',
                        empty_row - 1,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column - 1) && sp->board[empty_row - 1][empty_column - 1] == 'b') 
    actions.push_back((Action*) new Problem1Action(
                        'b',
                        empty_row - 1,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));

  // check for white knights that can move to the empty space
  if (in_board(empty_row + 1, empty_column + 2) && sp->board[empty_row + 1][empty_column + 2] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row + 1,
                        empty_column + 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 1, empty_column - 2) && sp->board[empty_row + 1][empty_column - 2] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row + 1,
                        empty_column - 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column + 2) && sp->board[empty_row - 1][empty_column + 2] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row - 1,
                        empty_column + 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column - 2) && sp->board[empty_row - 1][empty_column - 2] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row - 1,
                        empty_column - 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 2, empty_column + 1) && sp->board[empty_row + 2][empty_column + 1] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row + 2,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 2, empty_column - 1) && sp->board[empty_row + 2][empty_column - 1] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row + 2,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 2, empty_column + 1) && sp->board[empty_row - 2][empty_column + 1] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row - 2,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 2, empty_column - 1) && sp->board[empty_row - 2][empty_column - 1] == 'c') 
    actions.push_back((Action*) new Problem1Action(
                        'c',
                        empty_row - 2,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));

  // finally check if the black knight can move to the empty space
  if (in_board(empty_row + 1, empty_column + 2) && sp->board[empty_row + 1][empty_column + 2] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row + 1,
                        empty_column + 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 1, empty_column - 2) && sp->board[empty_row + 1][empty_column - 2] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row + 1,
                        empty_column - 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column + 2) && sp->board[empty_row - 1][empty_column + 2] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row - 1,
                        empty_column + 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 1, empty_column - 2) && sp->board[empty_row - 1][empty_column - 2] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row - 1,
                        empty_column - 2,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 2, empty_column + 1) && sp->board[empty_row + 2][empty_column + 1] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row + 2,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row + 2, empty_column - 1) && sp->board[empty_row + 2][empty_column - 1] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row + 2,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 2, empty_column + 1) && sp->board[empty_row - 2][empty_column + 1] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row - 2,
                        empty_column + 1,
                        empty_row,
                        empty_column
                      ));
  if (in_board(empty_row - 2, empty_column - 1) && sp->board[empty_row - 2][empty_column - 1] == 'k') 
    actions.push_back((Action*) new Problem1Action(
                        'k',
                        empty_row - 2,
                        empty_column - 1,
                        empty_row,
                        empty_column
                      ));
 
  return actions;
}


State* p1_transition(State* s, Action* a) {
  auto sp = (Problem1State*) s;
  auto ap = (Problem1Action*) a;
  auto new_state = new Problem1State(sp);

  new_state->board[ap->dest_row][ap->dest_column] = ap->piece;
  new_state->board[ap->origin_row][ap->origin_column] = '_';

  return new_state;
}

bool p1_objective_test(State* s) {
  auto sp = (Problem1State*) s;
  return sp->board[2][5] == 'k';
}

int p1_heuristic_evaluation(State* s) {
  return 1;
}
