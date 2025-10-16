# CMakeLists.txt for TNAnalysis
cmake_minimum_required(VERSION 3.20...3.30 FATAL_ERROR)

# For external data
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

# Determine whether this is a standalone project or included by other projects
set(IS_STANDALONE_PROJECT OFF)
if (NOT CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set(IS_STANDALONE_PROJECT ON)
endif()

# Add additional CMake macros and definitions
set(CMAKE_MODULE_PATH
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake
)

include(ATLAS)
include(ParseVersion)

# Set project
project(TNAnalysis VERSION ${TNAnalysis_VERSION} LANGUAGES CXX)

include(ROOT)
include(Locations)
include(CompilerConfig)
include(FastJet)
include(RooUnfold)
include(ML)
include(VSCode)

# Dependencies
set(TNAnalysis_DEPS_TEST ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/prll/tests)
if(NOT EXISTS "${TNAnalysis_DEPS_TEST}" OR NOT IS_DIRECTORY "${TNAnalysis_DEPS_TEST}")
    message(FATAL_ERROR "Submodules are not initialised!")
endif()

# TNAnalysis common definitions
set(TNAnalysis_LIB TNAnalysis)
set(TNAnalysisDict_LIB TNAnalysisDict)
set(Dependencies_LIB TNAnalysisDependencies)

# Configure
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Config.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/src/Config.h
)

# Build dependencies
add_subdirectory(dependencies)

# Build library
add_subdirectory(src)
add_subdirectory(src/tasks)
add_subdirectory(tests)

# Enable tests
enable_testing()

# Install files
tn_make_symlink(src DESTINATION include)

tn_install_binary(bin/calculate_fakes)
tn_install_binary(bin/calculate_migration_matrix)
tn_install_binary(bin/cleanup)
tn_install_binary(bin/compile)
tn_install_binary(bin/export_histfitter)
tn_install_binary(bin/export_json)
tn_install_binary(bin/export_latex)
tn_install_binary(bin/export_staterr)
tn_install_binary(bin/help)
tn_install_binary(bin/list_samples)
tn_install_binary(bin/list_systematics)
tn_install_binary(bin/merge_fakes)
tn_install_binary(bin/ntuples_merge)
tn_install_binary(bin/ntuples_merge_lite)
tn_install_binary(bin/ntuples_merge_meta)
tn_install_binary(bin/ntuples_merge_signal)
tn_install_binary(bin/plot)
tn_install_binary(bin/plot_compare)
tn_install_binary(bin/plot_fit)
tn_install_binary(bin/plot_fit_allregions)
tn_install_binary(bin/plot_fit_limits)
tn_install_binary(bin/plot_fit_sys)
tn_install_binary(bin/plot_predictions)
tn_install_binary(bin/plot_sys)
tn_install_binary(bin/plot_unfolding)
tn_install_binary(bin/postprocess_theory)
tn_install_binary(bin/preprocess_inputs)
tn_install_binary(bin/process)
tn_install_binary(bin/process_grid)
tn_install_binary(bin/rucio_download)
tn_install_binary(bin/rucio_upload)
tn_install_binary(bin/setup_direct_io)
tn_install_binary(bin/setup_direct_io_metadata)
tn_install_binary(bin/postprocess_direct_io)
tn_install_binary(bin/test_run)
tn_install_binary(bin/unfolding)

tn_install_data(tests/test_config_singlelep.json)
tn_install_data(tests/test_config_legacy_dilep.json)
tn_install_data(tests/test_xsec.json)

tn_install_data(data/inputs.sh)
tn_install_data(data/grid_inputs.sh)
tn_install_data(data/grid_inputs_truth.sh)
tn_install_data(data/xsec.json)
tn_install_data(data/trigger/*.cfg)

tn_install_files(scripts/setup.sh)
tn_install_files(scripts/setup_view.sh)
tn_install_files(VERSION)
tn_install_scripts(scripts/common/*.sh FOLDER common)
tn_install_scripts(scripts/completions/* FOLDER completions)
tn_install_scripts(scripts/jobs/*.sh FOLDER jobs)
tn_install_scripts(scripts/processing/* FOLDER processing)
tn_install_scripts(scripts/python/*.py FOLDER python)
tn_install_scripts(scripts/setup/*.sh FOLDER setup)
tn_install_scripts(scripts/submission/* FOLDER submission)

tn_install_python_module(python/*.py PACKAGE TNAnalysis)

find_analyses(${CMAKE_CURRENT_SOURCE_DIR}/analysis/)
if(DEFINED ANALYSIS_CONFIG)
    find_analyses(${ANALYSIS_CONFIG})
endif()

if(DEFINED ANALYSIS_DATA)
    find_Data(${ANALYSIS_DATA})
endif()

# Dependencies: PRLL
execute_process(COMMAND make --silent
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/prll/)

tn_install_binary(dependencies/prll/prll_bfr)
tn_install_binary(dependencies/prll/prll_qer)
tn_install_scripts(dependencies/prll/prll.sh FOLDER setup)

# Treat uv as a dependency
add_subdirectory(dependencies/uv)
if(UV_EXE)
    cmake_path(GET UV_EXE ROOT_PATH UV_TEST)
    cmake_path(RELATIVE_PATH UV_EXE
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        OUTPUT_VARIABLE UV_EXE_RELATIVE)
    cmake_path(IS_PREFIX CMAKE_CURRENT_SOURCE_DIR ${UV_EXE} UV_LOCAL)
    if(UV_LOCAL)
        tn_install_binary(${UV_EXE_RELATIVE})
    endif()
endif()
