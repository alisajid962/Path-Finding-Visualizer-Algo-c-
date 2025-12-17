#include "BFS.h"
#include <memory>

BFS::BFS(Grid& grid) : Pathfinder(grid) {}

std::vector<std::pair<int, int>> BFS::findPath(
    std::function<void(int, int, CellType)> visualizationCallback) {
    
    while (!frontier_.empty()) {
        frontier_.pop();
    }
    auto start = grid_.getStart();
    auto goal = grid_.getGoal();
    
    if (start.first == -1 || goal.first == -1) {
        return {}; 
    }
    
    std::vector<std::vector<bool>> visited(
        grid_.getRows(), 
        std::vector<bool>(grid_.getCols(), false)
    );
    auto startNode = std::make_shared<Node>(start.first, start.second);
    frontier_.push(startNode);
    markVisited(visited, start.first, start.second);
    
    std::shared_ptr<Node> goalNode = nullptr;
    
    // BFS exploration
    while (!frontier_.empty()) {
        auto current = frontier_.front();
        frontier_.pop();
        
        int row = current->row;
        int col = current->col;
        if (grid_.isGoal(row, col)) {
            goalNode = current;
            break;
        }
        if (!grid_.isStart(row, col) && !grid_.isGoal(row, col)) {
            if (visualizationCallback) {
                visualizationCallback(row, col, CellType::VISITED);
            }
        }
        

        auto neighbors = grid_.getNeighbors(row, col);
        for (const auto& neighbor : neighbors) {
            int nRow = neighbor.first;
            int nCol = neighbor.second;
            
            if (!isVisited(visited, nRow, nCol)) {
                markVisited(visited, nRow, nCol);
                
                auto neighborNode = std::make_shared<Node>(nRow, nCol);
                neighborNode->parent = current;
                neighborNode->cost = current->cost + 1;
                
                frontier_.push(neighborNode);
            }
        }
    }
    
    if (goalNode) {
        auto path = reconstructPath(goalNode);
        return path;
    }
    
    return {};
}

