cmake_policy(SET CMP0135 NEW)

include(FetchContent)
include(${CMAKE_SOURCE_DIR}/cmake/modules/libs_maker.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/modules/shader.cmake)

set(ERUPTOR_SHADER_DIR_PATH "" CACHE PATH "Path to compiled shader files.")

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

FetchContent_Declare( vmahpp
                      URL      https://github.com/YaaZ/VulkanMemoryAllocator-Hpp/releases/download/v3.3.0%2B3/VulkanMemoryAllocator-Hpp-3.3.0.tar.gz
                      URL_HASH SHA256=8c2a0573babe1f86f3241d12b4c9df40bb944649b7f4239c1c611797f8af6cd5)

FetchContent_MakeAvailable(vmahpp)

add_library(project_compiler_warmings INTERFACE)
target_compile_options(project_compiler_warmings INTERFACE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
)

set(HARDWARE_SRC ${CMAKE_CURRENT_LIST_DIR}/src/hardware/hardware.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/core.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/device.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/window.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/swapchain.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/uniform_buffers.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/pipelines.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/command_manager.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/vma.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/utilities.cpp

                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/resources/resource_manager.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/resources/texture.cpp
                 ${CMAKE_CURRENT_LIST_DIR}/src/hardware/resources/push_constant.cpp
)

set(EVENT_SRC ${CMAKE_CURRENT_LIST_DIR}/src/event/event_manager.cpp
              ${CMAKE_CURRENT_LIST_DIR}/src/event/event_listener.cpp
)

Make_library(TARGET eruptor_event
LIBRARIES_TO_LINK_PUB project_compiler_warmings
SOURCES EVENT_SRC
COMPILATION_FEATURES cxx_std_23)

Make_library(TARGET eruptor_hardware
SOURCES HARDWARE_SRC
LIBRARIES_TO_LINK_PUB Vulkan::Vulkan glm::glm glfw VulkanMemoryAllocator-Hpp::VulkanMemoryAllocator-Hpp
LIBRARIES_TO_LINK_PRIV eruptor_event project_compiler_warmings
COMPILATION_FEATURES cxx_std_23)

add_dependencies(eruptor_hardware opaque_shader debug_shader text_shader light_source_shader)
target_include_directories(eruptor_hardware PUBLIC ${vmahpp_SOURCE_DIR})
target_include_directories(eruptor_hardware PUBLIC ${vmahpp_SOURCE_DIR}/include)
target_compile_definitions(eruptor_hardware PRIVATE SHADERS_DIR="${ERUPTOR_SHADER_DIR_PATH}")

add_slang_shader_target(opaque_shader SOURCES ${CMAKE_CURRENT_LIST_DIR}/shaders_src/opaque.slang)
add_slang_shader_target(debug_shader SOURCES ${CMAKE_CURRENT_LIST_DIR}/shaders_src/debug.slang)
add_slang_shader_target(text_shader SOURCES ${CMAKE_CURRENT_LIST_DIR}/shaders_src/text.slang)
add_slang_shader_target(light_source_shader SOURCES ${CMAKE_CURRENT_LIST_DIR}/shaders_src/light_source.slang)
