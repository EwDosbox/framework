#include "Action.hpp"
#include "World.hpp"

#include <string>
#include <unordered_map>
#include <unordered_set>

class InputHandler {
private:
  std::unordered_set<int> heldKeys;
  std::unordered_set<int> pressedSinceLastCheck;

  std::unordered_map<Action, int> actionBindings;
  std::unordered_map<int, std::string> keyDictionary;

  bool hasLastMousePos = false;
  double lastMouseX = 0.0;
  double lastMouseY = 0.0;
  double deltaMouseX = 0.0;
  double deltaMouseY = 0.0;

  void LogKey(int key, const std::string &action);

public:
  InputHandler();

  void RegisterKeyStroke(int key, int action);
  void RegisterMouseMove(double x, double y);
  void RegisterMouseButton(int button, int action, int mods);

  bool IsKeyHeld(Action action) const;
  bool WasActionPressedSinceLastCheck(Action action);

  void ConsumeMouseDelta(double &dx, double &dy);
  void ClearFrameEdgeStates();

  std::string LookupKeyName(int key) const;
  int LookupActionKey(Action action) const;
};