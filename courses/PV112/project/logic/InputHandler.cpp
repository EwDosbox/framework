#include "InputHandler.hpp"
#include "Utility.hpp"

#include <GLFW/glfw3.h>
#include <string>

using namespace std;

InputHandler::InputHandler() {
  keyDictionary = {{GLFW_KEY_W, "W"},        {GLFW_KEY_A, "A"},
                   {GLFW_KEY_S, "S"},        {GLFW_KEY_D, "D"},
                   {GLFW_KEY_ESCAPE, "ESC"}, {GLFW_KEY_E, "E"}};

  actionBindings = {
      {Action::WalkFrnt, GLFW_KEY_W},  {Action::WalkLeft, GLFW_KEY_A},
      {Action::WalkBack, GLFW_KEY_S},  {Action::WalkRght, GLFW_KEY_D},
      {Action::Skip, GLFW_KEY_ESCAPE}, {Action::Interact, GLFW_KEY_E},
  };
}

void InputHandler::LogKey(int key, const std::string &state) {
  std::string keyName = LookupKeyName(key);
  std::string actionName = "None";

  for (const auto &[action, boundKey] : actionBindings) {
    if (boundKey == key) {
      actionName = ActionToName(action);
      break;
    }
  }

  Utility::Log("key: " + keyName + " action: " + actionName +
               " state: " + state);
}

void InputHandler::RegisterKeyStroke(int key, int action) {
  if (action == GLFW_PRESS) {
    LogKey(key, "pressed");

    heldKeys.insert(key);
    pressedSinceLastCheck.insert(key);
  } else if (action == GLFW_RELEASE) {
    LogKey(key, "released");

    heldKeys.erase(key);
  }
}

void InputHandler::RegisterMouseMove(double x, double y) {
  Utility::Log("Mouse moved: " + to_string(x) + ", " + to_string(y));

  if (!hasLastMousePos) {
    lastMouseX = x;
    lastMouseY = y;
    hasLastMousePos = true;
    return;
  }

  deltaMouseX += x - lastMouseX;
  deltaMouseY += y - lastMouseY;
  lastMouseX = x;
  lastMouseY = y;
}

void InputHandler::RegisterMouseButton(int button, int action, int mods) {
  (void)button;
  (void)action;
  (void)mods;
}

bool InputHandler::IsKeyHeld(Action action) const {
  return heldKeys.contains(LookupActionKey(action));
}

bool InputHandler::WasActionPressedSinceLastCheck(Action action) {
  auto it = actionBindings.find(action);
  if (it == actionBindings.end()) {
    return false;
  }
  return pressedSinceLastCheck.erase(it->second) > 0;
}

void InputHandler::ConsumeMouseDelta(double &dx, double &dy) {
  dx = deltaMouseX;
  dy = deltaMouseY;
  deltaMouseX = 0.0;
  deltaMouseY = 0.0;
}

void InputHandler::ClearFrameEdgeStates() {
  pressedSinceLastCheck.clear();
  deltaMouseX = 0.0;
  deltaMouseY = 0.0;
}

std::string InputHandler::LookupKeyName(int key) const {
  auto it = keyDictionary.find(key);
  return it != keyDictionary.end() ? it->second : std::to_string(key);
}

int InputHandler::LookupActionKey(Action action) const {
  auto it = actionBindings.find(action);
  return it != actionBindings.end() ? it->second : -1;
}