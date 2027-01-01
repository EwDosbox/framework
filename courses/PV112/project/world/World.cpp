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

void World::Tick() {
  tickCount++;
  // WorldLog("Tick");
}

void World::OnResize(int width, int height) {
  if (height <= 0 || !pPlayer)
    return;
  float aspect = static_cast<float>(width) / static_cast<float>(height);
  pPlayer->SetAspectRatio(aspect);
  pPlayer->UpdateGPU();
}

void World::UpdatePlayer() { pPlayer->UpdateGPU(); }

void World::AdvanceTime(float dt) {
  if (state != GameState::InGame) {
    return;
  }

  accumulator += dt;
  while (accumulator >= timeBetweenTicks) {
    accumulator -= timeBetweenTicks;
    Tick();
  }
}

void World::WorldLog(const std::string &message) {
  Utility::Log("Tick " + to_string(tickCount) + ": " + message);
}