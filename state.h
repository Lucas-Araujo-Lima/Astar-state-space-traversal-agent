#ifndef __STATE__
#define __STATE__

#include <functional>
#include <string>

// the agent's caller must define their own actions that extend this class
class Action {
  public:
  virtual std::string to_string() = 0;
  int cost;

  Action(int cost_);
  virtual ~Action();
};


// the agent's caller must define their own states that extend this class
class State {
  public:
  State* parent;
  Action* action; // action that led from parent to this state

  int g;
  int h;

  virtual bool equals(const State* other) const = 0;
  virtual std::size_t hash() const = 0;

  virtual ~State() {}
};


#endif
