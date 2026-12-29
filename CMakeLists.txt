cmake_minimum_required(VERSION 3.16)
project(Gradient-Descendent)
set(CMAKE_CXX_STANDARD 11)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

include_directories(include)
include_directories(extern/include)
add_library(${PROJECT_NAME} SHARED
    src/Function.cpp
    src/Functions.cpp
    src/GradientDescent.cpp
    src/Point.cpp
    src/RectangularInterval.cpp
    src/Vector2D.cpp
)
target_link_libraries(Gradient-Descendent PRIVATE glfw OpenGL::GL)
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION lib
    INCLUDES DESTINATION include
)

add_executable(main src/main.cpp)
target_link_libraries(main ${PROJECT_NAME})