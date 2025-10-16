# Add additional CMake macros and definitions
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../dependencies/Catch2/contrib)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../dependencies/Catch2 Catch2)

include(CTest)
include(Catch)

FetchContent_Declare(
    test_data
    URL https://cernbox.cern.ch/remote.php/dav/public-files/qsT8ynhvoKTLjZe/test_data.tar.gz
    URL_HASH MD5=c47e1088b1b5b270e5e04c9252dcc157
)
FetchContent_MakeAvailable(test_data)

function(tn_make_test name)
    set(_target test_${name})

    file(GLOB _files ${CMAKE_CURRENT_SOURCE_DIR} ${name}/*.cxx)

    add_executable(${_target} TestHelpers.cxx ${_files})
    add_dependencies(${_target} Catch2::Catch2WithMain ${TNAnalysis_LIB} ${TNAnalysisDict_LIB})

    get_target_property(Catch2IncludeDirs Catch2::Catch2 INCLUDE_DIRECTORIES)
    target_include_directories(${_target} SYSTEM PRIVATE ${Catch2IncludeDirs})
    target_include_directories(${_target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src ${CMAKE_CURRENT_SOURCE_DIR}/../tests)
    target_link_libraries(${_target} PRIVATE ${TNAnalysis_LIB} ${TNAnalysisDict_LIB})
    target_link_libraries(${_target} PRIVATE Catch2::Catch2WithMain)

    if(CLANG_TIDY_EXE)
        set_target_properties(
            ${_target} PROPERTIES
            C_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
            CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
        )
    endif()

    # In case we are building optimised executables with debug info, and we have
    # objcopy available, detach the debug information into a separate file.
    if("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo" AND CMAKE_OBJCOPY)
        add_custom_command(TARGET ${_target} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} --only-keep-debug ${_target} ${_target}.dbg
            COMMAND ${CMAKE_OBJCOPY} --strip-debug ${_target}
            COMMAND ${CMAKE_OBJCOPY} --add-gnu-debuglink=${_target}.dbg ${_target}
            WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMENT "Detaching debug info of ${_target} into ${_target}.dbg")
        install(FILES ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${_target}.dbg
            DESTINATION ${CMAKE_INSTALL_BINDIR}
            COMPONENT "Debug"
            OPTIONAL)
    endif()

    catch_discover_tests(${_target}
        PROPERTIES
            ENVIRONMENT "TNANALYSIS=${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}"
            ENVIRONMENT "TNANALYSIS_TEST_DATA=${CMAKE_BINARY_DIR}/_deps/test_data-src"
            ENVIRONMENT "ROOT_INCLUDE_PATH=${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/include"
            ENVIRONMENT "PYTHONPATH=${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/python"
    )
    unset(_files)
endfunction(tn_make_test)

tn_make_test(common)
tn_make_test(fill)
# tn_make_test(ml)
tn_make_test(trigger)
