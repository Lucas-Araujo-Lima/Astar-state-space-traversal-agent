#ifndef __QUEUE__
#define __QUEUE__

#include <queue>
#include "state.h"

struct state_comparer {
  bool operator()(const State* a, const State* b) {
    if (!a || !b) return false;

    int a_f = a->g + a->h;
    int b_f = b->g + b->h;
    if (a_f != b_f) return a_f > b_f;

    return a->g < b->g;
  }
};


class Queue {
  private:
  std::priority_queue<const State*, std::vector<const State*>, std::function<bool(const State*, const State*)>> q;

  public:
  Queue(): q(state_comparer()) {};
  bool empty();
  void push(const State* s);
  const State* pop();
};

#endif
