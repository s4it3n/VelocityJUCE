enable_testing()

include(CPM)

set(CTEST_OUTPUT_ON_FAILURE ON)
set_property(GLOBAL PROPERTY CTEST_TARGETS_ADDED 1)

file(GLOB_RECURSE TestFiles CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/plugin/src/test/cpp/*.cpp"
    "${CMAKE_SOURCE_DIR}/plugin/src/test/cpp/*.h")

source_group(TREE ${CMAKE_SOURCE_DIR}/plugin/src/test/cpp PREFIX "test" FILES ${TestFiles})

if (DEFINED ENV{CLION_IDE})
    set(CATCH_CONFIG_CONSOLE_WIDTH 200 CACHE STRING "CLion Workaround" FORCE)
endif()

CPMAddPackage("gh:catchorg/Catch2@3.8.1")

add_executable(Tests ${TestFiles})
target_compile_features(Tests PRIVATE cxx_std_20)

target_include_directories(Tests PRIVATE "${CMAKE_SOURCE_DIR}/plugin/src/main/cpp")
target_sources(Tests PRIVATE "${CMAKE_SOURCE_DIR}/velocity/velocity.cpp")

target_compile_definitions(Tests PRIVATE $<TARGET_PROPERTY:${PROJECT_NAME},COMPILE_DEFINITIONS>)
target_link_libraries(Tests PRIVATE SharedCode Catch2::Catch2)
set_target_properties(Tests PROPERTIES XCODE_GENERATE_SCHEME ON)

target_compile_definitions(Tests PUBLIC
    JUCE_MODAL_LOOPS_PERMITTED=1
    RUN_PAMPLEJUCE_TESTS=1)

if (DEFINED ENV{CI})
    target_compile_definitions(Tests PUBLIC CI=1)
endif()

include(${Catch2_SOURCE_DIR}/extras/Catch.cmake)
catch_discover_tests(Tests ${DISCOVERY_MODE} "PRE_TEST")
