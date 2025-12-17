#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "Grid.h"
#include "Pathfinder.h"
#include "BFS.h"
#include "DFS.h"
#include "UCS.h"
#include "BestFS.h"

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Enumeration of available pathfinding algorithms
 */
enum class Algorithm {
    BFS,
    DFS,
    UCS,
    BESTFS
};

/**
 * @brief Enumeration of user interaction modes
 */
enum class InteractionMode {
    SELECT_START,
    SELECT_GOAL,
    PLACE_OBSTACLES,
    NONE
};

/**
 * @brief Simple button structure for UI
 */
struct Button {
    int x, y;              // Position
    int width, height;     // Size
    std::string text;      // Button label
    bool selected;         // Whether button is selected/highlighted
    
    Button(int x, int y, int w, int h, const std::string& txt)
        : x(x), y(y), width(w), height(h), text(txt), selected(false) {}
    
    /**
     * @brief Check if point (px, py) is inside button bounds
     */
    bool contains(int px, int py) const {
        return px >= x && px <= x + width && py >= y && py <= y + height;
    }
};

/**
 * @brief Main GUI controller for pathfinding visualization
 * Handles rendering, user interaction, and algorithm execution.
 */
class Visualizer {
public:
    Visualizer(int gridRows = 30, int gridCols = 40,
               int windowWidth = 1200, int windowHeight = 800);
    ~Visualizer();

    /**
     * @brief Main application loop.
     */
    void run();

private:
    // Window and grid
    sf::RenderWindow window_;
    Grid             grid_;
    int              cellSize_;
    int              gridOffsetX_;
    int              gridOffsetY_;

    // Algorithm management
    Algorithm                     currentAlgorithm_;
    std::unique_ptr<Pathfinder>  pathfinder_;
    std::vector<std::pair<int,int>> currentPath_;
    bool                          isRunning_;
    bool                          pathFound_;

    // User interaction
    InteractionMode interactionMode_;
    bool            mousePressed_;

    // Visualization
    int visualizationDelay_;              // milliseconds between visited steps
    int currentVisualizationIndex_;

    // UI elements
    sf::Font              font_;
    bool                  fontLoaded_;
    std::vector<std::string> algorithmNames_;
    
    // Buttons
    std::vector<Button>   algorithmButtons_;  // BFS, DFS, UCS, BestFS
    std::vector<Button>   resetButtons_;       // Reset Obstacles, Start, Goal, All

    // Initialization
    void initialize();
    void initializeButtons();

    // Event handling
    void handleEvents();
    void handleMouseClick(int x, int y);
    void handleKeyPress(sf::Keyboard::Key key);

    // Rendering
    void render();
    void renderGrid();
    void renderUI();
    void renderCell(int row, int col, CellType type);
    sf::Color getColorForCellType(CellType type) const;

    // Algorithm execution
    void selectAlgorithm(Algorithm algo);
    void runAlgorithm();
    void resetGrid();
    void clearPath();

    // Helper functions
    std::pair<int,int> screenToGrid(int x, int y) const;
    bool               isPointInGrid(int x, int y) const;
    std::string        getAlgorithmName(Algorithm algo) const;
};

#endif // VISUALIZER_H


