#include "Visualizer.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>

Visualizer::Visualizer(int gridRows, int gridCols, int windowWidth, int windowHeight)
    : window_(sf::VideoMode(windowWidth, windowHeight), "Pathfinding Algorithm Visualizer"),
      grid_(gridRows, gridCols),
      cellSize_(20),
      gridOffsetX_(50),
      gridOffsetY_(50),
      currentAlgorithm_(Algorithm::BFS),
      isRunning_(false),
      pathFound_(false),
      interactionMode_(InteractionMode::SELECT_START),
      mousePressed_(false),
      visualizationDelay_(10),
      currentVisualizationIndex_(0),
      fontLoaded_(false) {
    
    algorithmNames_ = {"BFS", "DFS", "UCS", "BestFS"};
    
    // Try to load font (optional, will use default if not available)
    fontLoaded_ = font_.loadFromFile("arial.ttf");
    if (!fontLoaded_) {
        // Try alternative font paths
        fontLoaded_ = font_.loadFromFile("C:/Windows/Fonts/arial.ttf");
    }
    
    initialize();
}

Visualizer::~Visualizer() = default;

void Visualizer::initialize() {
    window_.setFramerateLimit(60);
    selectAlgorithm(Algorithm::BFS);
    initializeButtons();
}

void Visualizer::initializeButtons() {
    // Calculate UI panel position - moved far away from grid
    int uiX = gridOffsetX_ + grid_.getCols() * cellSize_ + 80;  // Increased to 80 to match renderUI
    int uiY = gridOffsetY_ + 40;  // Start below title
    
    int buttonWidth = 120;
    int algorithmButtonHeight = 45;  // Increased height for algorithm buttons
    int resetButtonHeight = 35;     // Keep reset buttons at original height
    int buttonSpacing = 25;  // Maximum spacing between buttons (increased from 12)
    int startX = uiX;
    
    // Initialize algorithm selection buttons (side by side, 2x2 grid)
    // Position buttons below "Select Algorithm:" label (title + label + spacing)
    algorithmButtons_.clear();
    int currentX = startX;
    int currentY = uiY + 30 + 35;  // Title (30px) + "Select Algorithm:" label + spacing (35px)
    
    // First row: BFS and DFS
    algorithmButtons_.push_back(Button(currentX, currentY, buttonWidth, algorithmButtonHeight, "BFS"));
    currentX += buttonWidth + buttonSpacing;
    algorithmButtons_.push_back(Button(currentX, currentY, buttonWidth, algorithmButtonHeight, "DFS"));
    
    // Second row: UCS and BestFS
    currentX = startX;
    currentY += algorithmButtonHeight + buttonSpacing;  // Maximum spacing between rows
    algorithmButtons_.push_back(Button(currentX, currentY, buttonWidth, algorithmButtonHeight, "UCS"));
    currentX += buttonWidth + buttonSpacing;
    algorithmButtons_.push_back(Button(currentX, currentY, buttonWidth, algorithmButtonHeight, "BestFS"));
    
    // Mark BFS as selected initially
    algorithmButtons_[0].selected = true;
    
    // Initialize reset buttons (side by side, 2x2 grid)
    // Position buttons below "Reset Options:" label
    currentX = startX;
    // Calculate position: after algorithm buttons + section spacing + "Reset Options:" label + spacing
    currentY += algorithmButtonHeight + buttonSpacing + 40 + 35;  // Section spacing (40) + label spacing (35)
    
    resetButtons_.clear();
    // First row: Reset Obstacles and Reset Start
    resetButtons_.push_back(Button(currentX, currentY, buttonWidth, resetButtonHeight, "Reset Obstacles"));
    currentX += buttonWidth + buttonSpacing;
    resetButtons_.push_back(Button(currentX, currentY, buttonWidth, resetButtonHeight, "Reset Start"));
    
    // Second row: Reset Goal and Reset All
    currentX = startX;
    currentY += resetButtonHeight + buttonSpacing;  
    resetButtons_.push_back(Button(currentX, currentY, buttonWidth, resetButtonHeight, "Reset Goal"));
    currentX += buttonWidth + buttonSpacing;
    resetButtons_.push_back(Button(currentX, currentY, buttonWidth, resetButtonHeight, "Reset All"));
}

void Visualizer::run() {
    while (window_.isOpen()) {
        handleEvents();
        render();
    }
}

void Visualizer::handleEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }
        else if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                handleMouseClick(event.mouseButton.x, event.mouseButton.y);
                mousePressed_ = true;
            }
        }
        else if (event.type == sf::Event::MouseButtonReleased) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                mousePressed_ = false;
            }
        }
        else if (event.type == sf::Event::MouseMoved && mousePressed_) {
            if (interactionMode_ == InteractionMode::PLACE_OBSTACLES) {
                handleMouseClick(event.mouseMove.x, event.mouseMove.y);
            }
        }
        else if (event.type == sf::Event::KeyPressed) {
            handleKeyPress(event.key.code);
        }
    }
}

