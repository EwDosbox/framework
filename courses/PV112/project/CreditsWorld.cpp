#include "CreditsWorld.hpp"

#include <glm/gtc/matrix_transform.hpp>

using namespace glm;
using namespace std;

void CreditsWorld::Initialize() {
  state = GameState::Menu;
  pObjects.clear();
  pInstantiatedObjects.clear();

  pPlayer = make_unique<PlayerCamera>();
  pPlayer->InitializeGPU();
  pPlayer->UpdateGPU();
  pPlayer->BindGPU();
}

void CreditsWorld::Tick(float fixed_dt) { World::Tick(fixed_dt); }