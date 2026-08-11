file(GLOB_RECURSE AssetFiles CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/plugin/src/main/res/*")
list(FILTER AssetFiles EXCLUDE REGEX "/\\.DS_Store$|/\\.gitkeep$|README\\.md$")

juce_add_binary_data(Assets SOURCES ${AssetFiles})
set_target_properties(Assets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)
