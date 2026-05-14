cmake_minimum_required(VERSION 3.25)

project(not-for-you-file-converter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------------------------------
# Dependencies (via vcpkg)
# --------------------------------------------------------------------------
find_package(WebP CONFIG REQUIRED)
find_package(Stb REQUIRED)

# --------------------------------------------------------------------------
# Sources
# --------------------------------------------------------------------------
add_executable(not-for-you-file-converter
    src/main.cpp
    src/ui.cpp
    src/filesystem.cpp
    src/converter.cpp
)

# --------------------------------------------------------------------------
# Include paths
# --------------------------------------------------------------------------
target_include_directories(not-for-you-file-converter
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${Stb_INCLUDE_DIR}
)

# --------------------------------------------------------------------------
# Link libraries
# --------------------------------------------------------------------------
target_link_libraries(not-for-you-file-converter
    PRIVATE
        WebP::webp
        shlwapi
        ole32
)

# --------------------------------------------------------------------------
# Compiler warnings (MSVC)
# --------------------------------------------------------------------------
target_compile_options(not-for-you-file-converter PRIVATE
    /W4
    /WX
    /utf-8
    /permissive-
)

# --------------------------------------------------------------------------
# Suppress specific MSVC warnings that fire inside vcpkg headers
# --------------------------------------------------------------------------
target_compile_options(not-for-you-file-converter PRIVATE
    /wd4996
)