#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>

class PerlinNoise 
{
private:
  std::vector<int> perm;

  double fade(double t) 
  {
    return t * t * t * (t * (t * 6 - 15) + 10);
  }

  double lerp(double a, double b, double t) 
  {
    return a + t * (b - a);
  }

  double grad(int hash, double x, double y) 
  {
    int h = hash & 15;
    double u = h < 8 ? x : y;
    double v = h < 4 ? y : (h == 12 || h == 14 ? x : 0);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
  }

public:
  PerlinNoise() 
  {
    perm.resize(512);
    for (int i = 0; i < 256; i++) 
    {
      perm[i] = i;
    }

    // Shuffle
    for (int i = 0; i < 256; i++) 
    {
      int swapIndex = rand() % 256;
      std::swap(perm[i], perm[swapIndex]);
    }

    // Duplicate
    for (int i = 256; i < 512; i++) 
    {
      perm[i] = perm[i - 256];
    }
  }

  double noise(double x, double y) 
  {
    int X = static_cast<int>(floor(x)) & 255;
    int Y = static_cast<int>(floor(y)) & 255;

    x -= floor(x);
    y -= floor(y);

    double u = fade(x);
    double v = fade(y);

    int A = perm[X] + Y;
    int B = perm[X + 1] + Y;

    return lerp(
      lerp(grad(perm[A], x, y), grad(perm[B], x - 1, y), u),
      lerp(grad(perm[A + 1], x, y - 1), grad(perm[B + 1], x - 1, y - 1), u),
      v
    );
  }
};

