cmake_minimum_required(VERSION 3.20)

project(FORM
    VERSION 0.1.0
    DESCRIPTION "Professional 3D Modeling Software"
    LANGUAGES CXX C
)

# ─── C++ Standard ────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Output directories ───────────────────────────────────────────────────────
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ─── Build type ───────────────────────────────────────────────────────────────
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

# ─── Compiler warnings ────────────────────────────────────────────────────────
if(MSVC)
    add_compile_options(/W4 /WX /MP)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wno-unused-parameter)
endif()

# ─── Dependencies ─────────────────────────────────────────────────────────────

# GLFW — window and input
find_package(glfw3 3.3 REQUIRED)

# OpenGL
find_package(OpenGL REQUIRED)

# GLM — math library (header-only)
find_package(glm REQUIRED)

# GLAD — OpenGL function loader (vendored)
add_library(glad STATIC
    vendor/glad/src/glad.c
)
target_include_directories(glad PUBLIC vendor/glad/include)

# Dear ImGui (vendored)
add_library(imgui STATIC
    vendor/imgui/imgui.cpp
    vendor/imgui/imgui_draw.cpp
    vendor/imgui/imgui_tables.cpp
    vendor/imgui/imgui_widgets.cpp
    vendor/imgui/backends/imgui_impl_glfw.cpp
    vendor/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    vendor/imgui
    vendor/imgui/backends
)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

# ─── FORM sources ─────────────────────────────────────────────────────────────
set(FORM_SOURCES
    src/main.cpp

    # Core
    src/core/Application.cpp
    src/core/Window.cpp
    src/core/InputManager.cpp
    src/core/Timer.cpp

    # Renderer
    src/renderer/Renderer.cpp
    src/renderer/Shader.cpp
    src/renderer/VertexBuffer.cpp
    src/renderer/IndexBuffer.cpp
    src/renderer/VertexArray.cpp
    src/renderer/Grid.cpp
    src/renderer/LineRenderer.cpp

    # Scene
    src/scene/Camera.cpp
    src/scene/Scene.cpp

    # UI
    src/ui/UILayer.cpp
    src/ui/Viewport.cpp
    src/ui/Panels.cpp
)

add_executable(FORM ${FORM_SOURCES})

target_include_directories(FORM PRIVATE
    include
    vendor/glad/include
    vendor/imgui
    vendor/imgui/backends
)

target_link_libraries(FORM PRIVATE
    glad
    imgui
    glfw
    OpenGL::GL
    glm::glm
)

# ─── Copy shaders to build dir ────────────────────────────────────────────────
add_custom_command(TARGET FORM POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders
    COMMENT "Copying shaders..."
)

# ─── Platform specifics ───────────────────────────────────────────────────────
if(UNIX AND NOT APPLE)
    target_link_libraries(FORM PRIVATE dl pthread)
endif()

message(STATUS "FORM ${PROJECT_VERSION} — Build type: ${CMAKE_BUILD_TYPE}")
