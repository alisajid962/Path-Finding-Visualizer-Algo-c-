#include "UCS.h"
#include <memory>
#include <climits>

UCS::UCS(Grid& grid) : Pathfinder(grid) {}

std::vector<std::pair<int, int>> UCS::findPath(
    std::function<void(int, int, CellType)> visualizationCallback) {
    
    // Clear previous state
    while (!frontier_.empty()) {
        frontier_.pop();
    }
    
    // Get start and goal positions
    auto start = grid_.getStart();
    auto goal = grid_.getGoal();
    
    if (start.first == -1 || goal.first == -1) {
        return {}; // No start or goal set
    }
    
    // Initialize cost matrix (tracks minimum cost to reach each cell)
    std::vector<std::vector<int>> cost(
        grid_.getRows(), 
        std::vector<int>(grid_.getCols(), INT_MAX)
    );
    
    // Initialize visited matrix
    std::vector<std::vector<bool>> visited(
        grid_.getRows(), 
        std::vector<bool>(grid_.getCols(), false)
    );
    
    // Initialize frontier with start node
    auto startNode = std::make_shared<Node>(start.first, start.second, 0);
    frontier_.push(startNode);
    cost[start.first][start.second] = 0;
    
    std::shared_ptr<Node> goalNode = nullptr;
    
    // UCS exploration
    while (!frontier_.empty()) {
        auto current = frontier_.top();
        frontier_.pop();
        
        int row = current->row;
        int col = current->col;
        
        // Skip if already visited with better cost
        if (visited[row][col]) {
            continue;
        }
        
        markVisited(visited, row, col);
        
        // Check if we reached the goal
        if (grid_.isGoal(row, col)) {
            goalNode = current;
            break;
        }
        
        // Visualize current cell as visited (if not start/goal)
        if (!grid_.isStart(row, col) && !grid_.isGoal(row, col)) {
            if (visualizationCallback) {
                visualizationCallback(row, col, CellType::VISITED);
            }
        }
        
        // Explore neighbors
        auto neighbors = grid_.getNeighbors(row, col);
        for (const auto& neighbor : neighbors) {
            int nRow = neighbor.first;
            int nCol = neighbor.second;
            
            int moveCost = getMoveCost(nRow, nCol);
            int newCost = current->cost + moveCost;
            
            // If we found a better path to this neighbor
            if (newCost < cost[nRow][nCol]) {
                cost[nRow][nCol] = newCost;
                
                auto neighborNode = std::make_shared<Node>(nRow, nCol, newCost);
                neighborNode->parent = current;
                
                frontier_.push(neighborNode);
            }
        }
    }
    
    // Reconstruct and return path
    if (goalNode) {
        auto path = reconstructPath(goalNode);
        return path;
    }
    
    return {}; // No path found
}

int UCS::getMoveCost(int row, int col) const {
    // Default: uniform cost of 1 for all moves
    // Can be customized to have different terrain costs
    return 1;
}

