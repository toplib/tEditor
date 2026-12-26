cmake_minimum_required(VERSION 3.25)

project(tEditor
    VERSION 0.1.0
    DESCRIPTION "tEditor"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE TEDITOR_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.inl"
    "${CMAKE_CURRENT_SOURCE_DIR}/external/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/external/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/external/*.inl"
)

set(TEDITOR_SOURCES
    src/main.cpp
    src/platform/Window.cpp
    src/graphics/Shader.cpp
    src/graphics/ShaderProgram.cpp
    src/gpu/GLRenderDevice.cpp
    src/rendering/mesh/Mesh.cpp
    src/resource/texture/Texture.cpp
    src/graphics/ShaderLibrary.cpp
    src/resource/ResourceManager.cpp
    src/rendering/camera/Camera.cpp
)

add_executable(tEditor ${TEDITOR_SOURCES} ${TEDITOR_HEADERS})

target_include_directories(tEditor PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/src"
  "${CMAKE_CURRENT_SOURCE_DIR}/external"
)

target_compile_definitions(tEditor PRIVATE GLFW_INCLUDE_NONE)

if (MSVC)
  target_compile_options(tEditor PRIVATE /W4 /permissive-)
else()
  target_compile_options(tEditor PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

include(FetchContent)

find_package(glm 1.0.3 QUIET)
if (NOT TARGET glm)
  message(STATUS "System GLM not found, downloading GLM 1.0.3")

  FetchContent_Declare(glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.3
        GIT_SHALLOW    TRUE
    )
  FetchContent_MakeAvailable(glm)
endif()

find_package(glfw 3.3 QUIET)
if (NOT TARGET glfw)
  message(STATUS "System GLFW not found, downloading GLFW 3.5.1")
  set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

  FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.5.1
        GIT_SHALLOW    TRUE
    )
  FetchContent_MakeAvailable(glfw)
endif()

add_library(glad_gl_core STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/gl.c"
)

target_include_directories(glad_gl_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include"
)

set_target_properties(glad_gl_core PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
)

find_package(spdlog 1.12 CONFIG QUIET)
if (NOT TARGET spdlog::spdlog)
  message(STATUS "System spdlog not found, downloading spdlog 1.17.0")
  set(SPDLOG_BUILD_EXAMPLE    OFF CACHE BOOL "" FORCE)
  set(SPDLOG_BUILD_EXAMPLE_HO OFF CACHE BOOL "" FORCE)
  set(SPDLOG_BUILD_TESTS      OFF CACHE BOOL "" FORCE)
  set(SPDLOG_BUILD_TESTS_HO   OFF CACHE BOOL "" FORCE)
  set(SPDLOG_BUILD_BENCH      OFF CACHE BOOL "" FORCE)
  set(SPDLOG_BUILD_SHARED     OFF CACHE BOOL "" FORCE)
  set(SPDLOG_INSTALL          OFF CACHE BOOL "" FORCE)

  FetchContent_Declare(spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG        v1.17.0
        GIT_SHALLOW    TRUE
    )
  FetchContent_MakeAvailable(spdlog)
endif()

FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.93.1
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
add_library(imgui::imgui ALIAS imgui)

target_include_directories(imgui PUBLIC
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
)
target_compile_features(imgui PUBLIC cxx_std_11)

find_package(OpenGL REQUIRED)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

find_package(OpenAL REQUIRED)

target_link_libraries(tEditor PRIVATE
    glfw
    glad_gl_core
    imgui::imgui
    spdlog::spdlog
    OpenAL::OpenAL
    glm
)
