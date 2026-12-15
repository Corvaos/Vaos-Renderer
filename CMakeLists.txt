#
#   When working on development for VaosRenderer, it utilizes a check
#   to determine if it should built a binary or library, with library
#   as the default. To switch to binary for testing, add in the
#   following to your CMake arguments during compilation:
#   -DVAOS_RENDERER_BUILD_TESTS=ON
#
cmake_minimum_required(VERSION 4.4)
set(CMAKE_CXX_STANDARD 20)
project("VaosRenderer" LANGUAGES CXX)

option(VAOS_RENDERER_BUILD_TESTS "Build test executable for VaosRenderer" ON)

add_library(VaosRenderer INTERFACE)
add_library(VaosRenderer::VaosRenderer ALIAS VaosRenderer)

target_sources(VaosRenderer INTERFACE
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            # -------------- WINDOW --------------

            include/vaos/renderer/Window.h

            include/vaos/renderer/Camera.h

            # -------------- OBJECTS --------------

            include/vaos/renderer/Mesh/Mesh.h
            include/vaos/renderer/Mesh/MeshFactory.h

            include/vaos/renderer/Shader.h
            include/vaos/renderer/Material.h

            include/vaos/renderer/RenderObject.h

            # -------------- SETUP --------------
            include/vaos/renderer/GLFWContext.h
)

find_package(glad CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

include(FetchContent)

FetchContent_Declare(
        VaosNumerics
        GIT_REPOSITORY https://github.com/Corvaos/Vaos-Numerics.git
        GIT_TAG v0.2.3
)

FetchContent_MakeAvailable(VaosNumerics)

target_link_libraries(VaosRenderer INTERFACE
        glfw
        glad::glad
        VaosNumerics::VaosNumerics
)

target_include_directories(VaosRenderer INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# -------------------------
#    OPTIONAL TEST BINARY
# -------------------------
if(VAOS_RENDERER_BUILD_TESTS)
    add_executable(VaosRendererTest examples/main.cpp)
    target_link_libraries(VaosRendererTest PRIVATE VaosRenderer)
endif()
