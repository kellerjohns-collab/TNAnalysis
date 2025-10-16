# Read version from file
FILE(READ VERSION TNAnalysis_VERSION)
STRING(REGEX REPLACE "\n" "" TNAnalysis_VERSION "${TNAnalysis_VERSION}") # get rid of the newline at the end
MESSAGE(STATUS "Building TNAnalysis ${TNAnalysis_VERSION}")

# Find Git Version Patch
FIND_PROGRAM(GIT git)
IF(GIT AND NOT NO_GIT)
    EXECUTE_PROCESS(
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMAND ${GIT} rev-parse --short HEAD
        OUTPUT_VARIABLE GIT_OUT OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    IF(NOT GIT_OUT STREQUAL "")
        SET(TNAnalysis_VERSION_VCS "${GIT_OUT}")
        MESSAGE(STATUS "Git revision: ${GIT_OUT}")
    ELSE()
        SET(TNAnalysis_VERSION_VCS "none")
    ENDIF()
ELSEIF(GITBUILD)
    SET(TNAnalysis_VERSION_VCS "${GITBUILD}")
ELSE()
    SET(GIT_OUT 0)
    SET(TNAnalysis_VERSION_VCS "none")
ENDIF()
