add_definitions(-D_REENTRANT)

set(Dependencies_Srcs
    docopt/docopt.cpp
    atlasrootstyle/AtlasStyle.C
    Mt2/LesterNachmanBisect_Mt2_3322_Calculator.cpp
)

# Define and build the dependencies
add_library(${Dependencies_LIB} STATIC ${Dependencies_Srcs})
target_link_libraries(${Dependencies_LIB} PUBLIC ROOT::Gpad)
target_include_directories(${Dependencies_LIB} SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
set_property(TARGET ${Dependencies_LIB} PROPERTY POSITION_INDEPENDENT_CODE ON)

# Install headers
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/atlasrootstyle
    DESTINATION ${CMAKE_INSTALL_INCDIR}
    FILES_MATCHING
    PATTERN "*.h"
)
