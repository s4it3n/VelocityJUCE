set(PAMPLEJUCE_REPO "https://github.com/sudara/pamplejuce.git" CACHE STRING "Pamplejuce repository URL")
# Pinned so a fresh clone builds the same JUCE / Inspector / CLAP stack.
# Update this SHA when you intentionally bump Pamplejuce.
set(PAMPLEJUCE_GIT_REF "ca3cae0b288a644d11bb64651f81c2e0a7e7b942" CACHE STRING "Pamplejuce git tag, branch, or commit SHA")
set(PAMPLEJUCE_ROOT "${CMAKE_SOURCE_DIR}/.pamplejuce" CACHE PATH "Local Pamplejuce checkout (auto-populated)")

function(velocity_fetch_pamplejuce)
    if (EXISTS "${PAMPLEJUCE_ROOT}/JUCE/CMakeLists.txt")
        message(STATUS "VelocityJUCE: Using Pamplejuce at ${PAMPLEJUCE_ROOT}")
        return()
    endif()

    find_package(Git REQUIRED)

    message(STATUS "VelocityJUCE: Downloading Pamplejuce (${PAMPLEJUCE_GIT_REF})...")
    if (EXISTS "${PAMPLEJUCE_ROOT}")
        file(REMOVE_RECURSE "${PAMPLEJUCE_ROOT}")
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} clone --recursive ${PAMPLEJUCE_REPO} ${PAMPLEJUCE_ROOT}
        RESULT_VARIABLE _clone_result
        ERROR_VARIABLE _clone_error
        OUTPUT_QUIET)

    if (NOT _clone_result EQUAL 0)
        message(FATAL_ERROR "VelocityJUCE: Failed to download Pamplejuce.\n${_clone_error}")
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} -C ${PAMPLEJUCE_ROOT} checkout --detach ${PAMPLEJUCE_GIT_REF}
        RESULT_VARIABLE _checkout_result
        ERROR_VARIABLE _checkout_error
        OUTPUT_QUIET)

    if (NOT _checkout_result EQUAL 0)
        message(FATAL_ERROR "VelocityJUCE: Failed to pin Pamplejuce to ${PAMPLEJUCE_GIT_REF}.\n${_checkout_error}")
    endif()

    execute_process(
        COMMAND ${GIT_EXECUTABLE} -C ${PAMPLEJUCE_ROOT} submodule update --init --recursive
        RESULT_VARIABLE _sub_result
        ERROR_VARIABLE _sub_error
        OUTPUT_QUIET)

    if (NOT _sub_result EQUAL 0)
        message(FATAL_ERROR "VelocityJUCE: Failed to update Pamplejuce submodules.\n${_sub_error}")
    endif()

    message(STATUS "VelocityJUCE: Pamplejuce ready (${PAMPLEJUCE_GIT_REF}).")
endfunction()

velocity_fetch_pamplejuce()
