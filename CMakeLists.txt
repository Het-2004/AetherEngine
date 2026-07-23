cmake_minimum_required(VERSION 3.20)

project(AetherEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Disable GLFW examples/tests/docs
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Third-party libraries
add_subdirectory(ThirdParty/glfw)
add_subdirectory(ThirdParty/glad)

# Engine
add_subdirectory(Engine)

# Sandbox
add_subdirectory(Sandbox)

