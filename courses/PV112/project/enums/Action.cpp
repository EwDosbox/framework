#include "Action.hpp"

#include <string>

std::string ActionToName(Action action) {
  switch (action) {
  case Action::WalkFrnt:
    return "WalkFrnt";
  case Action::WalkBack:
    return "WalkBack";
  case Action::WalkLeft:
    return "WalkLeft";
  case Action::WalkRght:
    return "WalkRght";
  case Action::Interact:
    return "Interact";
  case Action::Skip:
    return "Skip";
  }
  return "Unknown";
}