#ifndef BESTFS_H
#define BESTFS_H

#include "Pathfinder.h"
#include <queue>
#include <vector>
#include <memory>
#include <functional>
class BestFS : public Pathfinder {
public:
    BestFS(Grid& grid);
    
    std::vector<std::pair<int, int>> findPath(
        std::function<void(int, int, CellType)> visualizationCallback = nullptr
    ) override;
    
private:
    /**
     * @brief Priority queue comparator for BestFS (lower heuristic = higher priority)
     */
    struct NodeComparator {
        bool operator()(const std::shared_ptr<Node>& a, 
                       const std::shared_ptr<Node>& b) const {
            return a->heuristic > b->heuristic; // Min-heap
        }
    };
    
    std::priority_queue<std::shared_ptr<Node>, 
                       std::vector<std::shared_ptr<Node>>, 
                       NodeComparator> frontier_;
    
    /**
     * @brief Calculate heuristic value (Manhattan distance to goal)
     */
    int calculateHeuristic(int row, int col) const;
};

#endif // BESTFS_H

