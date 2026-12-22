#pragma once

#include "World.hpp"

class MenuWorld : public World {
public:
  using World::World;

  void Initialize() override;
  void Tick(float fixed_dt) override;
};
