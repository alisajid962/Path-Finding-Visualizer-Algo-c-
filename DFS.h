#ifndef DFS_H
#define DFS_H

#include "Pathfinder.h"
#include <stack>
#include <memory>

/**
 * @brief Depth First Search pathfinding algorithm
 * Uses stack-based exploration (or recursion), does not guarantee shortest path
 */
class DFS : public Pathfinder {
public:
    DFS(Grid& grid);
    
    std::vector<std::pair<int, int>> findPath(
        std::function<void(int, int, CellType)> visualizationCallback = nullptr
    ) override;
    
private:
    std::stack<std::shared_ptr<Node>> frontier_;
    
    /**
     * @brief Recursive DFS helper function
     */
    std::shared_ptr<Node> dfsRecursive(
        int row, int col,
        std::vector<std::vector<bool>>& visited,
        std::function<void(int, int, CellType)>& visualizationCallback
    );
};

#endif // DFS_H

