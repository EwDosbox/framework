#include "ForestWorld.hpp"

#include "PlayerCamera.hpp"
#include "Utility.hpp"

#include <filesystem>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>

using namespace glm;
using namespace std;

void ForestWorld::Initialize() {
  bounds = vec3(20, 20, 20);

  state = GameState::InGame;
  pObjects.clear();
  pInstantiatedObjects.clear();

  pPlayer = make_unique<PlayerCamera>(this);
  pPlayer->Initialize();

  Material ground_material;
  ground_material.diffuse_color = vec3(0.3f, 0.3f, 0.3f);
  ground_material.shininess = 8.0f;

  auto ground = make_unique<SceneObject>(this, "plane", vec3(0), vec3(1),
                                         bounds, ground_material);
  pObjects.push_back(std::move(ground));

  Material hero_material;
  hero_material.diffuse_color = vec3(0.8f, 0.2f, 0.2f);
  auto hero_bunny = make_unique<SceneObject>(this, "bunny", vec3(0, 2, 1),
                                             vec3(1), vec3(1), hero_material);
  pObjects.push_back(std::move(hero_bunny));
}

void ForestWorld::Tick() {
  World::Tick();

  if (!pInputHandler || !pPlayer)
    return;

  MouseInputs();
  MoveInputs();
  OtherInputs();

  WorldLog(Utility::ToString(pPlayer->GetPosition()));
}

void ForestWorld::InteractInput() { return; }
