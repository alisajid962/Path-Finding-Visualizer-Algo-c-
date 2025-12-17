#ifndef CELL_H
#define CELL_H

/**
 * @brief Represents the state of a cell in the grid
 */
enum class CellType {
    EMPTY,      // Empty cell (white)
    OBSTACLE,   // Obstacle (black)
    START,      // Start position (green)
    GOAL,       // Goal position (red)
    VISITED,    // Visited during search (blue)
    PATH        // Part of final path (yellow)
};

/**
 * @brief Represents a single cell in the pathfinding grid
 */
class Cell {
public:
    Cell();
    Cell(int row, int col);
    
    // Getters
    int getRow() const { return row_; }
    int getCol() const { return col_; }
    CellType getType() const { return type_; }
    bool isVisited() const { return visited_; }
    int getCost() const { return cost_; }
    int getHeuristic() const { return heuristic_; }
    int getTotalCost() const { return cost_ + heuristic_; }
    
    // Setters
    void setType(CellType type) { type_ = type; }
    void setVisited(bool visited) { visited_ = visited; }
    void setCost(int cost) { cost_ = cost; }
    void setHeuristic(int heuristic) { heuristic_ = heuristic; }
    void reset();
    
    // Check if cell is traversable
    bool isTraversable() const;
    
private:
    int row_;
    int col_;
    CellType type_;
    bool visited_;
    int cost_;          // Cost to reach this cell
    int heuristic_;     // Heuristic value (for BestFS)
};

#endif // CELL_H

