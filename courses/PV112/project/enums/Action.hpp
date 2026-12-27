#include <string>

enum class Action {
  WalkFrnt,
  WalkBack,
  WalkLeft,
  WalkRght,

  Interact,

  Skip
};

std::string ActionToName(Action action);