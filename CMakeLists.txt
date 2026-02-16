cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "Vcpkg toolchain file")
endif()

project(mipmaps LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# sources
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/main.cpp
    src/utils/*.cpp
)
file (GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    src/headers/*.h
)
add_executable(mipmaps ${SOURCES} ${HEADERS})

# headers location
target_include_directories(mipmaps PRIVATE ${CMAKE_SOURCE_DIR}/src/headers)

# Find packages with correct names
find_package(GLEW REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

# Stb include directory
if (DEFINED Stb_INCLUDE_DIR)
    target_include_directories(mipmaps PRIVATE ${Stb_INCLUDE_DIR})
endif()

# Link libraries with correct target names
target_link_libraries(mipmaps PRIVATE
        glfw
        OpenGL::GL
        GLEW::GLEW
        glm::glm
        assimp::assimp
        imgui::imgui
)

# copy runtime assets (shaders, models) next to the exe
add_custom_command(TARGET mipmaps POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:mipmaps
    >/shaders
)

# Copy shader assets
add_custom_command(TARGET mipmaps POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/src/shaders
        $<TARGET_FILE_DIR:mipmaps
    >/shaders
)

# Copy fonts
add_custom_command(TARGET mipmaps POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/src/assets/fonts
    $<TARGET_FILE_DIR:mipmaps>/assets/fonts
)

# Copy cubemap assets
add_custom_command(TARGET mipmaps POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/src/assets/cubemaps
    $<TARGET_FILE_DIR:mipmaps>/assets/cubemaps
)
