#include "MenuWorld.hpp"

#include <glm/gtc/matrix_transform.hpp>

using namespace glm;
using namespace std;

void MenuWorld::Initialize() {
  state = GameState::Menu;
  pObjects.clear();
  pInstantiatedObjects.clear();

  pPlayer = make_unique<PlayerCamera>();
  pPlayer->InitializeGPU();
  pPlayer->UpdateGPU();
  pPlayer->BindGPU();
}

void MenuWorld::Tick(float fixed_dt) { World::Tick(fixed_dt); }