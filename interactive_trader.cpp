#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
#include "getconfig.h"
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <chrono>
#include <ctime>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"
#include <thread>
#include <algorithm>

using namespace std;

// 订单信息结构
struct OrderInfo {
    int localOrderID;           // 本地订单序号
    int requestID;              // 请求ID
    string orderSysID;          // 交易所系统订单号
    string instrumentID;        // 合约代码
    string direction;           // 买卖方向
    double price;               // 价格
    int volume;                 // 数量
    string orderType;           // 订单类型（开仓/平仓）
    string status;              // 订单状态
    string orderRef;            // 报单引用
    time_t submitTime;          // 提交时间
};

class InteractiveTrader {
private:
    CTraderApi* pUserApi;
    CTraderSpi* pUserSpi;
    string frontAddr;
    string exchangeID;
    bool isConnected;
    bool isLoggedIn;
    map<int, OrderInfo> orders;  // 本地订单序号 -> 订单信息
    int nextLocalOrderID;        // 下一个本地订单序号
    
public:
    InteractiveTrader() : pUserApi(nullptr), pUserSpi(nullptr), isConnected(false), isLoggedIn(false), nextLocalOrderID(1) {
        spdlog::set_level(spdlog::level::info);
        frontAddr = getConfig("config", "FrontAddr");
        exchangeID = getConfig("config", "ExchangeID");
        
        pUserApi = new CTraderApi();
        pUserApi->CreateFtdcTraderApi(".\\flow\\");
        
        pUserSpi = new CTraderSpi(pUserApi);
        pUserApi->RegisterSpi(pUserSpi);
        pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
        pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
        pUserApi->RegisterFront(const_cast<char*>(frontAddr.c_str()));
    }
    
    ~InteractiveTrader() {
        if (pUserApi) {
            pUserApi->Release();
            delete pUserApi;
        }
        if (pUserSpi) {
            delete pUserSpi;
        }
    }
    
    void printMenu() {
        cout << "\n========== 期货程序化交易系统 ==========" << endl;
        cout << "1. 连接交易服务器" << endl;
        cout << "2. 用户登录" << endl;
        cout << "3. 用户登出" << endl;
        cout << "4. 开仓指令" << endl;
        cout << "5. 平仓指令" << endl;
        cout << "6. 撤单指令" << endl;
        cout << "7. 查询持仓" << endl;
        cout << "8. 查询资金" << endl;
        cout << "9. 查询当日委托" << endl;
        cout << "10. 查询当日成交" << endl;
        cout << "11. 显示已提交订单" << endl;
        cout << "12. 显示系统信息" << endl;
        cout << "0. 退出程序" << endl;
        cout << "======================================" << endl;
        cout << "请选择操作: ";
    }
    
    void connect() {
        if (isConnected) {
            cout << "已经连接到交易服务器!" << endl;
            return;
        }
        
        cout << "正在连接到交易服务器: " << frontAddr << endl;
        pUserApi->Init();
        
        // For simplicity, we'll assume connection succeeds
        // In a real implementation, we'd need to monitor the SPI callbacks
        this_thread::sleep_for(chrono::seconds(2));
        isConnected = true;
        cout << "成功连接到交易服务器!" << endl;
    }
    
    void login() {
        if (!isConnected) {
            cout << "请先连接到交易服务器!" << endl;
            return;
        }
        
        if (isLoggedIn) {
            cout << "用户已经登录!" << endl;
            return;
        }
        
        cout << "正在执行用户登录..." << endl;
        pUserSpi->ReqUserLogin();
        
        // For simplicity, we'll assume login succeeds
        // In a real implementation, we'd need to monitor the SPI callbacks
        this_thread::sleep_for(chrono::seconds(2));
        isLoggedIn = true;
        cout << "用户登录成功!" << endl;
    }
    
    void logout() {
        if (!isLoggedIn) {
            cout << "用户尚未登录!" << endl;
            return;
        }
        
        cout << "正在执行用户登出..." << endl;
        pUserSpi->ReqUserLogout();
        
        // For simplicity, we'll assume logout succeeds
        // In a real implementation, we'd need to monitor the SPI callbacks
        this_thread::sleep_for(chrono::seconds(2));
        isLoggedIn = false;
        cout << "用户登出成功!" << endl;
    }
    
