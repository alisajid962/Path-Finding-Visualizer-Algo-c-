cmake_minimum_required(VERSION 3.10)
project(PathfindingVisualizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

# Source files
set(SOURCES
    main.cpp
    Cell.cpp
    Grid.cpp
    Node.h
    Pathfinder.cpp
    BFS.cpp
    DFS.cpp
    UCS.cpp
    BestFS.cpp
    Visualizer.cpp
)

# Header files
set(HEADERS
    Cell.h
    Grid.h
    Node.h
    Pathfinder.h
    BFS.h
    DFS.h
    UCS.h
    BestFS.h
    Visualizer.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link SFML libraries
target_link_libraries(${PROJECT_NAME} 
    sfml-system 
    sfml-window 
    sfml-graphics
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE .)

# Copy SFML DLLs to output directory (Windows)
if(WIN32 AND EXISTS "${CMAKE_SOURCE_DIR}/SFML-2.5.1/bin")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/SFML-2.5.1/bin/sfml-system-2.dll"
        "${CMAKE_SOURCE_DIR}/SFML-2.5.1/bin/sfml-window-2.dll"
        "${CMAKE_SOURCE_DIR}/SFML-2.5.1/bin/sfml-graphics-2.dll"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    )
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()

