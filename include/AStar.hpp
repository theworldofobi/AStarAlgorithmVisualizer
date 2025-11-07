#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <memory>

class AStar 
{
private:
  const int SCALE = 600;
  const int COLS = 100;
  const int ROWS = 100;
  
  std::vector<std::vector<std::shared_ptr<Cell>>> grid;
  std::vector<std::shared_ptr<Cell>> openSet;
  std::vector<std::shared_ptr<Cell>> closedSet;
  std::vector<std::shared_ptr<Cell>> path;
  
  std::shared_ptr<Cell> start;
  std::shared_ptr<Cell> end;
  bool isSearchComplete;
  PerlinNoise perlin;

  double calcHeuristic(std::shared_ptr<Cell> a, std::shared_ptr<Cell> b) 
  {
    return sqrt(pow(b->i - a->i, 2) + pow(b->j - a->j, 2));
  }

  void removeFromVector(std::vector<std::shared_ptr<Cell>>& vec, std::shared_ptr<Cell> el) 
  {
    vec.erase(std::remove(vec.begin(), vec.end(), el), vec.end());
  }

public:
  AStar() : isSearchComplete(false) 
  {
    srand(time(0));
    
    // Initialize grid
    grid.resize(COLS);
    for (int i = 0; i < COLS; i++) 
    {
      grid[i].resize(ROWS);
      for (int j = 0; j < ROWS; j++) 
      {
        grid[i][j] = new Cell(i, j, SCALE, COLS, perlin);
      }
    }

    // Add neighbours
    for (int i = 0; i < COLS; i++) 
    {
      for (int j = 0; j < ROWS; j++) 
      {
        grid[i][j]->addNeighbours(grid, COLS, ROWS);
      }
    }

    // Set start and end
    start = grid[0][0];
    end = grid[COLS - 1][ROWS - 1];
    start->isWall = false;
    end->isWall = false;

    openSet.push_back(start);
  }

  void update() 
  {
    if (openSet.empty() || isSearchComplete) 
    {
      return;
    }

    // Find cell with lowest f score
    int winner = 0;
    for (size_t i = 0; i < openSet.size(); i++) 
    {
      if (openSet[i]->f < openSet[winner]->f) 
      {
        winner = i;
      }
    }

    std::shared_ptr<Cell> current = openSet[winner];

    // Reconstruct path
    if (!isSearchComplete) 
    {
      path.clear();
      std::shared_ptr<Cell> temp = current;
      while (temp != nullptr) 
      {
        path.push_back(temp);
        temp = temp->previous;
      }
    }

    // Check if we reached the end
    if (current == end) 
    {
      std::cout << "Path found!" << std::endl;
      isSearchComplete = true;
      return;
    }

    removeFromVector(openSet, current);
    closedSet.push_back(current);

    // Check neighbours
    if (!isSearchComplete) 
    {
      for (std::shared_ptr<Cell> neighbour : current->neighbours) 
      {
        if (neighbour && !neighbour->isWall) 
        {
          bool inClosed = std::find(closedSet.begin(), closedSet.end(), neighbour) != closedSet.end();
          
          if (!inClosed) 
          {
            double tempG = current->g + 1;
            bool inOpen = std::find(openSet.begin(), openSet.end(), neighbour) != openSet.end();

            if (inOpen) 
            {
              if (tempG < neighbour->g) 
              {
                neighbour->g = tempG;
              }
            } else 
            {
              neighbour->g = tempG;
              openSet.push_back(neighbour);
            }

            neighbour->h = calcHeuristic(neighbour, end);
            neighbour->f = neighbour->g + neighbour->h;
            neighbour->previous = current;
          }
        }
      }
    }
  }

  void draw(sf::RenderWindow& window) 
  {
    window.clear(sf::Color::Black);

    // Draw all cells
    for (int i = 0; i < COLS; i++) 
    {
      for (int j = 0; j < ROWS; j++) 
      {
        if (grid[i][j]->isWall) 
        {
          grid[i][j]->draw(window, sf::Color(62, 62, 62));
        }
      }
    }

    // Draw path
    for (std::shared_ptr<Cell> cell : path) 
    {
      cell->draw(window, sf::Color(0, 0, 255));
    }

    // Draw start and end
    start->draw(window, sf::Color(255, 0, 0));
    end->draw(window, sf::Color(0, 255, 0));

    window.display();
  }

  int getScale() const { return SCALE; }
  bool isComplete() const { return isSearchComplete; }
};

