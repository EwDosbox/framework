#include "BRandom.hpp"

#include <cstdlib>

BRandom::BRandom(int seed) {
  this->seed = seed;
  srand(seed);
}

float BRandom::Next() {
  return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

float BRandom::Next(float max) { return Next() * max; }

float BRandom::Next(float min, float max) {
  return min + (Next() * (max - min));
}
