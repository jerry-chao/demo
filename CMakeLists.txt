cmake_minimum_required(VERSION 3.10)

project(demo)

set (EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(. SRC_LIST)

set(CMAKE_C_COMPILER "/usr/bin/gcc")
set(CMAKE_CXX_COMPILER "/usr/bin/g++")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-c++11-extensions -Wno-unused-value -Wparentheses -Wnull-conversion -Wformat-security")
add_compile_options(-Wno-invalid-source-encoding -ferror-limit=10)

include_directories (${PROJECT_SOURCE_DIR}/include) #指定头文件路径

message("${PROJECT_SOURCE_DIR}")

find_library(traderapi thosttraderapi_se.so PATHS ${PROJECT_SOURCE_DIR}/dll)
find_library(mduserapi thostmduserapi_se.so PATHS ${PROJECT_SOURCE_DIR}/dll)
file(GLOB_RECURSE GT_LIB ${PROJECT_SOURCE_DIR}/dll/*.so)
if(NOT traderapi)
	message(FATAL "library not found!")
else()
	message(STATUS "thosttraderapi_se.so found in ${libvar}" )
endif()

if(NOT mduserapi)
	message(FATAL "library not found!")
else()
	message(STATUS "thostmduserapi_se.so found in ${libvar}" )
endif()

add_executable(main ${SRC_LIST})

target_link_libraries(main ${GT_LIB}) #链接动态库
