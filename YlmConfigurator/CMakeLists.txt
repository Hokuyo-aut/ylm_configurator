cmake_minimum_required(VERSION 3.10)

project(YlmConfigurator)

if(MSVC)
    find_package(Boost REQUIRED COMPONENTS thread json)
else()
    find_package(Boost REQUIRED)
endif()

file(GLOB_RECURSE SRC_FILES "${PROJECT_SOURCE_DIR}/src/*.cpp")

if(Boost_FOUND)
    add_library(YlmConfigurator STATIC ${SRC_FILES})

    if(WIN32)
        target_link_libraries(YlmConfigurator PRIVATE ${Boost_LIBRARIES} ws2_32)
    else()
        target_link_libraries(YlmConfigurator PRIVATE ${Boost_LIBRARIES})
    endif()

    if(MSVC)
        target_compile_definitions(YlmConfigurator PRIVATE _WIN32_WINNT=0x0601)
    endif()

    target_include_directories(YlmConfigurator PUBLIC
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/include/API
        ${PROJECT_SOURCE_DIR}/include/Data
        ${Boost_INCLUDE_DIRS}
    )
endif()

# output directory for the library
set_target_properties(YlmConfigurator PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin"
)

if(MSVC)
    add_definitions(/source-charset:utf-8)
    target_compile_options(YlmConfigurator PRIVATE /W4 /WX)
else()
    target_compile_options(YlmConfigurator PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

