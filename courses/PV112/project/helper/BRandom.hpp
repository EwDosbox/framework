
class BRandom {
private:
  int seed;

public:
  BRandom(int seed);

  float Next();
  float Next(float max);
  float Next(float min, float max);
};