void Visualizer::handleMouseClick(int x, int y) {
    if (isRunning_) {
        return; 
    }
    
    // Check algorithm selection buttons first
    for (size_t i = 0; i < algorithmButtons_.size(); ++i) {
        if (algorithmButtons_[i].contains(x, y)) {
       
            for (auto& btn : algorithmButtons_) {
                btn.selected = false;
            }
            // Select clicked button
            algorithmButtons_[i].selected = true;
            
            // Select corresponding algorithm
            switch (i) {
                case 0: selectAlgorithm(Algorithm::BFS); break;
                case 1: selectAlgorithm(Algorithm::DFS); break;
                case 2: selectAlgorithm(Algorithm::UCS); break;
                case 3: selectAlgorithm(Algorithm::BESTFS); break;
            }
            return;
        }
    }
    
    // Check reset buttons
    for (size_t i = 0; i < resetButtons_.size(); ++i) {
        if (resetButtons_[i].contains(x, y)) {
            switch (i) {
                case 0: // Reset Obstacles
                    grid_.clearObstacles();
                    break;
                case 1: // Reset Start
                    grid_.clearStart();
                    break;
                case 2: // Reset Goal
                    grid_.clearGoal();
                    break;
                case 3: // Reset All
                    grid_.clearAll();
                    interactionMode_ = InteractionMode::SELECT_START;
                    clearPath();
                    break;
            }
            return;
        }
    }
    
    // If no button clicked, handle grid interaction
    if (!isPointInGrid(x, y)) {
        return;
    }
    
    auto gridPos = screenToGrid(x, y);
    int row = gridPos.first;
    int col = gridPos.second;
    
    switch (interactionMode_) {
        case InteractionMode::SELECT_START:
            grid_.setStart(row, col);
            interactionMode_ = InteractionMode::SELECT_GOAL;
            break;
            
        case InteractionMode::SELECT_GOAL:
            grid_.setGoal(row, col);
            interactionMode_ = InteractionMode::PLACE_OBSTACLES;
            break;
            
        case InteractionMode::PLACE_OBSTACLES:
            // Toggle obstacle
            if (!grid_.isStart(row, col) && !grid_.isGoal(row, col)) {
                bool isObstacle = grid_.getCell(row, col).getType() == CellType::OBSTACLE;
                grid_.setObstacle(row, col, !isObstacle);
            }
            break;
            
        case InteractionMode::NONE:
            break;
    }
}

void Visualizer::handleKeyPress(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Num1:
            selectAlgorithm(Algorithm::BFS);
            break;
        case sf::Keyboard::Num2:
            selectAlgorithm(Algorithm::DFS);
            break;
        case sf::Keyboard::Num3:
            selectAlgorithm(Algorithm::UCS);
            break;
        case sf::Keyboard::Num4:
            selectAlgorithm(Algorithm::BESTFS);
            break;
        case sf::Keyboard::R:
            runAlgorithm();
            break;
        case sf::Keyboard::C:
            resetGrid();
            break;
        case sf::Keyboard::S:
            interactionMode_ = InteractionMode::SELECT_START;
            break;
        case sf::Keyboard::G:
            interactionMode_ = InteractionMode::SELECT_GOAL;
            break;
        case sf::Keyboard::O:
            interactionMode_ = InteractionMode::PLACE_OBSTACLES;
            break;
        case sf::Keyboard::Up:
            visualizationDelay_ = std::max(1, visualizationDelay_ - 5);
            break;
        case sf::Keyboard::Down:
            visualizationDelay_ = std::min(100, visualizationDelay_ + 5);
            break;
        default:
            break;
    }
}

void Visualizer::render() {
    window_.clear(sf::Color(30, 30, 30)); // Dark gray background
    
    renderGrid();
    renderUI();
    
    window_.display();
}

void Visualizer::renderGrid() {
    for (int i = 0; i < grid_.getRows(); ++i) {
        for (int j = 0; j < grid_.getCols(); ++j) {
            CellType type = grid_.getCell(i, j).getType();
            renderCell(i, j, type);
        }
    }
    
    // Render path if found
    if (pathFound_ && !currentPath_.empty()) {
        for (size_t i = 0; i < currentPath_.size(); ++i) {
            int row = currentPath_[i].first;
            int col = currentPath_[i].second;
            
            // Don't override start and goal colors
            if (!grid_.isStart(row, col) && !grid_.isGoal(row, col)) {
                renderCell(row, col, CellType::PATH);
            }
        }
    }
}

