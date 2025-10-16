add_definitions(-D_REENTRANT)
if (ENABLE_FASTJET)
    add_definitions(-DWITH_FASTJET)
endif()
if (ENABLE_ROOUNFOLD)
    add_definitions(-DWITH_ROOUNFOLD)
endif()

set(LIB_Srcs
    common/enums/Colors.cxx
    common/enums/Config.cxx
    common/enums/Particles.cxx
    common/enums/Plotting.cxx
    common/enums/Systematics.cxx
    common/enums/Unfolding.cxx
    common/enums/WorkingPoints.cxx

    common/errors/Exceptions.cxx
    common/errors/ConfigError.cxx
    common/errors/InternalError.cxx
    common/errors/IOError.cxx
    common/errors/TaskError.cxx
    common/errors/TriggerError.cxx
    common/errors/Utils.cxx

    common/histograms/Container.cxx
    common/histograms/H1D.cxx
    common/histograms/H2D.cxx
    common/histograms/H3D.cxx
    common/histograms/Helpers.cxx

    common/FileSystemHelpers.cxx
    common/Helpers.cxx
    common/Quantity.cxx
    common/QuantityRange.cxx
    common/SystematicsHelpers.cxx
    common/TimeStampStreambuf.cxx
    common/ToolHelpers.cxx
    common/Triggers.cxx
    common/Variation.cxx

    config/ConfigManager.cxx
    config/GlobalConfig.cxx
    config/JobConfig.cxx
    config/UnfoldingConfig.cxx
    config/XSectionsConfig.cxx

    fill/readers/BaseReader.cxx
    fill/readers/ElectronReader.cxx
    fill/readers/EventReader.cxx
    fill/readers/JetReader.cxx
    fill/readers/METReader.cxx
    fill/readers/MuonReader.cxx
    fill/readers/PhotonReader.cxx
    fill/readers/PreselectionReader.cxx
    fill/readers/TauReader.cxx
    fill/readers/TriggerReader.cxx
    fill/readers/TruthElectronReader.cxx
    fill/readers/TruthJetReader.cxx
    fill/readers/TruthMETReader.cxx
    fill/readers/TruthMuonReader.cxx
    fill/readers/TruthParticleReader.cxx
    fill/readers/TruthTopReader.cxx
    fill/readers/TruthBottomReader.cxx
    fill/readers/TruthWReader.cxx

    fill/mode/MultiJetFill.cxx
    fill/mode/MultiLeptonFill.cxx
    fill/mode/SingleLeptonFill.cxx
    fill/mode/DiLeptonFill.cxx
    fill/mode/TriLeptonFill.cxx
    fill/mode/FourLeptonFill.cxx
    fill/mode/FiveLeptonFill.cxx
    fill/mode/FakeElectronFill.cxx
    fill/mode/FakeElectronTPFill.cxx
    fill/mode/FakeElectronClosureFill.cxx
    fill/mode/FakeElectronClosureTPFill.cxx
    fill/mode/FakeMuonFill.cxx
    fill/mode/FakeMuonTPFill.cxx
    fill/mode/FakeMuonClosureFill.cxx
    fill/mode/FakeMuonClosureTPFill.cxx

    fill/preselection/MultiLeptonPreselection.cxx
    fill/preselection/SingleLeptonPreselection.cxx
    fill/preselection/SingleLeptonPreselectionML.cxx
    fill/preselection/DiLeptonPreselection.cxx
    fill/preselection/DiLeptonPreselectionML.cxx
    fill/preselection/TriLeptonPreselection.cxx
    fill/preselection/TriLeptonPreselectionML.cxx
    fill/preselection/FourLeptonPreselection.cxx
    fill/preselection/FourLeptonPreselectionML.cxx
    fill/preselection/HadronicWPreselectionML.cxx

    fill/trigger/Calculator.cxx
    fill/trigger/ImportData.cxx
    fill/trigger/ScaleFactorTool.cxx

    fill/EventData.cxx
    fill/FillAlgorithmBase.cxx
    fill/FillAlgorithmBase_Quantities.cxx
    fill/FillAlgorithm.cxx
    fill/FillAlgorithm_Quantities.cxx
    fill/FillManager.cxx
    fill/RandomManager.cxx
    fill/SampleInfoManager.cxx
    fill/SystematicsManager.cxx
    fill/TChainStateTracker.cxx

    fill/ml/BaseMLManager.cxx
    fill/ml/Features.cxx
    fill/ml/FeatureScalers.cxx
    fill/ml/ClassifierMLManager.cxx
    fill/ml/FakesMLManager.cxx

    latex/Tables.cxx

    plot/Comparison.cxx
    plot/Elements.cxx
    plot/Errors.cxx
    plot/Plot.cxx
    plot/Plot1D.cxx
    plot/Plot2D.cxx
    plot/PlotPyROOT.cxx
    plot/PlotSpecial.cxx
    plot/Setup.cxx
    plot/Significance.cxx

    tools/EventShapeVariables.cxx
    tools/FakesManager.cxx
    tools/MT2.cxx
    tools/NumericalMinimizer.cxx
    tools/RandomGenerator.cxx
    tools/ReweightingManager.cxx
    tools/SimpleFit.cxx
    tools/TTbarNNLOReweighting.cxx
    tools/Unfolding.cxx
)
if (ENABLE_FASTJET)
    set(LIB_Srcs
        ${LIB_Srcs}
        tools/ReclusteredHadronicMass.cxx
    )
endif()

