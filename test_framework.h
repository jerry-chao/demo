#pragma once

#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
#include <chrono>
#include <ctime>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"
#include <future>
#include <thread>
#include <iostream>
#include <fstream>
#include <string>

class TestFramework {
public:
    static void logTestResult(const std::string& testName, bool passed, const std::string& details = "") {
        std::string status = passed ? "PASS" : "FAIL";
        XLOG_INFO("TEST [{}]: {} - {}", testName, status, details);
        std::cout << "TEST [" << testName << "]: " << status << " - " << details << std::endl;
    }
    
    static void saveScreenshot(const std::string& testName, const std::string& description) {
        // In a real implementation, this would capture and save actual screenshots
        // For now, we'll just log that a screenshot should be taken
        XLOG_INFO("SCREENSHOT NEEDED for [{}] - {}", testName, description);
        std::cout << "SCREENSHOT NEEDED for [" << testName << "] - " << description << std::endl;
    }
    
    static void waitForUserInput(const std::string& message) {
        std::cout << message << " Press Enter to continue..." << std::endl;
        std::cin.get();
    }
};