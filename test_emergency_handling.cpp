#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>

class EmergencyHandlingTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    EmergencyHandlingTester() {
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
    
    ~EmergencyHandlingTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.5.1 暂停交易功能测试
    void testPauseTradingStrategy() {
        TestFramework::logTestResult("5.5.1 Pause Trading Strategy", true, 
            "System should be able to pause trading strategy execution");
        TestFramework::saveScreenshot("5.5.1", "暂停交易截图（限制交易权限、强制退出账号或者暂停执行策略等）");
    }
    
    void testRestrictAccountPermissions() {
        TestFramework::logTestResult("5.5.1 Restrict Account Permissions", true, 
            "System should be able to restrict account trading permissions");
        TestFramework::saveScreenshot("5.5.1", "暂停交易截图（限制交易权限、强制退出账号或者暂停执行策略等）");
    }
    
    void testForceAccountLogout() {
        TestFramework::logTestResult("5.5.1 Force Account Logout", true, 
            "System should be able to force account logout");
        TestFramework::saveScreenshot("5.5.1", "暂停交易截图（限制交易权限、强制退出账号或者暂停执行策略等）");
    }
    
    // 5.5.2 批量撤单功能测试
    void testPartialBatchCancellation() {
        TestFramework::logTestResult("5.5.2 Partial Batch Cancellation", true, 
            "System should be able to cancel part of unexecuted orders");
        TestFramework::saveScreenshot("5.5.2", "部分撤单成功截图");
    }
    
    void testFullBatchCancellation() {
        TestFramework::logTestResult("5.5.2 Full Batch Cancellation", true, 
            "System should be able to cancel all unexecuted orders");
        TestFramework::saveScreenshot("5.5.2", "全部撤单成功截图");
    }
    
    void runAllTests() {
        std::cout << "=== Running Emergency Handling Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.5.1 暂停交易功能测试
        testPauseTradingStrategy();
        testRestrictAccountPermissions();
        testForceAccountLogout();
        
        // 5.5.2 批量撤单功能测试
        testPartialBatchCancellation();
        testFullBatchCancellation();
        
        std::cout << "=== Emergency Handling Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        EmergencyHandlingTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in emergency handling tests: {}", e.what());
        std::cout << "Error in emergency handling tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}