#include "Pathfinder.h"
#include <cmath>

Pathfinder::Pathfinder(Grid& grid) : grid_(grid) {}

std::vector<std::pair<int, int>> Pathfinder::reconstructPath(
    std::shared_ptr<Node> goalNode) const {
    std::vector<std::pair<int, int>> path;
    
    if (!goalNode) {
        return path;
    }
    
    std::shared_ptr<Node> current = goalNode;
    while (current) {
        path.push_back({current->row, current->col});
        current = current->parent;
    }
    
    // Reverse to get path from start to goal
    std::reverse(path.begin(), path.end());
    return path;
}

int Pathfinder::manhattanDistance(int row1, int col1, int row2, int col2) const {
    return std::abs(row1 - row2) + std::abs(col1 - col2);
}

bool Pathfinder::isVisited(const std::vector<std::vector<bool>>& visited, 
                           int row, int col) const {
    if (row < 0 || row >= static_cast<int>(visited.size()) ||
        col < 0 || col >= static_cast<int>(visited[0].size())) {
        return false;
    }
    return visited[row][col];
}

void Pathfinder::markVisited(std::vector<std::vector<bool>>& visited, 
                             int row, int col) const {
    if (row >= 0 && row < static_cast<int>(visited.size()) &&
        col >= 0 && col < static_cast<int>(visited[0].size())) {
        visited[row][col] = true;
    }
}

