#ifndef PATHFINDER_H
#define PATHFINDER_H

#include "Grid.h"
#include "Node.h"
#include <vector>
#include <functional>

/**
 * @brief Base class for all pathfinding algorithms
 * Provides common interface and visualization callback mechanism
 */
class Pathfinder {
public:
    Pathfinder(Grid& grid);
    virtual ~Pathfinder() = default;
    
    /**
     * @brief Execute the pathfinding algorithm
     * @param visualizationCallback Called for each step to update visualization
     * @return Vector of (row, col) pairs representing the path, empty if no path found
     */
    virtual std::vector<std::pair<int, int>> findPath(
        std::function<void(int, int, CellType)> visualizationCallback = nullptr
    ) = 0;
    
    /**
     * @brief Reconstruct path from goal node using parent pointers
     */
    std::vector<std::pair<int, int>> reconstructPath(
        std::shared_ptr<Node> goalNode) const;
    
protected:
    Grid& grid_;
    
    /**
     * @brief Calculate Manhattan distance heuristic
     */
    int manhattanDistance(int row1, int col1, int row2, int col2) const;
    
    /**
     * @brief Check if a node has been visited
     */
    bool isVisited(const std::vector<std::vector<bool>>& visited, 
                   int row, int col) const;
    
    /**
     * @brief Mark a node as visited
     */
    void markVisited(std::vector<std::vector<bool>>& visited, 
                     int row, int col) const;
};

#endif // PATHFINDER_H

