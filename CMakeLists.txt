cmake_minimum_required(VERSION 3.10)

project(demo)

set (LIBRARY_DIR "${PROJECT_SOURCE_DIR}/cp")
MESSAGE(STATUS "HOME dir: ${LIBRARY_DIR}")

set (EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-c++11-extensions -Wno-unused-value -Wparentheses -Wno-conversion -Wformat-security -pthread")
add_compile_options(-Wno-invalid-source-encoding -std=c++11)

include_directories (${PROJECT_SOURCE_DIR} "/usr/local/include/" "/usr/include/") #指定头文件路径

message("${PROJECT_SOURCE_DIR}")
if(NOT APPLE)
	find_library(datacollect libLinuxDataCollect.so PATHS ${LIBRARY_DIR})
	if(NOT datacollect)
		message(FATAL " datacollect library not found!")
	else()
		message(STATUS "DataCollect found in ${LIBRARY_DIR}" )
	endif()
endif()

if(APPLE)
	find_library(traderapi thosttraderapi_se PATHS ${LIBRARY_DIR})
else()
	find_library(traderapi libthosttraderapi_se.so PATHS ${LIBRARY_DIR})
endif()
if(NOT traderapi)
	message(FATAL " traderapi library not found!")
else()
	message(STATUS "thosttraderapi_se found in ${LIBRARY_DIR}" )
endif()

if(APPLE)
	find_library(mduserapi thostmduserapi_se PATHS ${LIBRARY_DIR})
else()
	find_library(mduserapi libthostmduserapi_se.so PATHS ${LIBRARY_DIR})
endif()

if(NOT mduserapi)
	message(FATAL " mduserapi library not found!")
else()
	message(STATUS "thostmduserapi_se found in ${LIBRARY_DIR}" )
endif()

# Find and link spdlog and fmt libraries
find_package(PkgConfig REQUIRED)
pkg_check_modules(spdlog REQUIRED spdlog)

# Define source files for common library
set(COMMON_SOURCES 
    cSimpleHandler.cpp
    getconfig.cpp
    globals.cpp
    stdafx.cpp
    traderApi.cpp
    traderHandler.cpp
    traderSpi.cpp
)

# Create a library for common code
add_library(trading_common ${COMMON_SOURCES})

# Define source files for main application
set(MAIN_SOURCES 
    trade.cpp
)

add_executable(trade ${MAIN_SOURCES})
if(APPLE)
    target_link_libraries(trade trading_common ${traderapi} ${mduserapi} ${spdlog_LDFLAGS})
else()
    target_link_libraries(trade trading_common ${datacollect} ${traderapi} ${mduserapi} ${spdlog_LDFLAGS})
endif()

# Add test executables
add_executable(test_basic_trading test_basic_trading.cpp)
add_executable(test_abnormal_monitoring test_abnormal_monitoring.cpp)
add_executable(test_threshold_management test_threshold_management.cpp)
add_executable(test_error_prevention test_error_prevention.cpp)
add_executable(test_emergency_handling test_emergency_handling.cpp)
add_executable(test_log_recording test_log_recording.cpp)

# Link test executables
foreach(TEST_TARGET test_basic_trading test_abnormal_monitoring test_threshold_management test_error_prevention test_emergency_handling test_log_recording)
    if(APPLE)
        target_link_libraries(${TEST_TARGET} trading_common ${traderapi} ${mduserapi} ${spdlog_LDFLAGS})
    else()
        target_link_libraries(${TEST_TARGET} trading_common ${datacollect} ${traderapi} ${mduserapi} ${spdlog_LDFLAGS})
    endif()
endforeach()