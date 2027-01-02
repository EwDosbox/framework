#include "MenuWorld.hpp"

#include "World.hpp"

#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace glm;
using namespace std;

void MenuWorld::Initialize() {
  bounds = vec3(1, 1, 1);

  state = GameState::Menu;
  pObjects.clear();
  pInstantiatedObjects.clear();

  pPlayer = make_unique<PlayerCamera>(this);
  pPlayer->Initialize();
}

void MenuWorld::Tick() { World::Tick(); }
void MenuWorld::InteractInput() { return; }
