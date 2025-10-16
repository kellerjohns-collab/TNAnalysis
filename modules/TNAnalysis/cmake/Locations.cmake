# Locations
atlas_platform_id(ATLAS_PLATFORM)
set(LCG_VERSION "LCG_$ENV{LCG_VERSION}")

set(CMAKE_INSTALL_BINDIR "bin"
    CACHE STRING "Executable installation directory" FORCE)
set(CMAKE_INSTALL_LIBDIR "lib"
    CACHE STRING "Library installation directory" FORCE)
set(CMAKE_INSTALL_INCDIR "include"
    CACHE STRING "Header installation directory" FORCE)
set(CMAKE_INSTALL_PYTHONDIR "python"
    CACHE STRING "Python installation directory" FORCE)
set(CMAKE_INSTALL_SCRIPTSDIR "scripts"
    CACHE STRING "Scripts installation directory" FORCE)
set(CMAKE_INSTALL_DATADIR "data"
    CACHE STRING "Data installation directory" FORCE)

set(CMAKE_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}" CACHE STRING
    "Directory used to store files during compilation" FORCE)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/bin" CACHE STRING
    "Directory used to store executables during compilation" FORCE)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/lib" CACHE STRING
    "Directory used to store shared libraries during compilation" FORCE)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/lib" CACHE STRING
    "Directory used to store static libraries during compilation" FORCE)
set(CMAKE_INCLUDE_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/include" CACHE STRING
    "Directory used to look up header files during compilation" FORCE)
set(CMAKE_PYTHON_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/python" CACHE STRING
    "Directory collecting python modules in the build area" FORCE)
set(CMAKE_SCRIPTS_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/scripts" CACHE STRING
    "Directory collecting scripts in the build area" FORCE)
set(CMAKE_DATA_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/data" CACHE STRING
    "Directory collecting data in the build area" FORCE)

function(find_analyses search_path)
    file(GLOB analyses RELATIVE ${search_path}/ ${search_path}/*)
    foreach(analysis ${analyses})
        if(IS_DIRECTORY ${search_path}/${analysis})
            tn_install_python_module(${search_path}/${analysis}/*.py ${search_path}/${analysis}/*.sh ${search_path}/${analysis}/*.json PACKAGE ${analysis})
        endif()
    endforeach()
endfunction()

function(find_data search_path)
    file(GLOB data RELATIVE ${search_path}/ ${search_path}/*)
    foreach(file ${data})
        if(NOT IS_DIRECTORY ${search_path}/${file})
            tn_install_data(${search_path}/${file})
        endif()
    endforeach()
endfunction()

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/scripts/platform.sh.in
    ${CMAKE_OUTPUT_DIRECTORY}/platform.sh
)
install(FILES ${CMAKE_OUTPUT_DIRECTORY}/platform.sh
    DESTINATION .
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/scripts/installation.sh.in
    ${CMAKE_OUTPUT_DIRECTORY}/installation.sh
)
install(FILES ${CMAKE_OUTPUT_DIRECTORY}/installation.sh
    DESTINATION .
)
