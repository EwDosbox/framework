#pragma once

#include "PlayerCamera.hpp"
#include "SceneObject.hpp"
#include "application.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

enum class GameState { Menu, InGame, Paused, Win };
class InputHandler;

class World {
protected:
  static inline int tickFreq = 60;
  static inline float timeBetweenTicks = 1.0 / (tickFreq / 1000.0);

  float accumulator = 0.0f;
  int tickCount = 0;

  std::filesystem::path folderPath;

  std::vector<std::unique_ptr<SceneObject>> pObjects;
  std::vector<std::unique_ptr<SceneObject>> pInstantiatedObjects;

  std::unique_ptr<PlayerCamera> pPlayer;
  InputHandler *pInputHandler = nullptr;

  glm::vec3 bounds;

  glm::vec3 lightPosition = glm::vec3(0.0f, 10.0f, 0.0f);

  GameState state = GameState::Menu;

public:
  World(std::filesystem::path folder_path);
  virtual ~World() = default;

  virtual void Initialize();
  virtual void Tick();
  virtual void OnResize(int width, int height);
  virtual void InteractInput();

  glm::vec3 GetBounds() { return bounds; }
  glm::vec3 GetLightPosition() const { return lightPosition; }
  std::vector<std::unique_ptr<SceneObject>> &GetObjects() { return pObjects; }
  std::vector<std::unique_ptr<SceneObject>> &GetInstantiatedObjects() {
    return pInstantiatedObjects;
  }
  std::filesystem::path GetFolder() { return folderPath; }
  GameState GetState() const { return state; };

  void SetState(GameState new_state) { state = new_state; }
  void SetInputHandler(InputHandler *inputHandler) {
    pInputHandler = inputHandler;
  }

  void UpdatePlayer();

  void AdvanceTime(float dt);

  void MouseInputs();
  void MoveInputs();
  void OtherInputs();

  void WorldLog(const std::string &message);
};