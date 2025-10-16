include(CTest)

# Python
find_package(Python COMPONENTS Interpreter)

# Python tests
add_test(NAME ttHccJobs
    COMMAND ${Python_EXECUTABLE} ${CMAKE_SOURCE_DIR}/modules/TNAnalysis/tests/python/test_jobs.py ttHcc)

atlas_platform_id(ATLAS_PLATFORM)
set_tests_properties(ttHccJobs PROPERTIES
    ENVIRONMENT "TNANALYSIS=${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM};PYTHONPATH=${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/python"
)
