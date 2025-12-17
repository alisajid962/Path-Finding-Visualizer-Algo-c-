#include "DFS.h"
#include <memory>

DFS::DFS(Grid& grid) : Pathfinder(grid) {}

std::vector<std::pair<int, int>> DFS::findPath(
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
    
    // Initialize visited matrix
    std::vector<std::vector<bool>> visited(
        grid_.getRows(), 
        std::vector<bool>(grid_.getCols(), false)
    );
    
    // Use recursive DFS
    std::shared_ptr<Node> goalNode = dfsRecursive(
        start.first, start.second, visited, visualizationCallback
    );
    
    // Reconstruct and return path
    if (goalNode) {
        auto path = reconstructPath(goalNode);
        return path;
    }
    
    return {}; // No path found
}

std::shared_ptr<Node> DFS::dfsRecursive(
    int row, int col,
    std::vector<std::vector<bool>>& visited,
    std::function<void(int, int, CellType)>& visualizationCallback) {
    
    // Check if goal reached
    if (grid_.isGoal(row, col)) {
        return std::make_shared<Node>(row, col);
    }
    
    // Mark as visited
    markVisited(visited, row, col);
    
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
        
        if (!isVisited(visited, nRow, nCol)) {
            auto neighborNode = dfsRecursive(nRow, nCol, visited, visualizationCallback);
            
            if (neighborNode) {
                // Found goal through this neighbor
                auto currentNode = std::make_shared<Node>(row, col);
                neighborNode->parent = currentNode;
                return neighborNode;
            }
        }
    }
    
    return nullptr; // No path found from this node
}

