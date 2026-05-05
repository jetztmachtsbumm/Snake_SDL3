cmake_minimum_required(VERSION 3.20)

find_package(SDL3 REQUIRED)

add_executable (Snake "src/main.cpp" "src/main.h" "src/Game/Game.h" "src/Game/Game.cpp" "src/RenderColor/RenderColor.h" "src/Snake/SnakePart.h" "src/GameObject/GameObject.h" "src/GameObject/GameObject.cpp" "src/Snake/SnakePart.cpp"  "src/GameObject/Position.h" "src/Direction/Direction.h" "src/Snake/SnakeHead.h" "src/Snake/SnakeHead.cpp" "src/Food/Food.h" "src/Food/Food.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Snake PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(Snake PRIVATE SDL3::SDL3)
