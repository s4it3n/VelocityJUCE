set(_MANIFEST "${CMAKE_SOURCE_DIR}/plugin/src/main/velocity.properties")
if (NOT EXISTS "${_MANIFEST}")
    message(FATAL_ERROR "Missing app manifest: ${_MANIFEST}")
endif()

file(READ "${_MANIFEST}" _MANIFEST_RAW)
string(REPLACE "\r\n" "\n" _MANIFEST_RAW "${_MANIFEST_RAW}")
string(REPLACE "\r" "\n" _MANIFEST_RAW "${_MANIFEST_RAW}")
string(REPLACE "\n" ";" _MANIFEST_LINES "${_MANIFEST_RAW}")

foreach (_LINE IN LISTS _MANIFEST_LINES)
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

set(PROJECT_NAME "${VELOCITY_pluginName}")
set(PRODUCT_NAME "${VELOCITY_productName}")
set(COMPANY_NAME "${VELOCITY_companyName}")
set(BUNDLE_ID "${VELOCITY_bundleId}")
string(REPLACE " " ";" FORMATS "${VELOCITY_formats}")

message(STATUS "Plugin module: ${PRODUCT_NAME} (${BUNDLE_ID})")
