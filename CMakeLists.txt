cmake_minimum_required(VERSION 3.16)
project(AmusementPark LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GLFW: build only the library, skip docs, tests and examples
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(external/glfw)

# GLAD: loads OpenGL 3.3 functions at runtime
add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

add_executable(amusement_park
        src/main.cpp
        src/graphics/shader.cpp
        src/graphics/mesh.cpp
        src/graphics/camera.cpp
        src/input/camera_input.cpp
        src/scene/carousel.cpp
        src/scene/ground.cpp
        src/graphics/texture.cpp
        src/graphics/stb_image.cpp
        src/graphics/tiny_obj_loader.cpp
        src/input/light_input.cpp
        src/scene/lighting.cpp
        src/scene/spotlights.cpp
        src/scene/fence.cpp
        src/scene/benches.cpp
        src/scene/street_lamps.cpp)

# GLM and stb are header-only, so we only add their include paths
target_include_directories(amusement_park PRIVATE src external/glm external/stb external/tinyobjloader)
target_link_libraries(amusement_park PRIVATE glfw glad ${CMAKE_DL_LIBS})

target_compile_definitions(amusement_park PRIVATE
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")