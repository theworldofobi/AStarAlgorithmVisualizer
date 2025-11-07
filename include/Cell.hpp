#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <memory>

class Cell 
{
public:
  int i, j;
  double f, g, h;
  int cellScale;
  std::vector<std::shared_ptr<Cell>> neighbours;
  std::weak_ptr<Cell> previous;
  bool isWall;

  Cell(int i, int j, int scale, int cols, PerlinNoise& perlin) 
      : i(i)
      , j(j)
      , f(0)
      , g(0)
      , h(0)
      , previous(nullptr)
      , isWall(false) 
  {
    cellScale = scale / cols;
    
    // Perlin noise for wall generation
    double noiseScale = 15.0;
    double noiseValue = perlin.noise(i / noiseScale, j / noiseScale);
    
    if (noiseValue > 0) 
    {
      isWall = (rand() % 100) < 38; // 38% chance to be a wall
    }
  }

  void addNeighbours(std::vector<std::vector<std::shared_ptr<Cell>>>& grid, int cols, int rows) 
  {
    // Top
    if (j > 0) neighbours.push_back(grid[i][j - 1]);
    // Bottom
    if (j < rows - 1) neighbours.push_back(grid[i][j + 1]);
    // Left
    if (i > 0) neighbours.push_back(grid[i - 1][j]);
    // Right
    if (i < cols - 1) neighbours.push_back(grid[i + 1][j]);
  }

  void draw(sf::RenderWindow& window, sf::Color color) 
  {
    sf::RectangleShape rect(sf::Vector2f(cellScale, cellScale));
    rect.setPosition(i * cellScale, j * cellScale);
    rect.setFillColor(color);
    window.draw(rect);
  }
};

