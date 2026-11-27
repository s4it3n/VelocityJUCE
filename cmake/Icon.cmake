# Regenerate icon.ico when logo.png changes (JUCE only generates it at configure time).

if (NOT WIN32)
    return()
endif()

set(_VELOCITY_LOGO "${CMAKE_SOURCE_DIR}/plugin/src/main/res/media/logo.png")
set(_VELOCITY_ICON "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_artefacts/JuceLibraryCode/icon.ico")
set(_VELOCITY_RC "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}_artefacts/JuceLibraryCode/${PROJECT_NAME}_resources.rc")

add_custom_command(
    OUTPUT "${_VELOCITY_ICON}"
    COMMAND juce::juceaide winicon "${_VELOCITY_ICON}" "${_VELOCITY_LOGO}" "${_VELOCITY_LOGO}"
    COMMAND ${CMAKE_COMMAND} -E touch "${_VELOCITY_RC}"
    DEPENDS "${_VELOCITY_LOGO}"
    COMMENT "Regenerating icon.ico from logo.png"
    VERBATIM)

add_custom_target(velocity_regenerate_icon DEPENDS "${_VELOCITY_ICON}")

if (TARGET ${PROJECT_NAME}_rc_lib)
    add_dependencies(${PROJECT_NAME}_rc_lib velocity_regenerate_icon)
endif()
