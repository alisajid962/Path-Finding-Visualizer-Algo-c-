#include "Grid.h"
#include <algorithm>

Grid::Grid(int rows, int cols) 
    : rows_(rows), cols_(cols), hasStart_(false), hasGoal_(false) {
    cells_.resize(rows_);
    for (int i = 0; i < rows_; ++i) {
        cells_[i].resize(cols_);
        for (int j = 0; j < cols_; ++j) {
            cells_[i][j] = Cell(i, j);
        }
    }
    start_ = {-1, -1};
    goal_ = {-1, -1};
}

Cell& Grid::getCell(int row, int col) {
    return cells_[row][col];
}

const Cell& Grid::getCell(int row, int col) const {
    return cells_[row][col];
}

void Grid::setStart(int row, int col) {
    if (!isValid(row, col)) return;
    
    // Clear previous start
    if (hasStart_) {
        cells_[start_.first][start_.second].setType(CellType::EMPTY);
    }
    
    // Set new start
    cells_[row][col].setType(CellType::START);
    start_ = {row, col};
    hasStart_ = true;
}

void Grid::setGoal(int row, int col) {
    if (!isValid(row, col)) return;
    
    // Clear previous goal
    if (hasGoal_) {
        cells_[goal_.first][goal_.second].setType(CellType::EMPTY);
    }
    
    // Set new goal
    cells_[row][col].setType(CellType::GOAL);
    goal_ = {row, col};
    hasGoal_ = true;
}

void Grid::setObstacle(int row, int col, bool isObstacle) {
    if (!isValid(row, col)) return;
    
    if (isObstacle) {
        // Don't place obstacle on start or goal
        if (isStart(row, col) || isGoal(row, col)) return;
        cells_[row][col].setType(CellType::OBSTACLE);
    } else {
        if (cells_[row][col].getType() == CellType::OBSTACLE) {
            cells_[row][col].setType(CellType::EMPTY);
        }
    }
}

bool Grid::isValid(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

bool Grid::isStart(int row, int col) const {
    return hasStart_ && start_.first == row && start_.second == col;
}

bool Grid::isGoal(int row, int col) const {
    return hasGoal_ && goal_.first == row && goal_.second == col;
}

void Grid::reset() {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            cells_[i][j].reset();
        }
    }
    
    // Restore start and goal
    if (hasStart_) {
        cells_[start_.first][start_.second].setType(CellType::START);
    }
    if (hasGoal_) {
        cells_[goal_.first][goal_.second].setType(CellType::GOAL);
    }
}

void Grid::clearAll() {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            cells_[i][j].setType(CellType::EMPTY);
            cells_[i][j].setVisited(false);
        }
    }
    hasStart_ = false;
    hasGoal_ = false;
    start_ = {-1, -1};
    goal_ = {-1, -1};
}

void Grid::clearObstacles() {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (cells_[i][j].getType() == CellType::OBSTACLE) {
                cells_[i][j].setType(CellType::EMPTY);
            }
        }
    }
}

void Grid::clearStart() {
    if (hasStart_) {
        cells_[start_.first][start_.second].setType(CellType::EMPTY);
        hasStart_ = false;
        start_ = {-1, -1};
    }
}

void Grid::clearGoal() {
    if (hasGoal_) {
        cells_[goal_.first][goal_.second].setType(CellType::EMPTY);
        hasGoal_ = false;
        goal_ = {-1, -1};
    }
}

std::vector<std::pair<int, int>> Grid::getNeighbors(int row, int col) const {
    std::vector<std::pair<int, int>> neighbors;
    
    // 4-directional movement: up, down, left, right
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    for (int i = 0; i < 4; ++i) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        
        if (isValid(newRow, newCol) && 
            cells_[newRow][newCol].isTraversable()) {
            neighbors.push_back({newRow, newCol});
        }
    }
    
    return neighbors;
}

