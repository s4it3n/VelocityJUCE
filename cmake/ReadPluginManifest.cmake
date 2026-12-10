set(_MANIFEST "${CMAKE_SOURCE_DIR}/plugin/src/main/velocity.properties")
if (NOT EXISTS "${_MANIFEST}")
    message(FATAL_ERROR "Missing app manifest: ${_MANIFEST}")
endif()

file(READ "${_MANIFEST}" _MANIFEST_RAW)
string(REPLACE "\r\n" "\n" _MANIFEST_RAW "${_MANIFEST_RAW}")
string(REPLACE "\r" "\n" _MANIFEST_RAW "${_MANIFEST_RAW}")
string(REPLACE "\n" ";" _MANIFEST_LINES "${_MANIFEST_RAW}")

foreach (_LINE IN LISTS _MANIFEST_LINES)
    if (_LINE MATCHES "^[ \t]*#" OR _LINE MATCHES "^[ \t]*$")
        continue()
    endif()

    if (_LINE MATCHES "^([^=:#]+)=(.*)$")
        string(STRIP "${CMAKE_MATCH_1}" _KEY)
        string(STRIP "${CMAKE_MATCH_2}" _VAL)
        set("VELOCITY_${_KEY}" "${_VAL}")
    endif()
endforeach()

# Clear stale cache from partial configures
unset(PROJECT_NAME CACHE)
unset(PRODUCT_NAME CACHE)
unset(COMPANY_NAME CACHE)
unset(BUNDLE_ID CACHE)
unset(FORMATS CACHE)

function (_velocity_parse_bool OUT_VAR IN_VAL DEFAULT_BOOL)
    if ("${IN_VAL}" STREQUAL "")
        set (${OUT_VAR} ${DEFAULT_BOOL} PARENT_SCOPE)
        return()
    endif()

    string (TOLOWER "${IN_VAL}" _normalized)
    if (_normalized STREQUAL "true" OR _normalized STREQUAL "1" OR _normalized STREQUAL "yes"
        OR _normalized STREQUAL "on")
        set (${OUT_VAR} TRUE PARENT_SCOPE)
    else()
        set (${OUT_VAR} FALSE PARENT_SCOPE)
    endif()
endfunction()

if (NOT DEFINED VELOCITY_pluginName OR VELOCITY_pluginName STREQUAL "")
    message (FATAL_ERROR "velocity.properties: pluginName is required")
endif()

set (PROJECT_NAME "${VELOCITY_pluginName}")
set (PRODUCT_NAME "${VELOCITY_productName}")
set (COMPANY_NAME "${VELOCITY_companyName}")
set (BUNDLE_ID "${VELOCITY_bundleId}")

if (PRODUCT_NAME STREQUAL "")
    set (PRODUCT_NAME "${PROJECT_NAME}")
endif()

if (NOT DEFINED VELOCITY_formats OR VELOCITY_formats STREQUAL "")
    set (VELOCITY_formats "Standalone VST3")
endif()
string (REPLACE " " ";" FORMATS "${VELOCITY_formats}")

# --- pluginType → JUCE / CLAP defaults ---
if (NOT DEFINED VELOCITY_pluginType OR VELOCITY_pluginType STREQUAL "")
    set (VELOCITY_pluginType "effect")
endif()

string (TOLOWER "${VELOCITY_pluginType}" _VELOCITY_PLUGIN_TYPE)

set (VELOCITY_IS_SYNTH FALSE)
set (VELOCITY_IS_MIDI_EFFECT FALSE)
set (_DEFAULT_MIDI_IN FALSE)
set (_DEFAULT_MIDI_OUT FALSE)
set (VELOCITY_VST3_CATEGORIES "Fx")
set (VELOCITY_CLAP_FEATURES "audio-effect")

