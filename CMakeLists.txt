cmake_minimum_required(VERSION 3.10)
project(FileExplorer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Prevent glfw building examples/tests by default
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# Add subdirs
add_subdirectory(extern/glfw)
#add_subdirectory(extern/glad)   # if you added glad
# Build ImGui as a library
add_library(imgui
    extern/imgui/imgui.cpp
    extern/imgui/imgui_demo.cpp
    extern/imgui/imgui_draw.cpp
    extern/imgui/imgui_tables.cpp
    extern/imgui/imgui_widgets.cpp
    extern/imgui/backends/imgui_impl_glfw.cpp
    extern/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    extern/imgui
    extern/imgui/backends
)
# If using glad as loader tell ImGui backend which loader:
#target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_LOADER_GLAD)
#target_link_libraries(imgui PUBLIC glad)  # if using glad

find_package(OpenGL REQUIRED)
target_link_libraries(imgui PUBLIC glfw ${OPENGL_gl_LIBRARY})

# Your app
add_executable(FileExplorer FileExplorer.cpp)
target_link_libraries(FileExplorer PRIVATE imgui glfw ${OPENGL_gl_LIBRARY})
target_include_directories(FileExplorer PRIVATE extern/imgui)