# Define and build the library
add_library(${TNAnalysis_LIB} SHARED ${LIB_Srcs})
add_dependencies(${TNAnalysis_LIB} ${Dependencies_LIB})
target_include_directories(${TNAnalysis_LIB} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
target_include_directories(${TNAnalysis_LIB} SYSTEM PUBLIC
    ${onnxruntime_INCLUDE}
)
target_include_directories(${TNAnalysis_LIB} SYSTEM PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../dependencies/GSL/include
)
target_link_libraries(${TNAnalysis_LIB} PUBLIC ${Dependencies_LIB} std::filesystem)
target_link_libraries(${TNAnalysis_LIB} PUBLIC ${onnxruntime_LIB})
target_link_libraries(${TNAnalysis_LIB} PUBLIC ROOT::Core ROOT::Gpad ROOT::Hist ROOT::Tree)
if (NOT ENABLE_ROOUNFOLD)
    target_link_libraries(${TNAnalysis_LIB} PUBLIC ROOT::Unfold)
endif()
if (ENABLE_FASTJET)
    target_include_directories(${TNAnalysis_LIB} SYSTEM PRIVATE ${FASTJET_INCLUDE_DIRS})
    target_link_libraries(${TNAnalysis_LIB} PRIVATE ${FASTJET_LIBRARIES})
endif()
if (ENABLE_ROOUNFOLD)
    target_include_directories(${TNAnalysis_LIB} SYSTEM PRIVATE ${ROOUNFOLD_INCLUDE_DIRS})
    target_link_libraries(${TNAnalysis_LIB} PRIVATE ${ROOUNFOLD_LIBRARIES})
endif()

# In case we are building optimised libraries with debug info, and we have
# objcopy available, detach the debug information into a separate library
# file.
if("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo" AND CMAKE_OBJCOPY)
    set(_libFileName "${CMAKE_SHARED_LIBRARY_PREFIX}${TNAnalysis_LIB}")
    set(_libFileName "${_libFileName}${CMAKE_SHARED_LIBRARY_SUFFIX}")
    add_custom_command(TARGET ${TNAnalysis_LIB} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} --only-keep-debug ${_libFileName} ${_libFileName}.dbg
        COMMAND ${CMAKE_OBJCOPY} --strip-debug ${_libFileName}
        COMMAND ${CMAKE_OBJCOPY} --add-gnu-debuglink=${_libFileName}.dbg ${_libFileName}
        WORKING_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
        COMMENT "Detaching debug info of ${_libFileName} into ${_libFileName}.dbg" )
    install(FILES ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/${_libFileName}.dbg
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
        COMPONENT "Debug"
        OPTIONAL)
    unset(_libFileName)
endif()

atlas_add_dictionary(${TNAnalysisDict_LIB}
    dictionary/TNAnalysisDictionary.h dictionary/selection.xml
    LINK_LIBRARIES ${TNAnalysis_LIB})

# Export enums for python
add_custom_target(TNAnalysisEnums ALL SOURCES
    $<TARGET_PROPERTY:TNAnalysisEnums,INSTALLED_FILES>)
set(EnumsScript ${CMAKE_CURRENT_SOURCE_DIR}/../scripts/python/dump_enums.py)
set(EnumsGenerateScript ${CMAKE_CURRENT_SOURCE_DIR}/../scripts/python/generate_enums.py)
set(EnumsPath ${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/lib)
set(EnumsPython ${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/python:$ENV{PYTHONPATH})
set(EnumsDest ${CMAKE_BINARY_DIR}/${ATLAS_PLATFORM}/data/enums.json)
set(EnumsGenerated ${CMAKE_CURRENT_SOURCE_DIR}/../python/tnanalysis/native_enums.py)
add_custom_command(OUTPUT ${EnumsDest}
    COMMAND ${CMAKE_COMMAND} -E env LD_LIBRARY_PATH=$ENV{LD_LIBRARY_PATH}:${EnumsPath} ROOT_INCLUDE_PATH=$ENV{ROOT_INCLUDE_PATH}:${CMAKE_CURRENT_SOURCE_DIR} PYTHONPATH=${EnumsPython} ${Python_EXECUTABLE} ${EnumsScript} > ${EnumsDest}
    DEPENDS "common/Quantity.h" "../python/internal.py" "../scripts/python/dump_enums.py" ${TNAnalysisDict_LIB})
add_custom_command(OUTPUT ${EnumsGenerated}
    COMMAND ${CMAKE_COMMAND} -E env LD_LIBRARY_PATH=$ENV{LD_LIBRARY_PATH}:${EnumsPath} ROOT_INCLUDE_PATH=$ENV{ROOT_INCLUDE_PATH}:${CMAKE_CURRENT_SOURCE_DIR} PYTHONPATH=${EnumsPython} ${Python_EXECUTABLE} ${EnumsGenerateScript} > ${EnumsGenerated}
    DEPENDS "../scripts/python/generate_enums.py" ${TNAnalysisDict_LIB})
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} APPEND PROPERTY
    ADDITIONAL_MAKE_CLEAN_FILES ${EnumsDest})
set_property(TARGET TNAnalysisEnums APPEND PROPERTY
    INSTALLED_FILES ${EnumsDest})
set_property(TARGET TNAnalysisEnums APPEND PROPERTY
    SOURCES ${EnumsGenerated})

# Install
install(TARGETS ${TNAnalysis_LIB}
    DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Config.h
    DESTINATION ${CMAKE_INSTALL_INCDIR}
)
install(FILES ${CMAKE_DATA_OUTPUT_DIRECTORY}/enums.json
    DESTINATION ${CMAKE_INSTALL_DATADIR}
)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DESTINATION ${CMAKE_INSTALL_INCDIR}
    FILES_MATCHING
    PATTERN "*.h"
)

if(CLANG_TIDY_EXE)
    set_target_properties(
        ${TNAnalysis_LIB} PROPERTIES
        C_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
        CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
    )
endif()
