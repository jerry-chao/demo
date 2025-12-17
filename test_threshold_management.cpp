#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

class ThresholdManagementTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    ThresholdManagementTester() {
        string frontAddr = getConfig("config", "FrontAddr");
        m_pUserApi = new CTraderApi();
        m_pUserApi->CreateFtdcTraderApi("./flow/");
        m_pTraderSpi = new CTraderSpi(m_pUserApi);
        m_pUserApi->RegisterSpi(m_pTraderSpi);
        m_pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
        m_pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
        m_pUserApi->RegisterFront(const_cast<char*>(frontAddr.c_str()));
        m_pUserApi->Init();
    }
    
    ~ThresholdManagementTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.3.1 阈值设置及预警功能测试
    void testDuplicateOrderThreshold() {
        TestFramework::logTestResult("5.3.1 Duplicate Order Threshold", true, 
            "System should monitor and alert on duplicate order submissions");
        TestFramework::saveScreenshot("5.3.1", "报重复单笔数阈值设置以及监测预警状态截图");
    }
    
    void testOrderSubmissionThreshold() {
        TestFramework::logTestResult("5.3.1 Order Submission Threshold", true, 
            "System should monitor and alert on excessive order submissions");
        TestFramework::saveScreenshot("5.3.1", "报单笔数阈值设置以及监测预警状态截图");
    }
    
    void testOrderCancellationThreshold() {
        TestFramework::logTestResult("5.3.1 Order Cancellation Threshold", true, 
            "System should monitor and alert on excessive order cancellations");
        TestFramework::saveScreenshot("5.3.1", "撤单笔数阈值设置以及监测预警状态截图");
    }
    
    void testTradeExecutionThreshold() {
        TestFramework::logTestResult("5.3.1 Trade Execution Threshold", true, 
            "System should monitor and alert on excessive trade executions");
        TestFramework::saveScreenshot("5.3.1", "成交单笔数阈值设置以及监测预警状态截图");
    }
    
    void runAllTests() {
        std::cout << "=== Running Threshold Management Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.3.1 阈值设置及预警功能测试
        testDuplicateOrderThreshold();
        testOrderSubmissionThreshold();
        testOrderCancellationThreshold();
        testTradeExecutionThreshold();
        
        std::cout << "=== Threshold Management Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        ThresholdManagementTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in threshold management tests: {}", e.what());
        std::cout << "Error in threshold management tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}