void Visualizer::renderCell(int row, int col, CellType type) {
    sf::RectangleShape cell(sf::Vector2f(static_cast<float>(cellSize_ - 1), static_cast<float>(cellSize_ - 1)));
    cell.setPosition(
        static_cast<float>(gridOffsetX_ + col * cellSize_),
        static_cast<float>(gridOffsetY_ + row * cellSize_)
    );
    cell.setFillColor(getColorForCellType(type));
    cell.setOutlineColor(sf::Color(50, 50, 50));
    cell.setOutlineThickness(1);
    
    window_.draw(cell);
}

sf::Color Visualizer::getColorForCellType(CellType type) const {
    switch (type) {
        case CellType::EMPTY:
            return sf::Color(255, 255, 255); // White
        case CellType::OBSTACLE:
            return sf::Color(0, 0, 0); // Black
        case CellType::START:
            return sf::Color(0, 255, 0); // Green
        case CellType::GOAL:
            return sf::Color(255, 0, 0); // Red
        case CellType::VISITED:
            return sf::Color(100, 150, 255); // Light blue
        case CellType::PATH:
            return sf::Color(255, 255, 0); // Yellow
        default:
            return sf::Color(255, 255, 255);
    }
}

void Visualizer::renderUI() {
  
    int uiX = gridOffsetX_ + grid_.getCols() * cellSize_ + 80;  
    int uiY = gridOffsetY_;
    
    if (fontLoaded_) {
        sf::Text text;
        text.setFont(font_);
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::White);
        
        // Render title
        text.setString("PATHFINDING VISUALIZER");
        text.setPosition(static_cast<float>(uiX), static_cast<float>(uiY));
        window_.draw(text);
        uiY += 30;
        
        // Render algorithm selection buttons
        text.setCharacterSize(14);
        text.setString("Select Algorithm:");
        text.setPosition(static_cast<float>(uiX), static_cast<float>(uiY));
        window_.draw(text);
        uiY += 35;  // Increased spacing to prevent overlap with buttons
        
        for (size_t i = 0; i < algorithmButtons_.size(); ++i) {
            const Button& btn = algorithmButtons_[i];
            
            // Draw button background
            sf::RectangleShape buttonRect(sf::Vector2f(static_cast<float>(btn.width), static_cast<float>(btn.height)));
            buttonRect.setPosition(static_cast<float>(btn.x), static_cast<float>(btn.y));
            
            if (btn.selected) {
                buttonRect.setFillColor(sf::Color(100, 150, 255)); // Light blue for selected
            } else {
                buttonRect.setFillColor(sf::Color(60, 60, 60)); // Dark gray for unselected
            }
            buttonRect.setOutlineColor(sf::Color(150, 150, 150));
            buttonRect.setOutlineThickness(2);
            window_.draw(buttonRect);
            
            // Draw button text
            text.setCharacterSize(14);
            text.setString(btn.text);
            text.setFillColor(sf::Color::White);
            // Reset origin first
            text.setOrigin(0, 0);
            // Center text in button (accounting for baseline)
            sf::FloatRect textBounds = text.getLocalBounds();
            text.setOrigin(textBounds.left + textBounds.width / 2.0f, 
                         textBounds.top + textBounds.height / 2.0f);
            text.setPosition(
                static_cast<float>(btn.x + btn.width / 2),
                static_cast<float>(btn.y + btn.height / 2)
            );
            window_.draw(text);
        }
        
        // Render reset buttons section
        uiY += 50;
        text.setCharacterSize(14);
        text.setString("Reset Options:");
        text.setPosition(static_cast<float>(uiX), static_cast<float>(uiY));
        window_.draw(text);
        uiY += 35;  // Increased spacing to prevent overlap with buttons
        
        for (size_t i = 0; i < resetButtons_.size(); ++i) {
            const Button& btn = resetButtons_[i];
            
            // Draw button background
            sf::RectangleShape buttonRect(sf::Vector2f(static_cast<float>(btn.width), static_cast<float>(btn.height)));
            buttonRect.setPosition(static_cast<float>(btn.x), static_cast<float>(btn.y));
            buttonRect.setFillColor(sf::Color(80, 80, 80)); // Dark gray
            buttonRect.setOutlineColor(sf::Color(150, 150, 150));
            buttonRect.setOutlineThickness(2);
            window_.draw(buttonRect);
            
            // Draw button text
            text.setCharacterSize(13);  // Slightly smaller for longer text like "Reset Obstacles"
            text.setString(btn.text);
            text.setFillColor(sf::Color::White);
            // Reset origin first
            text.setOrigin(0, 0);
            // Center text in button (accounting for baseline)
            sf::FloatRect textBounds = text.getLocalBounds();
            text.setOrigin(textBounds.left + textBounds.width / 2.0f, 
                         textBounds.top + textBounds.height / 2.0f);
            text.setPosition(
                static_cast<float>(btn.x + btn.width / 2),
                static_cast<float>(btn.y + btn.height / 2)
            );
            window_.draw(text);
        }
        
        // Render status and controls - positioned well below all buttons
        // Find the bottom of the last reset button
        int lastButtonBottom = 0;
        if (!resetButtons_.empty()) {
            const Button& lastBtn = resetButtons_.back();
            lastButtonBottom = lastBtn.y + lastBtn.height;
        }
        uiY = lastButtonBottom + 60;  // Increased spacing below buttons for controls text
        text.setCharacterSize(14);
        text.setFillColor(sf::Color::White);
        
        std::vector<std::string> instructions = {
            "Controls:",
            "R: Run Algorithm",
            "S: Set Start",
            "G: Set Goal",
            "O: Place Obstacles",
            "Up/Down: Speed",
            "",
            "Status:",
            interactionMode_ == InteractionMode::SELECT_START ? "Select START" :
            interactionMode_ == InteractionMode::SELECT_GOAL ? "Select GOAL" :
            interactionMode_ == InteractionMode::PLACE_OBSTACLES ? "Place OBSTACLES" :
            "Ready",
            "",
            isRunning_ ? "Running..." : (pathFound_ ? "Path Found!" : "Idle"),
            "",
            "Speed: " + std::to_string(visualizationDelay_) + "ms"
        };
        
        for (size_t i = 0; i < instructions.size(); ++i) {
            text.setString(instructions[i]);
            text.setPosition(static_cast<float>(uiX), static_cast<float>(uiY + static_cast<int>(i) * 20));
            window_.draw(text);
        }
    }
}

