#ifndef UCS_H
#define UCS_H

#include "Pathfinder.h"
#include <queue>
#include <vector>
#include <memory>
#include <functional>

/**
 * @brief Uniform Cost Search pathfinding algorithm
 * Uses priority queue based on cost, guarantees optimal path (minimum cost)
 */
class UCS : public Pathfinder {
public:
    UCS(Grid& grid);
    
    std::vector<std::pair<int, int>> findPath(
        std::function<void(int, int, CellType)> visualizationCallback = nullptr
    ) override;
    
private:
    /**
     * @brief Priority queue comparator for UCS (lower cost = higher priority)
     */
    struct NodeComparator {
        bool operator()(const std::shared_ptr<Node>& a, 
                       const std::shared_ptr<Node>& b) const {
            return a->cost > b->cost; // Min-heap
        }
    };
    
    std::priority_queue<std::shared_ptr<Node>, 
                       std::vector<std::shared_ptr<Node>>, 
                       NodeComparator> frontier_;
    
    /**
     * @brief Get cost to move to a cell (default: 1, can be customized)
     */
    int getMoveCost(int row, int col) const;
};

#endif // UCS_H

