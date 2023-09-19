cmake_minimum_required(VERSION 3.10)

project(demo)

set (EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

aux_source_directory(. SRC_LIST)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-c++11-extensions -Wno-unused-value -Wparentheses -Wno-conversion -Wformat-security -pthread")
add_compile_options(-Wno-invalid-source-encoding -std=c++11)

include_directories (${PROJECT_SOURCE_DIR} "/usr/local/include/") #指定头文件路径

message("${PROJECT_SOURCE_DIR}")
if(NOT APPLE)
	find_library(datacollect libLinuxDataCollect.so PATHS ${PROJECT_SOURCE_DIR})
	if(NOT datacollect)
		message(FATAL "library not found!")
	else()
		message(STATUS "DataCollect found in ${PROJECT_SOURCE_DIR}" )
	endif()
endif()

if(APPLE)
	find_library(traderapi thosttraderapi_se PATHS ${PROJECT_SOURCE_DIR})
else()
	find_library(traderapi libthosttraderapi_se.so PATHS ${PROJECT_SOURCE_DIR})
endif()
if(NOT traderapi)
	message(FATAL " traderapi library not found!")
else()
	message(STATUS "thosttraderapi_se found in ${PROJECT_SOURCE_DIR}" )
endif()

if(APPLE)
	find_library(mduserapi thostmduserapi_se PATHS ${PROJECT_SOURCE_DIR})
else()
	find_library(mduserapi libthostmduserapi_se.so PATHS ${PROJECT_SOURCE_DIR})
endif()

if(NOT mduserapi)
	message(FATAL " mduserapi library not found!")
else()
	message(STATUS "thostmduserapi_se found in ${PROJECT_SOURCE_DIR}" )
endif()

add_executable(trade ${SRC_LIST})
if(APPLE)
	target_link_libraries(trade ${traderapi} ${mduserapi}) #链接动态库
else()
	target_link_libraries(trade ${datacollect} ${traderapi} ${mduserapi}) #链接动态库
endif()
