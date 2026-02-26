cmake_minimum_required(VERSION 3.16)
project(snake_game LANGUAGES CXX)

# Use modern C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -----------------------------------------------------------------------------
# 🧩 Find SFML (works on both Linux and Windows)
# -----------------------------------------------------------------------------
find_package(SFML 3.0.2 COMPONENTS Graphics Audio Window System REQUIRED)

include_directories(${PROJECT_SOURCE_DIR}/include)

# -----------------------------------------------------------------------------
# 📂 Source files
# -----------------------------------------------------------------------------
add_executable(snake_game
    src/Snake.cpp
    src/World.cpp
    src/Game.cpp
    src/Window.cpp
    src/main.cpp
    src/Textbox.cpp
    # Add any other .cpp files you create here
)

# -----------------------------------------------------------------------------
# 🔗 Link SFML libraries
# -----------------------------------------------------------------------------
target_link_libraries(snake_game PRIVATE
    SFML::Graphics
    SFML::Audio
    SFML::Window
    SFML::System
)

# -----------------------------------------------------------------------------
# 📦 Optional: Set output directory (keeps binary in /bin folder)
# -----------------------------------------------------------------------------
set_target_properties(snake_game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)