#pragma once

#include "World.hpp"
#include <filesystem>

class ForestWorld : public World {
public:
  using World::World;

  void Initialize() override;
  void Tick() override;
  void InteractInput() override;
};