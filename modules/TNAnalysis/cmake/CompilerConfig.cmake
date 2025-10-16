# Use C++20
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
message(STATUS "Using C++ standard: ${CMAKE_CXX_STANDARD}")
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Build configuration
if("${CMAKE_BUILD_TYPE}" STREQUAL "")
    set(CMAKE_BUILD_TYPE "RelWithDebInfo")
endif()
message(STATUS "Using build configuration: ${CMAKE_BUILD_TYPE}")

# ThreadSanitizer
set(CMAKE_CXX_FLAGS_TSAN
    "-fsanitize=thread -g -O1"
    CACHE STRING "Flags used by the C++ compiler during ThreadSanitizer builds."
    FORCE)
# AddressSanitize
set(CMAKE_CXX_FLAGS_ASAN
    "-fsanitize=address -fno-optimize-sibling-calls -fsanitize-address-use-after-scope -fno-omit-frame-pointer -g -O1"
    CACHE STRING "Flags used by the C++ compiler during AddressSanitizer builds."
    FORCE)
set(CMAKE_EXE_LINKER_FLAGS_ASAN "-fsanitize=address -g")
# LeakSanitizer
set(CMAKE_CXX_FLAGS_LSAN
    "-fsanitize=leak -fno-omit-frame-pointer -g -O1"
    CACHE STRING "Flags used by the C++ compiler during LeakSanitizer builds."
    FORCE)
# MemorySanitizer
set(CMAKE_CXX_FLAGS_MSAN
    "-fsanitize=memory -fno-optimize-sibling-calls -fsanitize-memory-track-origins=2 -fno-omit-frame-pointer -g -O2"
    CACHE STRING "Flags used by the C++ compiler during MemorySanitizer builds."
    FORCE)
# UndefinedBehaviour
set(CMAKE_CXX_FLAGS_UBSAN
    "-fsanitize=undefined"
    CACHE STRING "Flags used by the C++ compiler during UndefinedBehaviourSanitizer builds."
    FORCE)

# Various compiler configs
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror -Wno-unknown-pragmas")

# Coverage report
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -coverage")

# Make final release build smaller
if(CMAKE_COMPILER_IS_GNUCXX)
    message(STATUS "Using GCC")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--no-as-needed")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} -s")
endif()

# Set proper install rpath
if(CMAKE_COMPILER_IS_GNUCXX)
    set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
    set(CMAKE_INSTALL_RPATH "\$ORIGIN/../lib")
endif()

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Python
find_package(Python COMPONENTS Interpreter)
message(STATUS "Using python from: ${Python_EXECUTABLE}")
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/python.sh.in
    ${CMAKE_OUTPUT_DIRECTORY}/python.sh
)
install(FILES ${CMAKE_OUTPUT_DIRECTORY}/python.sh
    DESTINATION .
)

# filesystem
find_package(Filesystem REQUIRED COMPONENTS Final)

# clang-tidy
set(CLANG_TIDY OFF CACHE BOOL "Enable clang tidy")
if (CLANG_TIDY)
    find_program(
        CLANG_TIDY_EXE
        NAMES "clang-tidy"
        DOC "Path to clang-tidy executable"
    )
endif()
if(NOT CLANG_TIDY_EXE)
    message(STATUS "clang-tidy disabled or not found")
else()
    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
    set(CLANG_TIDY_COMMAND "${CLANG_TIDY_EXE}" "--header-filter=src/.*")
endif()

# Code coverage
set(COVERAGE OFF CACHE BOOL "Coverage report")
if(COVERAGE)
    message(STATUS "Generating coverage report using 'coverage' target")
    include(CodeCoverage)

    setup_target_for_coverage(coverage ${CMAKE_CTEST_COMMAND} "${CMAKE_BINARY_DIR}/coverage" "-V")
endif()
