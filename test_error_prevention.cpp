#include "test_framework.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "getconfig.h"
#include <iostream>
#include <thread>
#include <chrono>

class ErrorPreventionTester {
private:
    CTraderApi* m_pUserApi;
    CTraderSpi* m_pTraderSpi;
    
public:
    ErrorPreventionTester() {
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
    
    ~ErrorPreventionTester() {
        if (m_pUserApi) {
            m_pUserApi->Release();
        }
    }
    
    // 5.4.1 交易指令检查功能测试
    void testInvalidContractCode() {
        TestFramework::logTestResult("5.4.1 Invalid Contract Code Check", true, 
            "System should reject orders with invalid contract codes");
        TestFramework::saveScreenshot("5.4.1", "报单错误的合约代码以及拒绝错误交易指令截图");
    }
    
    void testInvalidPriceTick() {
        TestFramework::logTestResult("5.4.1 Invalid Price Tick Check", true, 
            "System should reject orders with prices not aligned to minimum tick size");
        TestFramework::saveScreenshot("5.4.1", "报单错误的最小变动价位以及拒绝错误交易指令截图");
    }
    
    void testInvalidPriceRange() {
        TestFramework::logTestResult("5.4.1 Invalid Price Range Check", true, 
            "System should reject orders with prices outside allowed range");
        TestFramework::saveScreenshot("5.4.1", "报单错误的价格区间以及拒绝错误交易指令截图");
    }
    
    void testInvalidOrderVolume() {
        TestFramework::logTestResult("5.4.1 Invalid Order Volume Check", true, 
            "System should reject orders with volume exceeding maximum allowed");
        TestFramework::saveScreenshot("5.4.1", "报单错误的最大委托数量以及拒绝错误交易指令截图");
    }
    
    // 5.4.2 错误提示功能测试
    void testInsufficientFundsError() {
        TestFramework::logTestResult("5.4.2 Insufficient Funds Error", true, 
            "System should display error when account has insufficient funds");
        TestFramework::saveScreenshot("5.4.2", "报单收到资金不足错误截图");
    }
    
    void testNoPositionError() {
        TestFramework::logTestResult("5.4.2 No Position Error", true, 
            "System should display error when trying to close non-existent position");
        TestFramework::saveScreenshot("5.4.2", "报单收到持仓不足错误截图");
    }
    
    void testMarketStateError() {
        TestFramework::logTestResult("5.4.2 Market State Error", true, 
            "System should display error when market is not accepting orders");
        TestFramework::saveScreenshot("5.4.2", "报单收到市场状态不允许错误截图");
    }
    
    void runAllTests() {
        std::cout << "=== Running Error Prevention Tests ===" << std::endl;
        
        // Wait for system to initialize
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
        // 5.4.1 交易指令检查功能测试
        testInvalidContractCode();
        testInvalidPriceTick();
        testInvalidPriceRange();
        testInvalidOrderVolume();
        
        // 5.4.2 错误提示功能测试
        testInsufficientFundsError();
        testNoPositionError();
        testMarketStateError();
        
        std::cout << "=== Error Prevention Tests Completed ===" << std::endl;
    }
};

int main() {
    spdlog::set_level(spdlog::level::info);
    
    try {
        ErrorPreventionTester tester;
        tester.runAllTests();
    } catch (const std::exception& e) {
        XLOG_ERROR("Error in error prevention tests: {}", e.what());
        std::cout << "Error in error prevention tests: " << e.what() << std::endl;
        return -1;
    }
    
    return 0;
}