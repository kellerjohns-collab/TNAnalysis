# CMakeLists.txt for ttHccAnalysis
cmake_minimum_required(VERSION 3.11 FATAL_ERROR)

# Add additional CMake macros and definitions
set(CMAKE_MODULE_PATH
    ${CMAKE_CURRENT_SOURCE_DIR}/modules/TNAnalysis/cmake
)

# Set project
project(ttHccAnalysis LANGUAGES CXX)

# Add analysis config
set(ANALYSIS_CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/analysis)
# Set ROOT version
set(ROOT_VERSION_DEFAULT 6.36.02)

# Setup TNAnalysis
add_subdirectory(modules/TNAnalysis TNAnalysis)
add_subdirectory(tests)

# Enable tests
enable_testing()
