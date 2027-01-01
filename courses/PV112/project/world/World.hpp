#pragma once

#include "PlayerCamera.hpp"
#include "SceneObject.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

enum class GameState { Menu, InGame, Paused, Win };

class World {
protected:
  int tickFreq = 60;
  float timeBetweenTicks = 1.0 / 60;
  float accumulator = 0.0f;
  int tickCount = 0;
  std::filesystem::path folderPath;

  std::vector<std::unique_ptr<SceneObject>> pObjects;
  std::vector<std::unique_ptr<SceneObject>> pInstantiatedObjects;

  std::unique_ptr<PlayerCamera> pPlayer;

  glm::vec3 bounds;

  glm::vec3 lightPosition = glm::vec3(0.0f, 10.0f, 0.0f);

  GameState state = GameState::Menu;

public:
  World(std::filesystem::path folder_path);
  virtual ~World() = default;

  virtual void Initialize();
  virtual void Tick();

  glm::vec3 GetBounds();
  glm::vec3 GetLightPosition() const;

  std::vector<std::unique_ptr<SceneObject>> &GetObjects();
  std::vector<std::unique_ptr<SceneObject>> &GetInstantiatedObjects();

  std::filesystem::path GetFolder();

  GameState GetState() const;
  void SetState(GameState new_state);

  void AdvanceTime(float dt);
  void WorldLog(const std::string &message);
};