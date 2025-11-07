#include "include/PerlinNoise.hpp"
#include "include/Cell.hpp"
#include "include/AStar.hpp"

int main() 
{
  const int WINDOW_SIZE = 600;
  sf::RenderWindow window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "A* Pathfinding Algorithm Visualizer");
  window.setFramerateLimit(60);

  AStar astar;

  while (window.isOpen()) 
  {
    sf::Event event;
    while (window.pollEvent(event)) 
    {
      if (event.type == sf::Event::Closed) 
      {
        window.close();
      }
    }

    astar.update();
    astar.draw(window);
  }

  return 0;
}
