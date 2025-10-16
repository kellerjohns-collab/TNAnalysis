# Setup VS Code helpers
set(VSCODE_HELPERS TRUE CACHE BOOL "Setup VS Code helpers")

if(VSCODE_HELPERS)
    # commom prefix
    set(VSCODE_PREFIX "${CMAKE_BINARY_DIR}/vsc_")

    # compiler
    execute_process(
       COMMAND ${CMAKE_COMMAND} -E create_symlink "${CMAKE_CXX_COMPILER}" "${VSCODE_PREFIX}compiler"
       OUTPUT_FILE "${VSCODE_PREFIX}compiler")

    # python
    set(VSCODE_PYTHON_ENV $ENV{PYTHONPATH})
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E create_symlink "${Python_EXECUTABLE}" "${VSCODE_PREFIX}python"
        OUTPUT_FILE "${VSCODE_PREFIX}python" )
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/.vscode/env.txt.in" "${CMAKE_BINARY_DIR}/env.txt" @ONLY)

    # gdb wrappers
    set(VSCODE_LSETUP_CALL "lsetup \"views ${LCG_VERSION} ${ATLAS_PLATFORM}\"" CACHE STRING "lsetup call for IDE helpers")
    # singularity settings
    set(VSCODE_SINGULARITY_IMAGE "$ENV{VSCODE_SINGULARITY_IMAGE}" CACHE PATH "Use singularity wrapper")
    set(VSCODE_SINGULARITY_ARGS "$ENV{VSCODE_SINGULARITY_ARGS}" CACHE STRING "Singularity weapper args")

    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/.vscode/gdb_wrapper.sh.in" "${VSCODE_PREFIX}gdb_wrapper" @ONLY)
    if(VSCODE_SINGULARITY_IMAGE)
        message(STATUS "Using singularity image: ${VSCODE_SINGULARITY_IMAGE}")
        message(STATUS "Using singularity args: ${VSCODE_SINGULARITY_ARGS}")
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/.vscode/gdb_runner_singularity.sh.in" "${VSCODE_PREFIX}gdb_runner" @ONLY)
    else()
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/.vscode/gdb_runner_plain.sh.in" "${VSCODE_PREFIX}gdb_runner" @ONLY)
    endif()
endif()
