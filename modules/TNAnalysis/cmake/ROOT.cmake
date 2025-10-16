# Define the ROOT version
if (NOT DEFINED ROOT_VERSION_DEFAULT)
    set(ROOT_VERSION_DEFAULT 6.36.02)
endif()
set(ROOT_VERSION ${ROOT_VERSION_DEFAULT} CACHE STRING "ROOT version required")
message(STATUS "Building with ROOT version ${ROOT_VERSION}")
if(NOT ${ROOT_VERSION_DEFAULT} STREQUAL ${ROOT_VERSION})
    message(WARNING "You are using non-default version of ROOT. Batch submission might fail!")
endif()

# Parse the grid version
string(REPLACE "." ";" ROOT_VERSION_LIST ${ROOT_VERSION})
list(GET ROOT_VERSION_LIST 0 ROOT_VERSION_MAJOR)
list(GET ROOT_VERSION_LIST 1 ROOT_VERSION_MINOR)
list(GET ROOT_VERSION_LIST 2 ROOT_VERSION_PATCH)
set(ROOT_VERSION_GRID "${ROOT_VERSION_MAJOR}.${ROOT_VERSION_MINOR}/${ROOT_VERSION_PATCH}")

# Set ROOT path and try to autodetect it from ENV
set(ROOTSYS $ENV{ROOTSYS} CACHE STRING "ROOT path")

# You need to tell CMake where to find the ROOT installation. This can be done in a number of ways:
#   - ROOT built with classic configure/make use the provided $ROOTSYS/etc/cmake/FindROOT.cmake
#   - ROOT built with CMake. Add in CMAKE_PREFIX_PATH the installation prefix for ROOT
list(APPEND CMAKE_PREFIX_PATH ${ROOTSYS})

#---Locate the ROOT package and defines a number of variables (e.g. ROOT_INCLUDE_DIRS)
find_package(ROOT ${ROOT_VERSION} EXACT REQUIRED
             COMPONENTS Core Gpad Hist Tree Unfold)
