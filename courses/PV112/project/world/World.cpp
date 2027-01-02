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
void World::InteractInput() { return; }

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

void World::MouseInputs() {
  double dx = 0.0, dy = 0.0;
  pInputHandler->ConsumeMouseDelta(dx, dy);
  pPlayer->RotateWorld(dx, dy);
}

void World::MoveInputs() {

  vec3 wishDir(0.0f);
  if (pInputHandler->IsKeyHeld(Action::WalkFrnt))
    wishDir.z -= 1.0f;
  if (pInputHandler->IsKeyHeld(Action::WalkBack))
    wishDir.z += 1.0f;
  if (pInputHandler->IsKeyHeld(Action::WalkLeft))
    wishDir.x -= 1.0f;
  if (pInputHandler->IsKeyHeld(Action::WalkRght))
    wishDir.x += 1.0f;

  pPlayer->MoveWorld(wishDir, timeBetweenTicks);
}

void World::OtherInputs() {
  if (pInputHandler->WasActionPressedSinceLastCheck(Action::Interact)) {
    InteractInput();
  }
  if (pInputHandler->WasActionPressedSinceLastCheck(Action::Skip)) {
    SetState(GameState::Paused);
  }
}

void World::WorldLog(const std::string &message) {
  Utility::Log("Tick " + to_string(tickCount) + ": " + message);
}
