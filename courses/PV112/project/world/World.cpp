#include "World.hpp"
#include "PlayerCamera.hpp"
#include "SceneObject.hpp"
#include "Utility.hpp"
#include <filesystem>
#include <glm/fwd.hpp>
#include <memory>
#include <string>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define GLFW_INCLUDE_NONE
#include <GL/gl.h>

using namespace glm;
using namespace std;

World::World(filesystem::path project_path) { this->folderPath = project_path; }
void World::Initialize() { return; }

vec3 World::GetBounds() { return this->bounds; }
vec3 World::GetLightPosition() const { return this->lightPosition; }

std::vector<std::unique_ptr<SceneObject>> &World::GetObjects() {
  return pObjects;
}
std::vector<std::unique_ptr<SceneObject>> &World::GetInstantiatedObjects() {
  return pInstantiatedObjects;
}

GameState World::GetState() const { return state; }
void World::SetState(GameState new_state) { state = new_state; }
filesystem::path World::GetFolder() { return this->folderPath; }

void World::AdvanceTime(float dt) {
  if (state != GameState::InGame) {
    return;
  }

  accumulator += dt;
  while (accumulator >= tickInterval) {
    accumulator -= tickInterval;
    Tick(tickInterval);
  }
}

void World::Tick(float fixed_dt) {
  (void)fixed_dt;
  tickCount++;
}

void World::WorldLog(const std::string &message) {
  Utility::Log("Tick " + to_string(tickCount) + ": " + message);
}