void Visualizer::selectAlgorithm(Algorithm algo) {
    if (isRunning_) {
        return;
    }
    
    currentAlgorithm_ = algo;
    clearPath();
    
    // Update button selected states
    for (size_t i = 0; i < algorithmButtons_.size(); ++i) {
        algorithmButtons_[i].selected = false;
    }
    
    switch (algo) {
        case Algorithm::BFS:
            pathfinder_ = std::make_unique<BFS>(grid_);
            if (algorithmButtons_.size() > 0) algorithmButtons_[0].selected = true;
            break;
        case Algorithm::DFS:
            pathfinder_ = std::make_unique<DFS>(grid_);
            if (algorithmButtons_.size() > 1) algorithmButtons_[1].selected = true;
            break;
        case Algorithm::UCS:
            pathfinder_ = std::make_unique<UCS>(grid_);
            if (algorithmButtons_.size() > 2) algorithmButtons_[2].selected = true;
            break;
        case Algorithm::BESTFS:
            pathfinder_ = std::make_unique<BestFS>(grid_);
            if (algorithmButtons_.size() > 3) algorithmButtons_[3].selected = true;
            break;
    }
}

void Visualizer::runAlgorithm() {
    if (isRunning_ || !pathfinder_) {
        return;
    }
    
    auto start = grid_.getStart();
    auto goal = grid_.getGoal();
    
    if (start.first == -1 || goal.first == -1) {
        return; // Start or goal not set
    }
    
    isRunning_ = true;
    pathFound_ = false;
    clearPath();
    grid_.reset();
    
    // Visualization callback that allows window updates
    auto callback = [this](int row, int col, CellType type) {
        grid_.getCell(row, col).setType(type);
        
        // Allow window to process events and render
        handleEvents();
        render();
        
        // Small delay for visualization
        if (visualizationDelay_ > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(visualizationDelay_));
        }
    };
    
    // Run algorithm (will call callback for each step)
    currentPath_ = pathfinder_->findPath(callback);
    pathFound_ = !currentPath_.empty();
    isRunning_ = false;
}

void Visualizer::resetGrid() {
    if (isRunning_) {
        return;
    }
    
    grid_.reset();
    clearPath();
    interactionMode_ = InteractionMode::SELECT_START;
}

void Visualizer::clearPath() {
    currentPath_.clear();
    pathFound_ = false;
}

std::pair<int, int> Visualizer::screenToGrid(int x, int y) const {
    int col = (x - gridOffsetX_) / cellSize_;
    int row = (y - gridOffsetY_) / cellSize_;
    return {row, col};
}

bool Visualizer::isPointInGrid(int x, int y) const {
    auto gridPos = screenToGrid(x, y);
    int row = gridPos.first;
    int col = gridPos.second;
    return grid_.isValid(row, col);
}

std::string Visualizer::getAlgorithmName(Algorithm algo) const {
    switch (algo) {
        case Algorithm::BFS:
            return "Breadth First Search";
        case Algorithm::DFS:
            return "Depth First Search";
        case Algorithm::UCS:
            return "Uniform Cost Search";
        case Algorithm::BESTFS:
            return "Best First Search (Greedy)";
        default:
            return "Unknown";
    }
}

