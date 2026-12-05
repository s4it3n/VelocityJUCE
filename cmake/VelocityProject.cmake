# VelocityJUCE build — plugin module + velocity framework

include(PamplejuceLog)

# --- Hidden dependency modules (from .pamplejuce/) ---
add_subdirectory("${PAMPLEJUCE_ROOT}/JUCE" "${CMAKE_CURRENT_BINARY_DIR}/JUCE")
add_subdirectory("${PAMPLEJUCE_ROOT}/modules/clap-juce-extensions"
                 "${CMAKE_CURRENT_BINARY_DIR}/clap-juce-extensions" EXCLUDE_FROM_ALL)
add_subdirectory("${PAMPLEJUCE_ROOT}/modules/melatonin_inspector"
                 "${CMAKE_CURRENT_BINARY_DIR}/melatonin_inspector")

# --- plugin module (your VST/AU/Standalone target) ---
juce_add_plugin("${PROJECT_NAME}"
    COMPANY_NAME "${COMPANY_NAME}"
    BUNDLE_ID "${BUNDLE_ID}"
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE ${VELOCITY_manufacturerCode}
    PLUGIN_CODE ${VELOCITY_pluginCode}
    FORMATS "${FORMATS}"
    PRODUCT_NAME "${PRODUCT_NAME}"
    ICON_BIG "${CMAKE_SOURCE_DIR}/plugin/src/main/res/media/logo.png"
    ICON_SMALL "${CMAKE_SOURCE_DIR}/plugin/src/main/res/media/logo.png"
    NEEDS_CURL FALSE
    NEEDS_WEB_BROWSER FALSE)

set(_VELOCITY "${CMAKE_SOURCE_DIR}/velocity")
set(_PLUGIN_CPP "${CMAKE_SOURCE_DIR}/plugin/src/main/cpp")

# --- velocity framework (OBJECT library) ---
add_library(velocity_framework OBJECT
    "${_VELOCITY}/velocity.cpp"
    "${_VELOCITY}/VelocityLayout.cpp"
    "${_VELOCITY}/MediaResources.cpp")

# juce_add_plugin compiles the shared-code static library with PIC so it can be
# linked into the VST3 module. These objects are archived into that library, but
# an OBJECT library does not inherit the plugin target's POSITION_INDEPENDENT_CODE.
# Without -fPIC, Linux rejects relocations in VelocityLayout.cpp.o (the
# melatonin::InspectorLookAndFeel vtable) when linking VelocityJUCE.so.
set_target_properties(velocity_framework PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

target_include_directories(velocity_framework PUBLIC "${CMAKE_SOURCE_DIR}")
target_compile_features(velocity_framework PUBLIC cxx_std_20)

add_library(SharedCode INTERFACE
    "${_VELOCITY}/velocity.h"
    "${_VELOCITY}/VelocityLayout.h"
    "${_VELOCITY}/AttachmentPool.h"
    "${_VELOCITY}/LayoutContext.h"
    "${_VELOCITY}/MediaResources.h"
    "${_VELOCITY}/ComponentFactory.h"
    "${_VELOCITY}/RegisterComponent.h"
    "${_VELOCITY}/VelocityEditor.h"
    "${_VELOCITY}/VelocityProcessor.h"
    "${_VELOCITY}/DebugLayoutChrome.h"
    "${_VELOCITY}/theme/VelocityLookAndFeel.h"
    "${_VELOCITY}/layout/VelocityComponent.h"
    "${_VELOCITY}/layout/VelocityWidget.h"
    "${_VELOCITY}/layout/FlexLayout.h"
    "${_VELOCITY}/layout/PanelComponent.h"
    "${_VELOCITY}/layout/LabelComponent.h"
    "${_VELOCITY}/layout/ImageComponent.h"
    "${_VELOCITY}/layout/ButtonComponent.h"
    "${_VELOCITY}/layout/KnobComponent.h"
    "${_VELOCITY}/layout/ComboBoxComponent.h")

target_include_directories(SharedCode INTERFACE "${CMAKE_SOURCE_DIR}")

clap_juce_extensions_plugin(TARGET "${PROJECT_NAME}"
    CLAP_ID "${BUNDLE_ID}"
    CLAP_FEATURES audio-effect)

include(SharedCodeDefaults)

file(GLOB_RECURSE SourceFiles CONFIGURE_DEPENDS
    "${_PLUGIN_CPP}/*.cpp"
    "${_PLUGIN_CPP}/*.h")

include(RegisterPluginComponents)

target_sources(SharedCode INTERFACE ${SourceFiles})

include(Assets)
include(Icon)
include(XcodePrettify)

target_sources(SharedCode INTERFACE "${VELOCITY_PLUGIN_COMPONENTS_CPP}")

target_compile_definitions(SharedCode
    INTERFACE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    CMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
    VERSION="${CURRENT_VERSION}"
    PRODUCT_NAME_WITHOUT_VERSION="${PRODUCT_NAME}")

target_link_libraries(SharedCode
    INTERFACE
    Assets
    melatonin_inspector
    juce_audio_utils
    juce_audio_processors
    juce_dsp
    juce_gui_basics
    juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

target_link_libraries("${PROJECT_NAME}" PRIVATE SharedCode velocity_framework)

# Assets owns BinaryData.h. Linking it here puts that header on the framework
# include path and generates it before MediaResources.cpp compiles. Copying the
# plugin target's include list does not, so a clean build fails.
target_link_libraries(velocity_framework PRIVATE Assets)
target_compile_definitions(velocity_framework PRIVATE $<TARGET_PROPERTY:${PROJECT_NAME},COMPILE_DEFINITIONS>)
target_include_directories(velocity_framework PRIVATE $<TARGET_PROPERTY:${PROJECT_NAME},INCLUDE_DIRECTORIES>)
target_compile_options(velocity_framework PRIVATE $<TARGET_PROPERTY:${PROJECT_NAME},COMPILE_OPTIONS>)

include(PamplejuceIPP)
include(Tests)
include(GitHubENV)