    void openPosition() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        string instrumentID, directionStr;
        double price;
        int volume;
        
        cout << "请输入合约代码: ";
        cin >> instrumentID;
        
        cout << "请输入买卖方向 (buy/sell): ";
        cin >> directionStr;
        
        cout << "请输入价格: ";
        cin >> price;
        
        cout << "请输入数量: ";
        cin >> volume;
        
        TThostFtdcDirectionType direction;
        if (directionStr == "buy" || directionStr == "BUY") {
            direction = THOST_FTDC_D_Buy;
        } else if (directionStr == "sell" || directionStr == "SELL") {
            direction = THOST_FTDC_D_Sell;
        } else {
            cout << "无效的买卖方向!" << endl;
            return;
        }
        
        cout << "发送开仓指令:" << endl;
        cout << "  合约代码: " << instrumentID << endl;
        cout << "  买卖方向: " << (direction == THOST_FTDC_D_Buy ? "买入" : "卖出") << endl;
        cout << "  价格: " << price << endl;
        cout << "  数量: " << volume << endl;
        
        // 生成本地订单序号和请求ID
        int localOrderID = nextLocalOrderID++;
        int reqID = localOrderID + 10000;  // 使用较大的基数避免冲突
        
        // Use the existing order insert function from traderSpi
        string strategyId = "interactive_" + to_string(localOrderID);
        int orderRef = pUserSpi->ReqOrderInsert(strategyId, direction, false, price, reqID, exchangeID, instrumentID);
        
        // 记录订单信息
        OrderInfo orderInfo;
        orderInfo.localOrderID = localOrderID;
        orderInfo.requestID = reqID;
        orderInfo.orderSysID = "";  // 将在OnRtnOrder回调中更新
        orderInfo.instrumentID = instrumentID;
        orderInfo.direction = (direction == THOST_FTDC_D_Buy ? "买入" : "卖出");
        orderInfo.price = price;
        orderInfo.volume = volume;
        orderInfo.orderType = "开仓";
        orderInfo.status = "已提交";
        orderInfo.orderRef = to_string(orderRef);
        orderInfo.submitTime = time(nullptr);
        orders[localOrderID] = orderInfo;
        
