#ifndef NODE_H
#define NODE_H

#include "Cell.h"
#include <memory>

/**
 * @brief Node structure for pathfinding algorithms
 * Tracks position, parent, and cost information
 */
struct Node {
    int row;
    int col;
    std::shared_ptr<Node> parent;
    int cost;           // Cost to reach this node
    int heuristic;      // Heuristic value (for BestFS)
    
    Node(int r, int c) : row(r), col(c), parent(nullptr), 
                         cost(0), heuristic(0) {}
    
    Node(int r, int c, int cst) : row(r), col(c), parent(nullptr), 
                                   cost(cst), heuristic(0) {}
    
    Node(int r, int c, int cst, int h) : row(r), col(c), parent(nullptr), 
                                          cost(cst), heuristic(h) {}
    
    // For priority queue comparisons
    bool operator>(const Node& other) const {
        return (cost + heuristic) > (other.cost + other.heuristic);
    }
    
    bool operator<(const Node& other) const {
        return (cost + heuristic) < (other.cost + other.heuristic);
    }
    
    // For equality checks
    bool operator==(const Node& other) const {
        return row == other.row && col == other.col;
    }
};

#endif // NODE_H

