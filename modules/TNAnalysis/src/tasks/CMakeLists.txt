function(tn_make_task name)
    set(_target tn_${name})

    add_executable(${_target} ${name}.cxx)
    add_dependencies(${_target} ${TNAnalysis_LIB} ${TNAnalysisDict_LIB})

    target_link_libraries(${_target} PRIVATE ${TNAnalysis_LIB} ${TNAnalysisDict_LIB})

    if(CLANG_TIDY_EXE)
        set_target_properties(
            ${_target} PROPERTIES
            C_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
            CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
        )
    endif()

    install(TARGETS ${_target}
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    # In case we are building optimized executables with debug info, and we have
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

endfunction(tn_make_task)

tn_make_task(dump_systematics)
tn_make_task(export_histfitter)
tn_make_task(export_json)
tn_make_task(export_latex)
tn_make_task(export_staterr)
tn_make_task(fake_factors)
tn_make_task(fill)
tn_make_task(fix_cutflow)
tn_make_task(jobs)
tn_make_task(merge_fake_factors)
tn_make_task(migration_matrix)
tn_make_task(plot)
tn_make_task(plot_compare)
tn_make_task(plot_fit)
tn_make_task(plot_predictions)
tn_make_task(plot_sys)
tn_make_task(plot_unfolding)
tn_make_task(postprocess_cross_section)
tn_make_task(postprocess_theory)
tn_make_task(unfolding)
