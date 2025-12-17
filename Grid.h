#ifndef GRID_H
#define GRID_H

#include "Cell.h"
#include <vector>
#include <memory>

/**
 * @brief Manages the 2D grid for pathfinding visualization
 */
class Grid {
public:
    Grid(int rows, int cols);
    
    // Grid dimensions
    int getRows() const { return rows_; }
    int getCols() const { return cols_; }
    
    // Cell access
    Cell& getCell(int row, int col);
    const Cell& getCell(int row, int col) const;
    
    // Special cell positions
    void setStart(int row, int col);
    void setGoal(int row, int col);
    void setObstacle(int row, int col, bool isObstacle);
    
    std::pair<int, int> getStart() const { return start_; }
    std::pair<int, int> getGoal() const { return goal_; }
    
    // Validation
    bool isValid(int row, int col) const;
    bool isStart(int row, int col) const;
    bool isGoal(int row, int col) const;
    
    // Reset grid (keeps obstacles, start, goal)
    void reset();
    void clearAll();
    
    // Selective clearing methods
    void clearObstacles();  // Remove all obstacles, keep start/goal
    void clearStart();       // Remove start position
    void clearGoal();        // Remove goal position
    
    // Get neighbors (4-directional)
    std::vector<std::pair<int, int>> getNeighbors(int row, int col) const;
    
private:
    int rows_;
    int cols_;
    std::vector<std::vector<Cell>> cells_;
    std::pair<int, int> start_;
    std::pair<int, int> goal_;
    bool hasStart_;
    bool hasGoal_;
};

#endif // GRID_H

