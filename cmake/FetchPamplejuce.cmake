set(PAMPLEJUCE_REPO "https://github.com/sudara/pamplejuce.git" CACHE STRING "Pamplejuce repository URL")
set(PAMPLEJUCE_TAG "main" CACHE STRING "Pamplejuce git branch or tag to fetch")
set(PAMPLEJUCE_ROOT "${CMAKE_SOURCE_DIR}/.pamplejuce" CACHE PATH "Local Pamplejuce checkout (auto-populated)")

function(velocity_fetch_pamplejuce)
    if (EXISTS "${PAMPLEJUCE_ROOT}/JUCE/CMakeLists.txt")
        message(STATUS "VelocityJUCE: Using Pamplejuce at ${PAMPLEJUCE_ROOT}")
        return()
    endif()

    find_package(Git REQUIRED)

    message(STATUS "VelocityJUCE: Downloading Pamplejuce (${PAMPLEJUCE_TAG})...")
    if (EXISTS "${PAMPLEJUCE_ROOT}")
        file(REMOVE_RECURSE "${PAMPLEJUCE_ROOT}")
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} clone --recursive --depth 1 --branch ${PAMPLEJUCE_TAG}
                ${PAMPLEJUCE_REPO} ${PAMPLEJUCE_ROOT}
        RESULT_VARIABLE _clone_result
        ERROR_VARIABLE _clone_error
        OUTPUT_QUIET)

    if (NOT _clone_result EQUAL 0)
        message(FATAL_ERROR "VelocityJUCE: Failed to download Pamplejuce.\n${_clone_error}")
    endif()

    message(STATUS "VelocityJUCE: Pamplejuce ready.")
endfunction()

velocity_fetch_pamplejuce()
