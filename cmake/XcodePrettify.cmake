set_target_properties(SharedCode PROPERTIES FOLDER "")

source_group(TREE ${CMAKE_SOURCE_DIR}/plugin/src/main/cpp PREFIX "plugin" FILES ${SourceFiles})

foreach (target ${FORMATS} "All")
    if (TARGET ${PROJECT_NAME}_${target})
        set_target_properties(${PROJECT_NAME}_${target} PROPERTIES
            FOLDER "Targets"
            XCODE_GENERATE_SCHEME ON)

        if ((NOT target STREQUAL "All") AND (NOT target STREQUAL "Standalone"))
            set_target_properties(${PROJECT_NAME}_${target} PROPERTIES
                XCODE_SCHEME_EXECUTABLE "${PAMPLEJUCE_ROOT}/JUCE/extras/AudioPluginHost/Builds/MacOSX/build/Debug/AudioPluginHost.app")
        endif()
    endif()
endforeach()

if (TARGET Assets)
    set_target_properties(Assets PROPERTIES FOLDER "Targets")
endif()

if (TARGET Tests)
    set_target_properties(Tests PROPERTIES FOLDER "Targets")
endif()