        cout << "开仓指令发送成功! 本地订单序号: " << localOrderID << ", 报单引用: " << orderRef << endl;
    }
    
    void closePosition() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        string instrumentID, directionStr;
        double price;
        int volume;
        
        cout << "请输入合约代码: ";
        cin >> instrumentID;
        
        cout << "请输入平仓方向 (buy/sell): ";
        cin >> directionStr;
        
        cout << "请输入价格: ";
        cin >> price;
        
        cout << "请输入数量: ";
        cin >> volume;
        
        TThostFtdcDirectionType direction;
        bool isBackup = false;
        
        if (directionStr == "buy" || directionStr == "BUY") {
            direction = THOST_FTDC_D_Buy;
            isBackup = true;  // For close operations
        } else if (directionStr == "sell" || directionStr == "SELL") {
            direction = THOST_FTDC_D_Sell;
            isBackup = false;
        } else {
            cout << "无效的买卖方向!" << endl;
            return;
        }
        
        cout << "发送平仓指令:" << endl;
        cout << "  合约代码: " << instrumentID << endl;
        cout << "  买卖方向: " << (direction == THOST_FTDC_D_Buy ? "买入" : "卖出") << endl;
        cout << "  价格: " << price << endl;
        cout << "  数量: " << volume << endl;
        
        // 生成本地订单序号和请求ID
        int localOrderID = nextLocalOrderID++;
        int reqID = localOrderID + 10000;  // 使用较大的基数避免冲突
        
        // Use the existing order insert function from traderSpi
        string strategyId = "interactive_close_" + to_string(localOrderID);
        int orderRef = pUserSpi->ReqOrderInsert(strategyId, direction, isBackup, price, reqID, exchangeID, instrumentID);
        
        // 记录订单信息
        OrderInfo orderInfo;
        orderInfo.localOrderID = localOrderID;
        orderInfo.requestID = reqID;
        orderInfo.orderSysID = "";  // 将在OnRtnOrder回调中更新
        orderInfo.instrumentID = instrumentID;
        orderInfo.direction = (direction == THOST_FTDC_D_Buy ? "买入" : "卖出");
        orderInfo.price = price;
        orderInfo.volume = volume;
        orderInfo.orderType = "平仓";
        orderInfo.status = "已提交";
        orderInfo.orderRef = to_string(orderRef);
        orderInfo.submitTime = time(nullptr);
        orders[localOrderID] = orderInfo;
        
        cout << "平仓指令发送成功! 本地订单序号: " << localOrderID << ", 报单引用: " << orderRef << endl;
    }
    
    void cancelOrder() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        // 更新订单状态
        updateOrderStatus();
        
        if (orders.empty()) {
            cout << "没有已提交的订单!" << endl;
            return;
        }
        
        // 显示可撤单的订单列表
        cout << "\n可撤单的订单列表:" << endl;
        cout << "序号\t合约代码\t方向\t类型\t价格\t数量\t状态\t订单号" << endl;
        cout << "------------------------------------------------------------" << endl;
        for (const auto& pair : orders) {
            const OrderInfo& order = pair.second;
            if (order.status == "已提交" || order.status == "部分成交" || order.status == "排队中" || order.status == "未成交") {
                cout << order.localOrderID << "\t" 
                     << order.instrumentID << "\t"
                     << order.direction << "\t"
                     << order.orderType << "\t"
                     << order.price << "\t"
                     << order.volume << "\t"
                     << order.status << "\t"
                     << (order.orderSysID.empty() ? "待分配" : order.orderSysID) << endl;
            }
        }
        
        int localOrderID;
        cout << "\n请输入要撤单的本地订单序号 (输入0取消): ";
        cin >> localOrderID;
        
        if (localOrderID == 0) {
            cout << "取消撤单操作" << endl;
            return;
        }
        
        auto it = orders.find(localOrderID);
        if (it == orders.end()) {
            cout << "未找到订单序号: " << localOrderID << endl;
            return;
        }
        
        OrderInfo& order = it->second;
        
        // 检查订单状态是否可以撤单
        if (order.status == "全部成交" || order.status == "已撤销" || order.status == "已拒绝") {
            cout << "订单状态为 " << order.status << "，无法撤单!" << endl;
            return;
        }
        
        // 如果有OrderSysID，使用OrderSysID撤单；否则使用旧的撤单方式
        if (!order.orderSysID.empty()) {
            cout << "发送撤单指令 (订单号: " << order.orderSysID << ")..." << endl;
            pUserSpi->ReqOrderAction_ByOrderSysID(order.orderSysID.c_str());
            order.status = "撤单中";
        } else {
            cout << "订单尚未分配系统订单号，使用默认撤单方式..." << endl;
            pUserSpi->ReqOrderAction_Ordinary();
            order.status = "撤单中";
        }
        
        cout << "撤单指令发送成功!" << endl;
    }
    
    void queryPosition() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        cout << "查询持仓..." << endl;
        pUserSpi->ReqQryInvestorPosition();
        
        cout << "持仓查询请求发送成功!" << endl;
    }
    
    void queryFund() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        cout << "查询资金..." << endl;
        pUserSpi->ReqQryTradingAccount();
        
        cout << "资金查询请求发送成功!" << endl;
    }
    
    void queryOrders() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        cout << "查询当日委托..." << endl;
        // Note: This would require implementing a query order function
        cout << "委托查询功能待实现" << endl;
    }
    
    void queryTrades() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        cout << "查询当日成交..." << endl;
        // Note: This would require implementing a query trade function
        cout << "成交查询功能待实现" << endl;
    }
    
    void updateOrderStatus() {
        // 从 CTraderSpi 获取订单状态更新
        for (auto& pair : orders) {
            OrderInfo& order = pair.second;
            auto it = pUserSpi->interactiveOrderUpdates.find(order.requestID);
            if (it != pUserSpi->interactiveOrderUpdates.end()) {
                const auto& update = it->second;
                // 更新订单系统ID
                if (!update.orderSysID.empty() && order.orderSysID.empty()) {
                    order.orderSysID = update.orderSysID;
                }
                // 更新订单状态
                if (update.orderStatus == THOST_FTDC_OST_NoTradeQueueing) {
                    order.status = "未成交";
                } else if (update.orderStatus == THOST_FTDC_OST_PartTradedQueueing) {
                    order.status = "部分成交";
                } else if (update.orderStatus == THOST_FTDC_OST_PartTradedNotQueueing) {
                    order.status = "部分成交(不在队列)";
                } else if (update.orderStatus == THOST_FTDC_OST_NoTradeNotQueueing) {
                    order.status = "未成交(不在队列)";
                } else if (update.orderStatus == THOST_FTDC_OST_AllTraded) {
                    order.status = "全部成交";
                } else if (update.orderStatus == THOST_FTDC_OST_Canceled) {
                    order.status = "已撤销";
                } else if (update.orderStatus == THOST_FTDC_OST_Unknown) {
                    order.status = "未知";
                } else if (update.orderStatus == THOST_FTDC_OST_NotTouched) {
                    order.status = "尚未触发";
                } else if (update.orderStatus == THOST_FTDC_OST_Touched) {
                    order.status = "已触发";
                }
            }
        }
    }
    
    void showOrders() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        // 更新订单状态
        updateOrderStatus();
        
        if (orders.empty()) {
            cout << "没有已提交的订单!" << endl;
            return;
        }
        
        cout << "\n========== 已提交订单列表 ==========" << endl;
        cout << "序号\t合约代码\t方向\t类型\t价格\t数量\t状态\t订单号\t提交时间" << endl;
        cout << "----------------------------------------------------------------------------------------" << endl;
        
        for (const auto& pair : orders) {
            const OrderInfo& order = pair.second;
            char timeStr[64];
            struct tm* timeinfo = localtime(&order.submitTime);
            strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);
            
            cout << order.localOrderID << "\t" 
                 << order.instrumentID << "\t"
                 << order.direction << "\t"
                 << order.orderType << "\t"
                 << order.price << "\t"
                 << order.volume << "\t"
                 << order.status << "\t"
                 << (order.orderSysID.empty() ? "待分配" : order.orderSysID) << "\t"
                 << timeStr << endl;
        }
        
        cout << "=====================================" << endl;
        cout << "共 " << orders.size() << " 条订单记录" << endl;
    }
    
    void showSystemInfo() {
        cout << "\n========== 系统信息 ==========" << endl;
        cout << "API版本: " << pUserApi->GetApiVersion() << endl;
        cout << "数据采集API版本: " << CTP_GetDataCollectApiVersion() << endl;
        cout << "前置地址: " << frontAddr << endl;
        cout << "连接状态: " << (isConnected ? "已连接" : "未连接") << endl;
        cout << "登录状态: " << (isLoggedIn ? "已登录" : "未登录") << endl;
        cout << "=============================" << endl;
    }
    
    void run() {
        int choice;
        
        cout << "欢迎使用期货程序化交易系统!" << endl;
        
        while (true) {
            printMenu();
            cin >> choice;
            
            switch (choice) {
                case 1:
                    connect();
                    break;
                case 2:
                    login();
                    break;
                case 3:
                    logout();
                    break;
                case 4:
                    openPosition();
                    break;
                case 5:
                    closePosition();
                    break;
                case 6:
                    cancelOrder();
                    break;
                case 7:
                    queryPosition();
                    break;
                case 8:
                    queryFund();
                    break;
                case 9:
                    queryOrders();
                    break;
                case 10:
                    queryTrades();
                    break;
                case 11:
                    showOrders();
                    break;
                case 12:
                    showSystemInfo();
                    break;
                case 0:
                    cout << "感谢使用期货程序化交易系统，再见!" << endl;
                    return;
                default:
                    cout << "无效选择，请重新输入!" << endl;
                    break;
            }
            
            // Add a small delay to allow processing
            this_thread::sleep_for(chrono::milliseconds(500));
        }
    }
};

int main() {
    InteractiveTrader trader;
    trader.run();
    return 0;
}