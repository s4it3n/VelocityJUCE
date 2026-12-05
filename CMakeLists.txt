cmake_minimum_required(VERSION 3.25)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/FetchPamplejuce.cmake")

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake"
    "${PAMPLEJUCE_ROOT}/cmake")

include(ReadPluginManifest)
include(VelocityVersion)
include(CPM)
include(PamplejuceMacOS)
include(JUCEDefaults)

set(CMAKE_POLICY_DEFAULT_CMP0141        NEW      CACHE STRING "" FORCE)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT Embedded CACHE STRING "" FORCE)

# compile_commands.json for clangd (JUCE + Velocity headers).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(${PROJECT_NAME} VERSION ${CURRENT_VERSION})

include(LinuxCIDeps)
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/VelocityProject.cmake")
