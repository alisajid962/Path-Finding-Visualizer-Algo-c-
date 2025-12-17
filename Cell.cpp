#include "Cell.h"

Cell::Cell() : row_(0), col_(0), type_(CellType::EMPTY), 
               visited_(false), cost_(0), heuristic_(0) {}

Cell::Cell(int row, int col) : row_(row), col_(col), 
                                type_(CellType::EMPTY), 
                                visited_(false), cost_(0), heuristic_(0) {}

void Cell::reset() {
    if (type_ != CellType::START && type_ != CellType::GOAL && 
        type_ != CellType::OBSTACLE) {
        type_ = CellType::EMPTY;
    }
    visited_ = false;
    cost_ = 0;
    heuristic_ = 0;
}

bool Cell::isTraversable() const {
    return type_ != CellType::OBSTACLE;
}

