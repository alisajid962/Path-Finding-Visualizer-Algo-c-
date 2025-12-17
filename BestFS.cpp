#include "BestFS.h"
#include <memory>

BestFS::BestFS(Grid& grid) : Pathfinder(grid) {}

std::vector<std::pair<int, int>> BestFS::findPath(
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

    int startHeuristic = calculateHeuristic(start.first, start.second);
    auto startNode = std::make_shared<Node>(start.first, start.second, 0, startHeuristic);
    frontier_.push(startNode);
    
    std::shared_ptr<Node> goalNode = nullptr;

    while (!frontier_.empty()) {
        auto current = frontier_.top();
        frontier_.pop();
        
        int row = current->row;
        int col = current->col;

        if (isVisited(visited, row, col)) {
            continue;
        }
        
        markVisited(visited, row, col);
        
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
                int heuristic = calculateHeuristic(nRow, nCol);
                auto neighborNode = std::make_shared<Node>(nRow, nCol, 0, heuristic);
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

int BestFS::calculateHeuristic(int row, int col) const {
    auto goal = grid_.getGoal();
    return manhattanDistance(row, col, goal.first, goal.second);
}

