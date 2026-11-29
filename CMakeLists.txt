cmake_minimum_required(VERSION 3.20)
project(leviathan LANGUAGES CXX)

set(PROJECT_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 26)

set(LIBRARY_OUTPUT_DIRECTORY ${PROJECT_ROOT_PATH}/lib)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_ROOT_PATH}/bin)

set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -freflection -Wno-unused -fcontracts")
set(CMAKE_CXX_FLAGS_RELEASE " -O3 -freflection -Wno-unused -fcontracts")

include_directories(${PROJECT_ROOT_PATH})

# Some third party libraries which are head-only

add_executable(main main.cpp)
target_link_libraries(main PRIVATE "-lstdc++exp")

set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
endif()

# 引入本地 Catch2 v3 源码
include_directories(${PROJECT_ROOT_PATH}/third_part/Catch2)
add_subdirectory(third_part/Catch2 EXCLUDE_FROM_ALL)

function(scan_test_dir dir_path)
    if(NOT BUILD_TESTING)
        message(STATUS "[scan_test_dir] BUILD_TESTING=OFF skip: ${dir_path}")
        return()
    endif()

    set(options RECURSE)
    set(oneValueArgs "")
    set(multiValueArgs "")
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    set(abs_dir "${CMAKE_CURRENT_SOURCE_DIR}/${dir_path}")
    if(NOT EXISTS "${abs_dir}")
        message(WARNING "[scan_test_dir] directory not exists: ${abs_dir}")
        return()
    endif()

    if(ARG_RECURSE)
        file(GLOB_RECURSE test_srcs CONFIGURE_DEPENDS "${abs_dir}/*_test.cpp")
    else()
        file(GLOB test_srcs CONFIGURE_DEPENDS "${abs_dir}/*_test.cpp")
    endif()

    list(LENGTH test_srcs cnt)
    message(STATUS "[scan_test_dir] scan ${abs_dir}, RECURSE=${ARG_RECURSE}, found ${cnt} test files")
    
    foreach(src IN LISTS test_srcs)
        get_filename_component(test_name "${src}" NAME_WE)
        add_executable(${test_name} ${src})
        target_link_libraries(${test_name} PRIVATE Catch2::Catch2WithMain)
        add_test(NAME ${test_name} COMMAND ${test_name})
        message(STATUS "    -> test: ${test_name} target: ${test_name}")
    endforeach()
endfunction()


# ========= 在这里注册测试目录 =========
scan_test_dir(leviathan/collections RECURSE)
scan_test_dir(leviathan/config_parser RECURSE)
# scan_test_dir(utils)
# scan_test_dir(avl RECURSE)
