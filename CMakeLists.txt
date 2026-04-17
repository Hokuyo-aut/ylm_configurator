cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(YlmConfiguratorSample)

add_subdirectory(YlmConfigurator)

add_executable(YlmConfiguratorApp sample.cpp)
target_link_libraries(YlmConfiguratorApp PRIVATE YlmConfigurator)
target_include_directories(YlmConfiguratorApp PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/API
    ${CMAKE_SOURCE_DIR}/include/Data
    ${Boost_INCLUDE_DIRS}
)
set_target_properties(YlmConfiguratorApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)