if (_VELOCITY_PLUGIN_TYPE STREQUAL "effect" OR _VELOCITY_PLUGIN_TYPE STREQUAL "fx"
    OR _VELOCITY_PLUGIN_TYPE STREQUAL "audioeffect" OR _VELOCITY_PLUGIN_TYPE STREQUAL "audio-effect")
    set (VELOCITY_IS_SYNTH FALSE)
    set (VELOCITY_IS_MIDI_EFFECT FALSE)
    set (_DEFAULT_MIDI_IN FALSE)
    set (_DEFAULT_MIDI_OUT FALSE)
    set (VELOCITY_VST3_CATEGORIES "Fx")
    set (VELOCITY_CLAP_FEATURES "audio-effect")
elseif (_VELOCITY_PLUGIN_TYPE STREQUAL "instrument" OR _VELOCITY_PLUGIN_TYPE STREQUAL "synth")
    set (VELOCITY_IS_SYNTH TRUE)
    set (VELOCITY_IS_MIDI_EFFECT FALSE)
    set (_DEFAULT_MIDI_IN TRUE)
    set (_DEFAULT_MIDI_OUT FALSE)
    set (VELOCITY_VST3_CATEGORIES "Instrument Synth")
    set (VELOCITY_CLAP_FEATURES "instrument")
elseif (_VELOCITY_PLUGIN_TYPE STREQUAL "midieffect" OR _VELOCITY_PLUGIN_TYPE STREQUAL "midi_effect"
        OR _VELOCITY_PLUGIN_TYPE STREQUAL "midi-effect")
    set (VELOCITY_IS_SYNTH FALSE)
    set (VELOCITY_IS_MIDI_EFFECT TRUE)
    set (_DEFAULT_MIDI_IN TRUE)
    set (_DEFAULT_MIDI_OUT TRUE)
    set (VELOCITY_VST3_CATEGORIES "Fx")
    set (VELOCITY_CLAP_FEATURES "note-effect")
else()
    message (FATAL_ERROR
        "velocity.properties: unknown pluginType \"${VELOCITY_pluginType}\" "
        "(use effect, instrument, or midiEffect)")
endif()

_velocity_parse_bool (VELOCITY_NEEDS_MIDI_INPUT "${VELOCITY_midiInput}" ${_DEFAULT_MIDI_IN})
_velocity_parse_bool (VELOCITY_NEEDS_MIDI_OUTPUT "${VELOCITY_midiOutput}" ${_DEFAULT_MIDI_OUT})
_velocity_parse_bool (VELOCITY_EDITOR_WANTS_KEYBOARD_FOCUS
                      "${VELOCITY_editorWantsKeyboardFocus}" FALSE)

if (DEFINED VELOCITY_vst3Category AND NOT VELOCITY_vst3Category STREQUAL "")
    string (REPLACE "|" " " _VST3_CAT "${VELOCITY_vst3Category}")
    string (REPLACE " " ";" VELOCITY_VST3_CATEGORIES "${_VST3_CAT}")
else()
    string (REPLACE " " ";" VELOCITY_VST3_CATEGORIES "${VELOCITY_VST3_CATEGORIES}")
endif()

if (DEFINED VELOCITY_clapFeatures AND NOT VELOCITY_clapFeatures STREQUAL "")
    string (REPLACE " " ";" VELOCITY_CLAP_FEATURES_LIST "${VELOCITY_clapFeatures}")
else()
    string (REPLACE " " ";" VELOCITY_CLAP_FEATURES_LIST "${VELOCITY_CLAP_FEATURES}")
endif()

message (STATUS "Plugin module: ${PRODUCT_NAME} (${BUNDLE_ID})")
message (STATUS "  type=${_VELOCITY_PLUGIN_TYPE} formats=${VELOCITY_formats}")
message (STATUS "  synth=${VELOCITY_IS_SYNTH} midiIn=${VELOCITY_NEEDS_MIDI_INPUT} midiOut=${VELOCITY_NEEDS_MIDI_OUTPUT}")
