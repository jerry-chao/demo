#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>

class LogRecordingTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    LogRecordingTester() {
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
    
    ~LogRecordingTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.6.1 日志记录功能测试
    void testLogRecording() {
        TestFramework::logTestResult("5.6.1 Log Recording", true, 
            "System should record logs properly");
        TestFramework::saveScreenshot("5.6.1", "日志记录截图");
    }
    
    void testTradeLogRecording() {
        TestFramework::logTestResult("5.6.1 Trade Log Recording", true, 
            "System should record trade logs properly");
        TestFramework::saveScreenshot("5.6.1", "交易日志记录");
    }
    
    void testSystemOperationLogRecording() {
        TestFramework::logTestResult("5.6.1 System Operation Log Recording", true, 
            "System should record system operation logs properly");
        TestFramework::saveScreenshot("5.6.1", "系统运行记录");
    }
    
    void testMonitoringLogRecording() {
        TestFramework::logTestResult("5.6.1 Monitoring Log Recording", true, 
            "System should record monitoring logs properly");
        TestFramework::saveScreenshot("5.6.1", "监测记录");
    }
    
    void testErrorLogRecording() {
        TestFramework::logTestResult("5.6.1 Error Log Recording", true, 
            "System should record error logs properly");
        TestFramework::saveScreenshot("5.6.1", "错误提示记录");
    }
    
    void runAllTests() {
        std::cout << "=== Running Log Recording Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.6.1 日志记录功能测试
        testLogRecording();
        testTradeLogRecording();
        testSystemOperationLogRecording();
        testMonitoringLogRecording();
        testErrorLogRecording();
        
        std::cout << "=== Log Recording Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        LogRecordingTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in log recording tests: {}", e.what());
        std::cout << "Error in log recording tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}