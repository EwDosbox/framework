#pragma once

#include "World.hpp"

class CreditsWorld : public World {
public:
  using World::World;

  void Initialize() override;
  void Tick() override;
  void InteractInput() override;
};