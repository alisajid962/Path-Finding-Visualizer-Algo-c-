#ifndef BFS_H
#define BFS_H

#include "Pathfinder.h"
#include <queue>
#include <memory>

/**
 * @brief Breadth First Search pathfinding algorithm
 * Uses queue-based exploration, guarantees shortest path (in terms of steps)
 */
class BFS : public Pathfinder {
public:
    BFS(Grid& grid);
    
    std::vector<std::pair<int, int>> findPath(
        std::function<void(int, int, CellType)> visualizationCallback = nullptr
    ) override;
    
private:
    std::queue<std::shared_ptr<Node>> frontier_;
};

#endif // BFS_H

