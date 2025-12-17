#include "Visualizer.h"
#include <iostream>


int main() {
    try {
        Visualizer visualizer(30, 40, 1200, 800);
        
        std::cout << "Pathfinding Algorithm Visualizer" << std::endl;
        std::cout << "=================================" << std::endl;
        std::cout << "Controls:" << std::endl;
        std::cout << "  1-4: Select Algorithm (BFS, DFS, UCS, BestFS)" << std::endl;
        std::cout << "  R: Run Algorithm" << std::endl;
        std::cout << "  C: Clear/Reset Grid" << std::endl;
        std::cout << "  S: Set Start Position" << std::endl;
        std::cout << "  G: Set Goal Position" << std::endl;
        std::cout << "  O: Place Obstacles Mode" << std::endl;
        std::cout << "  Up/Down: Adjust Visualization Speed" << std::endl;
        std::cout << std::endl;
        std::cout << "Starting visualizer..." << std::endl;
        
       
        visualizer.run();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}


// .\build\Debug\PathfindingVisualizer.exe