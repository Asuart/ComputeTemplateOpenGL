file(GLOB_RECURSE _source_list "*.c" "*.cpp" "*.h" "*.hpp" "../dependencies/glad/src/glad.c")
file(GLOB_RECURSE _shaders "../resources/shaders/*.glsl")

add_executable(ComputeProgram ${_source_list} ${_shaders})

target_include_directories(ComputeProgram PUBLIC "${glm_SOURCE_DIR}/")
target_include_directories(ComputeProgram PUBLIC "${stb_SOURCE_DIR}/")
target_include_directories(ComputeProgram PUBLIC "${ASSIMP_INCLUDE_DIRS}")
target_include_directories(ComputeProgram PUBLIC "${CMAKE_SOURCE_DIR}/dependencies/glad/include/")
target_include_directories(ComputeProgram PUBLIC "${SDL2_SOURCE_DIR}/include/")
target_include_directories(ComputeProgram PUBLIC "${imgui_SOURCE_DIR}/")
target_include_directories(ComputeProgram PUBLIC "${imgui_SOURCE_DIR}/backends/")

target_link_libraries(ComputeProgram PUBLIC SDL2::SDL2)
target_link_libraries(ComputeProgram PUBLIC assimp)
target_link_libraries(ComputeProgram PUBLIC stb)
target_link_libraries(ComputeProgram PUBLIC glslang)
target_link_libraries(ComputeProgram PUBLIC SPIRV)
target_link_libraries(ComputeProgram PUBLIC glslang::glslang-default-resource-limits)
target_link_libraries(ComputeProgram PUBLIC imgui)

foreach(_source IN ITEMS ${_source_list})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}/source" "" _group_path "${_source_path}")
    string(REPLACE "../" "" _group_path "${_group_path}")
    string(REPLACE "../../" "" _group_path "${_group_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()

set_target_properties(ComputeProgram PROPERTIES RESOURCE _shaders)

foreach(_shader IN ITEMS ${_shaders})
    source_group("Resources/Shaders" FILES ${_shader})
    message("Found shader: ${_shader}")
endforeach()

if (MSVC)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT PixieEngineEditor)
endif()

set(SHADER_SOURCE_DIR "${CMAKE_SOURCE_DIR}/resources/")
set(SHADER_DESTINATION_DIR "$<TARGET_FILE_DIR:ComputeProgram>/resources/")

add_custom_command(
    TARGET ComputeProgram
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different 
    "${SHADER_SOURCE_DIR}" 
    "${SHADER_DESTINATION_DIR}"
    COMMENT "Copying Resources"
)
