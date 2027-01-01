#include "ForestWorld.hpp"
#include "Utility.hpp"
#include "World.hpp"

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

  pPlayer = make_unique<PlayerCamera>();
  pPlayer->Initialize();

  auto ground = make_unique<SceneObject>(this, "plane");
  ground->SetPosition(bounds.x / 2.0f, 0.0f, bounds.z / 2.0f);
  ground->SetScale(bounds.x, 1.0f, bounds.z);
  Material ground_material;
  ground_material.diffuse_color = vec3(0.3f, 0.3f, 0.3f);
  ground_material.shininess = 8.0f;
  ground->SetMaterial(ground_material);
  pObjects.push_back(std::move(ground));

  auto hero_bunny = make_unique<SceneObject>(this, "bunny");
  hero_bunny->SetPosition(bounds.x / 2.0f, 0.0f, bounds.z / 2.0f - 3.0f);
  Material hero_material;
  hero_material.diffuse_color = vec3(0.8f, 0.2f, 0.2f);
  hero_bunny->SetMaterial(hero_material);
  pObjects.push_back(std::move(hero_bunny));

  const int crowd_size = 5;
  vector<mat4> bunny_crowd_transforms;
  bunny_crowd_transforms.reserve(crowd_size);
  for (int i = 0; i < crowd_size; i++) {
    float t = crowd_size > 1 ? static_cast<float>(i) / (crowd_size - 1) : 0.0f;
    float x = 2.0f + t * (bounds.x - 4.0f);
    mat4 model = translate(mat4(1.0f), vec3(x, 0.0f, 2.0f));
    bunny_crowd_transforms.push_back(model);
  }
  auto bunny_crowd = make_unique<SceneObject>(
      this, "bunny", std::move(bunny_crowd_transforms));
  Material crowd_material;
  crowd_material.diffuse_color = vec3(0.6f, 0.6f, 0.2f);
  bunny_crowd->SetMaterial(crowd_material);
  pInstantiatedObjects.push_back(std::move(bunny_crowd));
}

void ForestWorld::Tick() {
  World::Tick();

  if (!pInputHandler || !pPlayer)
    return;

  double dx = 0.0, dy = 0.0;
  pInputHandler->ConsumeMouseDelta(dx, dy);
  pPlayer->RotateWorld(dx, dy);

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

  WorldLog(Utility::ToString(pPlayer->GetPosition()));

  if (pInputHandler->WasActionPressedSinceLastCheck(Action::Interact)) {
    WorldLog("Interact");
  }
  if (pInputHandler->WasActionPressedSinceLastCheck(Action::Skip)) {
    SetState(GameState::Paused);
  }
}