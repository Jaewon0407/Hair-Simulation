cmake_minimum_required(VERSION 3.20)
project(HairSimulation LANGUAGES C CXX)   # C is needed for glad's gl.c

# ---- Compiler settings -------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)             # use -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)     # writes compile_commands.json for clangd

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# ---- Third-party libraries ---------------------------------------------------
find_package(glfw3 3.3 REQUIRED)          # installed via Homebrew

add_library(glad STATIC extern/glad/src/gl.c)
target_include_directories(glad PUBLIC extern/glad/include)

# ---- Engine modules ----------------------------------------------------------
# Each module is its own library and only sees the headers of modules it links.
# Link downward only:  renderer -> platform,  physics -> core

# Core: math
add_library(core INTERFACE)               # header-only for now
target_include_directories(core INTERFACE core)

# Platform: window, OpenGL context, input
add_library(platform STATIC platform/Window.cpp)
target_include_directories(platform PUBLIC platform)
target_link_libraries(platform PRIVATE glfw glad)
target_compile_options(platform PRIVATE -Wall -Wextra -Wpedantic)

# Physics: hair strands and the solver
add_library(physics STATIC physics/Strand.cpp physics/Solver.cpp)
target_include_directories(physics PUBLIC physics)
target_link_libraries(physics PUBLIC core)
target_compile_options(physics PRIVATE -Wall -Wextra -Wpedantic)

# Render: drawing
add_library(renderer STATIC render/Renderer.cpp)
target_include_directories(renderer PUBLIC render)
target_link_libraries(renderer PRIVATE platform glad)
target_compile_options(renderer PRIVATE -Wall -Wextra -Wpedantic)

# ---- Your program ------------------------------------------------------------
add_executable(hair_sim main.cpp)
target_link_libraries(hair_sim PRIVATE platform physics renderer)
target_compile_options(hair_sim PRIVATE -Wall -Wextra -Wpedantic)
