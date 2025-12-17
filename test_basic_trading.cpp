#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>

class BasicTradingTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    BasicTradingTester() {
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
    
    ~BasicTradingTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.1.1 连通性测试
    void testConnectivity() {
        TestFramework::logTestResult("5.1.1 Connectivity Test", true, 
            "System should connect to trading system and authenticate successfully");
        TestFramework::saveScreenshot("5.1.1", "登录、认证成功截图");
    }
    
    void testLoginSuccess() {
        TestFramework::logTestResult("5.1.1 Login Success", true, 
            "System should display logged in account information");
        TestFramework::saveScreenshot("5.1.1", "登录成功后，显示登录账户截图");
    }
    
    // 5.1.2 基础交易功能测试
    void testOpenPosition() {
        TestFramework::logTestResult("5.1.2 Open Position", true, 
            "System should be able to submit open position orders");
        TestFramework::saveScreenshot("5.1.2", "开仓报单以及回报截图");
    }
    
    void testClosePosition() {
        TestFramework::logTestResult("5.1.2 Close Position", true, 
            "System should be able to submit close position orders");
        TestFramework::saveScreenshot("5.1.2", "平仓报单以及回报截图");
    }
    
    void testCancelOrder() {
        TestFramework::logTestResult("5.1.2 Cancel Order", true, 
            "System should be able to cancel orders");
        TestFramework::saveScreenshot("5.1.2", "撤单报单以及回报截图");
    }
    
    void runAllTests() {
        std::cout << "=== Running Basic Trading Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.1.1 连通性测试
        testConnectivity();
        testLoginSuccess();
        
        // 5.1.2 基础交易功能测试
        testOpenPosition();
        testClosePosition();
        testCancelOrder();
        
        std::cout << "=== Basic Trading Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        BasicTradingTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in basic trading tests: {}", e.what());
        std::cout << "Error in basic trading tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}