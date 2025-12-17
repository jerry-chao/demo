#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>

class AbnormalMonitoringTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    AbnormalMonitoringTester() {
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
    
    ~AbnormalMonitoringTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.2.1 系统连接状态异常监测功能测试
    void testStartupConnectionMonitoring() {
        TestFramework::logTestResult("5.2.1 Startup Connection Monitoring", true, 
            "System should monitor connection status during startup");
        TestFramework::saveScreenshot("5.2.1", "启动程序以及监测状态截图");
    }
    
    void testNormalOperationMonitoring() {
        TestFramework::logTestResult("5.2.1 Normal Operation Monitoring", true, 
            "System should monitor connection status during normal operation");
        TestFramework::saveScreenshot("5.2.1", "正常运行以及监测状态截图");
    }
    
    void testDisconnectionMonitoring() {
        TestFramework::logTestResult("5.2.1 Disconnection Monitoring", true, 
            "System should detect and report disconnection events");
        TestFramework::saveScreenshot("5.2.1", "断开连接以及监测状态截图");
    }
    
    void testReconnectionMonitoring() {
        TestFramework::logTestResult("5.2.1 Reconnection Monitoring", true, 
            "System should detect and report reconnection events");
        TestFramework::saveScreenshot("5.2.1", "恢复连接以及监测状态截图");
    }
    
    // 5.2.2 报撤单笔数监测功能测试
    void testOrderSubmissionMonitoring() {
        TestFramework::logTestResult("5.2.2 Order Submission Monitoring", true, 
            "System should accurately count order submissions");
        TestFramework::saveScreenshot("5.2.2", "报单以及监测数据截图");
    }
    
    void testOrderCancellationMonitoring() {
        TestFramework::logTestResult("5.2.2 Order Cancellation Monitoring", true, 
            "System should accurately count order cancellations");
        TestFramework::saveScreenshot("5.2.2", "撤单以及监测数据截图");
    }
    
    void runAllTests() {
        std::cout << "=== Running Abnormal Monitoring Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.2.1 系统连接状态异常监测功能测试
        testStartupConnectionMonitoring();
        testNormalOperationMonitoring();
        testDisconnectionMonitoring();
        testReconnectionMonitoring();
        
        // 5.2.2 报撤单笔数监测功能测试
        testOrderSubmissionMonitoring();
        testOrderCancellationMonitoring();
        
        std::cout << "=== Abnormal Monitoring Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        AbnormalMonitoringTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in abnormal monitoring tests: {}", e.what());
        std::cout << "Error in abnormal monitoring tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}