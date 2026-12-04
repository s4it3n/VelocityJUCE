# Reads VERSION.txt into CURRENT_VERSION.
#
# The file must not be named VERSION. The repo root is an include directory
# (so sources can use #include <velocity/velocity.h>). On a case-insensitive
# volume, that name is also <version>, and the C++ standard library include
# then compiles the text "0.1.0" instead of the standard header.

option(PAMPLEJUCE_AUTO_BUMP_PATCH_LEVEL "Auto bump patch level based on commit count" OFF)

set(_VELOCITY_VERSION_FILE "${CMAKE_SOURCE_DIR}/VERSION.txt")

if (NOT EXISTS "${_VELOCITY_VERSION_FILE}")
    message(FATAL_ERROR "VelocityJUCE: missing ${_VELOCITY_VERSION_FILE}")
endif()

configure_file("${_VELOCITY_VERSION_FILE}" VERSION COPYONLY)

if (PAMPLEJUCE_AUTO_BUMP_PATCH_LEVEL)
    file(STRINGS "${CMAKE_CURRENT_BINARY_DIR}/VERSION" ORIGINAL_VERSION)
    string(REGEX MATCH "^([0-9]+)\\.([0-9]+)(\\.([0-9]+))?" ORIGINAL_VERSION_MATCH "${ORIGINAL_VERSION}")
    if (NOT CMAKE_MATCH_1)
        message(FATAL_ERROR "Invalid version format: ${ORIGINAL_VERSION}")
    endif()

    set(MAJOR_VERSION "${CMAKE_MATCH_1}")
    set(MINOR_VERSION "${CMAKE_MATCH_2}")
    if (CMAKE_MATCH_4)
        set(PATCH_LEVEL "${CMAKE_MATCH_4}")
    else()
        set(PATCH_LEVEL "0")
    endif()

    execute_process(
        COMMAND git blame -l "${_VELOCITY_VERSION_FILE}"
        OUTPUT_VARIABLE BLAME_OUTPUT
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    string(REGEX MATCH "^[0-9a-fA-F]+" LAST_BUMP_COMMIT "${BLAME_OUTPUT}")

    execute_process(
        COMMAND git rev-list HEAD "^${LAST_BUMP_COMMIT}" --count
        OUTPUT_VARIABLE PATCH_COUNT
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )

    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
        math(EXPR PATCH_LEVEL "${PATCH_COUNT} + 1")
    else()
        set(PATCH_LEVEL "${PATCH_COUNT}")
    endif()

    set(CURRENT_VERSION "${MAJOR_VERSION}.${MINOR_VERSION}.${PATCH_LEVEL}")
    message(STATUS "Auto bumped patch-level: ${CURRENT_VERSION}")
else()
    file(STRINGS "${CMAKE_CURRENT_BINARY_DIR}/VERSION" CURRENT_VERSION)
endif()

string(REGEX MATCH "([0-9]+)" MAJOR_VERSION ${CURRENT_VERSION})
message(STATUS "Version: ${CURRENT_VERSION}")
