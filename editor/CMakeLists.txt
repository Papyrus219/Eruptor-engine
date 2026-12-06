
message("Setup eruptor_editor: Start")

set(ENGINE_SRC ${CMAKE_CURRENT_LIST_DIR}/src/main.cpp
               ${CMAKE_CURRENT_LIST_DIR}/src/editor.cpp)

add_executable(editor ${ENGINE_SRC})
target_include_directories(editor PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include/)
target_link_libraries(editor PUBLIC eruptor_engine eruptor_event project_compiler_warmings)
target_compile_features(editor PUBLIC cxx_std_23)

message("Setup eruptor_editor: Done")
