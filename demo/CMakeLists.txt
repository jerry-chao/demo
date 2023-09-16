cmake_minimum_required(VERSION 3.10)

project(demo)

set (EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(. SRC_LIST)

# set(CMAKE_C_COMPILER "/usr/bin/gcc")
# set(CMAKE_CXX_COMPILER "/usr/bin/g++")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-c++11-extensions -Wno-unused-value -Wparentheses -Wno-conversion -Wformat-security -pthread")
add_compile_options(-Wno-invalid-source-encoding)

include_directories (${PROJECT_SOURCE_DIR}) #指定头文件路径

message("${PROJECT_SOURCE_DIR}")

find_library(datacollect libLinuxDataCollect.so PATHS ${PROJECT_SOURCE_DIR})
if(NOT datacollect)
	message(FATAL "library not found!")
else()
	message(STATUS "DataCollect found in ${PROJECT_SOURCE_DIR}" )
endif()

find_library(traderapi libthosttraderapi_se.so PATHS ${PROJECT_SOURCE_DIR})
if(NOT traderapi)
	message(FATAL "library not found!")
else()
	message(STATUS "thosttraderapi_se found in ${PROJECT_SOURCE_DIR}" )
endif()

find_library(mduserapi libthostmduserapi_se.so PATHS ${PROJECT_SOURCE_DIR})
if(NOT mduserapi)
	message(FATAL "library not found!")
else()
	message(STATUS "thostmduserapi_se found in ${PROJECT_SOURCE_DIR}" )
endif()

# add_executable(main ${SRC_LIST})

# target_link_libraries(main ${datacollect} ${traderapi} ${mduserapi}) #链接动态库
add_executable(trade ${SRC_LIST})
target_link_libraries(trade ${datacollect} ${traderapi} ${mduserapi}) #链接动态库
