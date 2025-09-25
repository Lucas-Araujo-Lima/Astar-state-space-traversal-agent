
#include <queue>
#include <stdexcept>
#include "state.h"
#include "queue.h"

bool Queue::empty() {
  return q.empty();
}

void Queue::push(const State* s) {
  if (!s) throw std::invalid_argument("null pointer pushed to queue");
  q.push(s);
}

const State* Queue::pop() {
  if (q.empty()) return nullptr;

  const State* top = q.top();
  q.pop();
  return top;
}

