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
#include <fstream>
#include <sstream>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"
#include <thread>
#include <algorithm>
#include <atomic>
#include <iomanip>
#include <unistd.h>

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

// 撤单信息结构
struct CancelInfo {
    int localOrderID;           // 原本地订单序号
    string orderSysID;          // 交易所系统订单号
    string instrumentID;        // 合约代码
    string direction;           // 买卖方向
    string orderType;           // 订单类型（开仓/平仓）
    string status;              // 撤单时状态
    time_t cancelTime;          // 撤单时间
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
    vector<CancelInfo> cancelRecords; // 撤单记录列表
    int nextLocalOrderID;        // 下一个本地订单序号
    string ordersFile;           // 订单持久化文件路径
    int orderCount;              // 报单笔数统计
    int orderCountThreshold;     // 报单笔数阈值
    int cancelCount;             // 报撤单笔数统计
    int cancelCountThreshold;    // 报撤单笔数阈值
    vector<string> allowedInstruments; // 允许交易的合约白名单
    int maxOrderVolumePerOrder;  // 单笔最大委托数量
    double minOrderPrice;        // 最小允许委托价格
    double maxOrderPrice;        // 最大允许委托价格
    bool accountTradingEnabled;  // 账号交易权限开关
    bool strategyExecutionPaused;// 策略执行暂停开关
    atomic<bool> monitorRunning; // 系统监测线程运行标记
    thread monitorThread;        // 系统监测后台线程

    // 检查重复订单
    bool isDuplicateOrder(const string& instrumentID, const string& direction, double price, int volume, const string& orderType) {
        for (const auto& pair : orders) {
            const OrderInfo& order = pair.second;
            // 检查是否有相同参数的未完成订单
            if (order.instrumentID == instrumentID &&
                order.direction == direction &&
                order.price == price &&
                order.volume == volume &&
                order.orderType == orderType &&
                (order.status == "已提交" || order.status == "未成交" || order.status == "部分成交" || order.status == "排队中")) {
                return true;
            }
        }
        return false;
    }

    // 保存订单到文件
    void saveOrders() {
        ofstream file(ordersFile);
        if (!file.is_open()) {
            return;
        }

        for (const auto& pair : orders) {
            const OrderInfo& order = pair.second;
            file << order.localOrderID << "\t"
                 << order.requestID << "\t"
                 << order.orderSysID << "\t"
                 << order.instrumentID << "\t"
                 << order.direction << "\t"
                 << order.price << "\t"
                 << order.volume << "\t"
                 << order.orderType << "\t"
                 << order.status << "\t"
                 << order.orderRef << "\t"
                 << order.submitTime << "\n";
        }
        file.close();
    }

    // 从文件加载订单
    void loadOrders() {
        ifstream file(ordersFile);
        if (!file.is_open()) {
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            istringstream iss(line);
            OrderInfo order;
            string submitTimeStr;

            if (iss >> order.localOrderID >> order.requestID >> order.orderSysID
                >> order.instrumentID >> order.direction >> order.price
                >> order.volume >> order.orderType >> order.status
                >> order.orderRef >> submitTimeStr) {
                order.submitTime = stol(submitTimeStr);
                orders[order.localOrderID] = order;
                if (order.localOrderID >= nextLocalOrderID) {
                    nextLocalOrderID = order.localOrderID + 1;
                }
            }
        }
        file.close();
    }

    // 检查报单笔数阈值并提示
    void checkOrderCountThreshold() {
        if (orderCountThreshold <= 0) {
            return;
        }
        if (orderCount == orderCountThreshold) {
            cout << "[警示] 报单笔数统计值已达到阈值! 当前: " << orderCount
                 << ", 阈值: " << orderCountThreshold << endl;
            XLOG_INFO("[警示] 报单笔数统计值已达到阈值! 当前: {}, 阈值: {}", orderCount, orderCountThreshold);
        } else if (orderCount > orderCountThreshold) {
            cout << "[警示] 报单笔数统计值已超过阈值! 当前: " << orderCount
                 << ", 阈值: " << orderCountThreshold << endl;
            XLOG_INFO("[警示] 报单笔数统计值已超过阈值! 当前: {}, 阈值: {}", orderCount, orderCountThreshold);
        }
    }

    // 检查报撤单笔数阈值并提示
    void checkCancelCountThreshold() {
        if (cancelCountThreshold <= 0) {
            return;
        }
        if (cancelCount == cancelCountThreshold) {
            cout << "[警示] 报撤单笔数统计值已达到阈值! 当前: " << cancelCount
                 << ", 阈值: " << cancelCountThreshold << endl;
            XLOG_INFO("[警示] 报撤单笔数统计值已达到阈值! 当前: {}, 阈值: {}", cancelCount, cancelCountThreshold);
        } else if (cancelCount > cancelCountThreshold) {
            cout << "[警示] 报撤单笔数统计值已超过阈值! 当前: " << cancelCount
                 << ", 阈值: " << cancelCountThreshold << endl;
            XLOG_INFO("[警示] 报撤单笔数统计值已超过阈值! 当前: {}, 阈值: {}", cancelCount, cancelCountThreshold);
        }
    }

    // 设置报单笔数阈值
    void setOrderCountThreshold() {
        int threshold;
        cout << "请输入报单笔数阈值(<=0 表示关闭阈值提醒): ";
        cin >> threshold;
        orderCountThreshold = threshold;
        cout << "报单笔数阈值已设置为: " << orderCountThreshold << endl;
    }

    // 设置报撤单笔数阈值
    void setCancelCountThreshold() {
        int threshold;
        cout << "请输入报撤单笔数阈值(<=0 表示关闭阈值提醒): ";
        cin >> threshold;
        cancelCountThreshold = threshold;
        cout << "报撤单笔数阈值已设置为: " << cancelCountThreshold << endl;
    }

    bool isInstrumentAllowed(const string& instrumentID) {
        if (allowedInstruments.empty()) {
            return true;
        }
        for (const auto& inst : allowedInstruments) {
            if (inst == instrumentID) {
                return true;
            }
        }
        return false;
    }

    bool validatePreTrade(const string& instrumentID, double price, int volume, const string& actionName) {
        if (!accountTradingEnabled) {
            cout << "风控拒绝[" << actionName << "]: 账号交易权限已关闭，禁止交易。" << endl;
            return false;
        }
        if (strategyExecutionPaused) {
            cout << "风控拒绝[" << actionName << "]: 策略执行已暂停，禁止交易。" << endl;
            return false;
        }
        if (!isInstrumentAllowed(instrumentID)) {
            cout << "风控拒绝[" << actionName << "]: 合约代码错误或不在白名单内: " << instrumentID << endl;
            return false;
        }
        if (price < minOrderPrice) {
            cout << "风控拒绝[" << actionName << "]: 价格低于最小允许价位。当前: " << price
                 << ", 最小: " << minOrderPrice << endl;
            return false;
        }
        if (price > maxOrderPrice) {
            cout << "风控拒绝[" << actionName << "]: 价格超过最大允许价位。当前: " << price
                 << ", 最大: " << maxOrderPrice << endl;
            return false;
        }
        if (volume <= 0) {
            cout << "风控拒绝[" << actionName << "]: 委托数量必须大于0。" << endl;
            return false;
        }
        if (volume > maxOrderVolumePerOrder) {
            cout << "风控拒绝[" << actionName << "]: 委托数量超过单笔最大限制。当前: " << volume
                 << ", 最大: " << maxOrderVolumePerOrder << endl;
            return false;
        }
        return true;
    }

    void setAllowedInstruments() {
        cout << "请输入允许交易的合约代码列表（空格分隔，一行输入完成）: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string line;
        getline(cin, line);

        if (line.empty()) {
            cout << "输入为空，白名单未修改。" << endl;
            return;
        }

        allowedInstruments.clear();
        istringstream iss(line);
        string token;
        while (iss >> token) {
            if (token == "END" || token == "end") {
                break;
            }
            allowedInstruments.push_back(token);
        }

        cout << "合约白名单设置完成，共 " << allowedInstruments.size() << " 个合约。" << endl;
    }

    void showAllowedInstruments() {
        cout << "\n========== 合约白名单 ==========" << endl;
        if (allowedInstruments.empty()) {
            cout << "当前白名单为空（表示不限制合约）。" << endl;
        } else {
            for (size_t i = 0; i < allowedInstruments.size(); ++i) {
                cout << i + 1 << ". " << allowedInstruments[i] << endl;
            }
        }
        cout << "===============================" << endl;
    }

    void setMaxOrderVolumePerOrder() {
        int v;
        cout << "请输入单笔最大委托数量: ";
        cin >> v;
        maxOrderVolumePerOrder = v;
        cout << "单笔最大委托数量已设置为: " << maxOrderVolumePerOrder << endl;
    }

    void setMinOrderPrice() {
        double p;
        cout << "请输入最小允许委托价格: ";
        cin >> p;
        minOrderPrice = p;
        cout << "最小允许委托价格已设置为: " << minOrderPrice << endl;
    }

    void setMaxOrderPrice() {
        double p;
        cout << "请输入最大允许委托价格: ";
        cin >> p;
        maxOrderPrice = p;
        cout << "最大允许委托价格已设置为: " << maxOrderPrice << endl;
    }

    void setAccountTradingPermission() {
        int opt;
        cout << "账号交易权限设置: 1=开启, 0=关闭: ";
        cin >> opt;
        accountTradingEnabled = (opt == 1);
        cout << "账号交易权限: " << (accountTradingEnabled ? "开启" : "关闭") << endl;
    }

    void setStrategyExecutionPause() {
        int opt;
        cout << "策略执行设置: 1=暂停, 0=恢复: ";
        cin >> opt;
        strategyExecutionPaused = (opt == 1);
        cout << "策略执行状态: " << (strategyExecutionPaused ? "已暂停" : "运行中") << endl;
    }

    void forceLogoutAndPauseTrading() {
        cout << "执行强制账号退出并暂停交易..." << endl;
        if (isLoggedIn) {
            pUserSpi->ReqUserLogout();
            this_thread::sleep_for(chrono::seconds(1));
        }
        isLoggedIn = false;
        accountTradingEnabled = false;
        strategyExecutionPaused = true;
        cout << "已强制退出账号，交易权限已关闭，策略已暂停。" << endl;
    }

    pair<long long, long long> readProcCpuStat() {
        ifstream file("/proc/self/stat");
        if (!file.is_open()) {
            return {0, 0};
        }
        string line;
        getline(file, line);
        file.close();

        // /proc/self/stat 中 comm 字段可能含空格，先定位最后一个 ')'
        size_t pos = line.rfind(')');
        if (pos == string::npos || pos + 2 >= line.size()) {
            return {0, 0};
        }
        string rest = line.substr(pos + 2);
        istringstream iss(rest);

        // 从第3列(state)开始，utime在第14列，stime在第15列
        // 即在 rest 中分别是第12、13个字段(从1开始)
        string token;
        long long utime = 0, stime = 0;
        for (int idx = 1; iss >> token; ++idx) {
            if (idx == 12) utime = stoll(token);
            if (idx == 13) {
                stime = stoll(token);
                break;
            }
        }
        return {utime, stime};
    }

    long long readTotalCpuJiffies() {
        ifstream file("/proc/stat");
        if (!file.is_open()) {
            return 0;
        }
        string cpu;
        long long user = 0, nice = 0, sys = 0, idle = 0, iowait = 0, irq = 0, softirq = 0, steal = 0;
        file >> cpu >> user >> nice >> sys >> idle >> iowait >> irq >> softirq >> steal;
        file.close();
        return user + nice + sys + idle + iowait + irq + softirq + steal;
    }

    long long readProcessMemoryKB() {
        ifstream file("/proc/self/status");
        if (!file.is_open()) {
            return 0;
        }
        string key, unit;
        long long value = 0;
        while (file >> key) {
            if (key == "VmRSS:") {
                file >> value >> unit;
                file.close();
                return value;
            }
            string skip;
            getline(file, skip);
        }
        file.close();
        return 0;
    }

    long long readSystemTotalMemoryKB() {
        ifstream file("/proc/meminfo");
        if (!file.is_open()) {
            return 0;
        }
        string key, unit;
        long long value = 0;
        while (file >> key >> value >> unit) {
            if (key == "MemTotal:") {
                file.close();
                return value;
            }
        }
        file.close();
        return 0;
    }

    void startSystemMonitor() {
        if (monitorRunning) {
            return;
        }
        monitorRunning = true;
        monitorThread = thread([this]() {
            long long lastProc = 0;
            long long lastTotal = 0;

            while (monitorRunning) {
                auto proc = readProcCpuStat();
                long long procTotal = proc.first + proc.second;
                long long total = readTotalCpuJiffies();

                double cpuUsage = 0.0;
                if (lastProc > 0 && lastTotal > 0 && total > lastTotal) {
                    cpuUsage = (double)(procTotal - lastProc) * 100.0 / (double)(total - lastTotal);
                }

                lastProc = procTotal;
                lastTotal = total;

                long long memKB = readProcessMemoryKB();
                long long totalMemKB = readSystemTotalMemoryKB();
                double memUsage = (totalMemKB > 0) ? ((double)memKB * 100.0 / (double)totalMemKB) : 0.0;

                XLOG_INFO("<SystemMonitor> CPUUsage=[{:.2f}%], MemoryRSS=[{} KB], MemoryUsage=[{:.4f}%]",
                          cpuUsage, memKB, memUsage);

                for (int i = 0; i < 5 && monitorRunning; ++i) {
                    this_thread::sleep_for(chrono::seconds(1));
                }
            }
        });
    }

    void stopSystemMonitor() {
        monitorRunning = false;
        if (monitorThread.joinable()) {
            monitorThread.join();
        }
    }

public:
    InteractiveTrader() : pUserApi(nullptr), pUserSpi(nullptr), isConnected(false), isLoggedIn(false), nextLocalOrderID(1), ordersFile("orders.dat"),
        orderCount(0), orderCountThreshold(0), cancelCount(0), cancelCountThreshold(0),
        maxOrderVolumePerOrder(100), minOrderPrice(0.01), maxOrderPrice(1000000.0),
        accountTradingEnabled(true), strategyExecutionPaused(false), monitorRunning(false) {
        spdlog::set_level(spdlog::level::info);
        frontAddr = getConfig("config", "FrontAddr");
        exchangeID = getConfig("config", "ExchangeID");

        // 加载已保存的订单
        loadOrders();

        // 默认白名单，可按需通过菜单修改
        allowedInstruments.push_back("rb2410");
        allowedInstruments.push_back("ag2412");
        allowedInstruments.push_back("cu2410");

        // 交互模式下启动时不初始化 API，等待用户手动执行"连接"操作
        startSystemMonitor();
    }

    ~InteractiveTrader() {
        stopSystemMonitor();

        // 保存订单到文件
        saveOrders();
        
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
        cout << "13. 重试操作（开仓/平仓/撤单）" << endl;
        cout << "14. 设置报单笔数统计阈值" << endl;
        cout << "15. 设置报撤单笔数统计阈值" << endl;
        cout << "16. 设置允许交易合约白名单" << endl;
        cout << "17. 设置单笔最大委托数量" << endl;
        cout << "18. 设置最小允许委托价格" << endl;
        cout << "19. 设置最大允许委托价格" << endl;
        cout << "20. 设置账号交易权限(开/关)" << endl;
        cout << "21. 设置策略执行状态(暂停/恢复)" << endl;
        cout << "22. 强制账号退出并暂停交易" << endl;
        cout << "23. 查看允许交易合约白名单" << endl;
        cout << "0. 退出程序" << endl;
        cout << "======================================" << endl;
        cout << "请选择操作: ";
    }

    void connect() {
        if (isConnected) {
            cout << "已经连接到交易服务器!" << endl;
            return;
        }

        // 首次连接时才创建并初始化 API
        if (!pUserApi) {
            pUserApi = new CTraderApi();
            pUserApi->CreateFtdcTraderApi(".\\flow\\");

            pUserSpi = new CTraderSpi(pUserApi);
            pUserApi->RegisterSpi(pUserSpi);
            pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
            pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
            pUserApi->RegisterFront(const_cast<char*>(frontAddr.c_str()));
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
        // 先发起认证，认证成功后回调链自动完成登录和结算单确认
        pUserSpi->ReqAuthenticate();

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

        // 检查重复订单
        string directionStr_zh = (direction == THOST_FTDC_D_Buy ? "买入" : "卖出");
        if (!validatePreTrade(instrumentID, price, volume, "开仓")) {
            return;
        }
        if (isDuplicateOrder(instrumentID, directionStr_zh, price, volume, "开仓")) {
            cout << "警告: 检测到重复订单！相同参数的订单已存在且未完成。" << endl;
            cout << "是否继续? (y/n): ";
            char confirm;
            cin >> confirm;
            if (confirm != 'y' && confirm != 'Y') {
                cout << "已取消开仓操作" << endl;
                return;
            }
        }

        cout << "发送开仓指令:" << endl;
        cout << "  合约代码: " << instrumentID << endl;
        cout << "  买卖方向: " << directionStr_zh << endl;
        cout << "  价格: " << price << endl;
        cout << "  数量: " << volume << endl;

        // 生成本地订单序号和请求ID
        int localOrderID = nextLocalOrderID++;
        int reqID = localOrderID + 10000;  // 使用较大的基数避免冲突

        // Use the existing order insert function from traderSpi
        string strategyId = "interactive_" + to_string(localOrderID);
        // 开仓: 买入开多(isOpen=true), 卖出开空(isOpen=false)
        pUserSpi->isOpen = (direction == THOST_FTDC_D_Buy);
        int orderRef = pUserSpi->ReqOrderInsert(strategyId, direction, false, price, volume, reqID, exchangeID, instrumentID);

        // 记录订单信息
        OrderInfo orderInfo;
        orderInfo.localOrderID = localOrderID;
        orderInfo.requestID = reqID;
        orderInfo.orderSysID = "";  // 将在OnRtnOrder回调中更新
        orderInfo.instrumentID = instrumentID;
        orderInfo.direction = directionStr_zh;
        orderInfo.price = price;
        orderInfo.volume = volume;
        orderInfo.orderType = "开仓";
        orderInfo.status = "已提交";
        orderInfo.orderRef = to_string(orderRef);
        orderInfo.submitTime = time(nullptr);
        orders[localOrderID] = orderInfo;

        // 保存订单
        saveOrders();

        cout << "开仓指令发送成功! 本地订单序号: " << localOrderID << ", 报单引用: " << orderRef << endl;

        // 报单笔数统计与阈值警示
        ++orderCount;
        checkOrderCountThreshold();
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
            isBackup = true;  // 买入平空: isOpen=false + backup=true → CloseToday(平今)
        } else if (directionStr == "sell" || directionStr == "SELL") {
            direction = THOST_FTDC_D_Sell;
            isBackup = false;  // 卖出平多: isOpen=true + backup=false → CloseToday(平今)
        } else {
            cout << "无效的买卖方向!" << endl;
            return;
        }

        // 检查重复订单
        string directionStr_zh = (direction == THOST_FTDC_D_Buy ? "买入" : "卖出");
        if (isDuplicateOrder(instrumentID, directionStr_zh, price, volume, "平仓")) {
            cout << "警告: 检测到重复订单！相同参数的订单已存在且未完成。" << endl;
            cout << "是否继续? (y/n): ";
            char confirm;
            cin >> confirm;
            if (confirm != 'y' && confirm != 'Y') {
                cout << "已取消平仓操作" << endl;
                return;
            }
        }

        cout << "发送平仓指令:" << endl;
        cout << "  合约代码: " << instrumentID << endl;
        cout << "  买卖方向: " << directionStr_zh << endl;
        cout << "  价格: " << price << endl;
        cout << "  数量: " << volume << endl;

        // 生成本地订单序号和请求ID
        int localOrderID = nextLocalOrderID++;
        int reqID = localOrderID + 10000;  // 使用较大的基数避免冲突

        // Use the existing order insert function from traderSpi
        string strategyId = "interactive_close_" + to_string(localOrderID);
        // 平仓: 卖出平多(isOpen=true), 买入平空(isOpen=false)
        pUserSpi->isOpen = (direction == THOST_FTDC_D_Sell);
        int orderRef = pUserSpi->ReqOrderInsert(strategyId, direction, isBackup, price, volume, reqID, exchangeID, instrumentID);

        // 记录订单信息
        OrderInfo orderInfo;
        orderInfo.localOrderID = localOrderID;
        orderInfo.requestID = reqID;
        orderInfo.orderSysID = "";  // 将在OnRtnOrder回调中更新
        orderInfo.instrumentID = instrumentID;
        orderInfo.direction = directionStr_zh;
        orderInfo.price = price;
        orderInfo.volume = volume;
        orderInfo.orderType = "平仓";
        orderInfo.status = "已提交";
        orderInfo.orderRef = to_string(orderRef);
        orderInfo.submitTime = time(nullptr);
        orders[localOrderID] = orderInfo;

        // 保存订单
        saveOrders();

        cout << "平仓指令发送成功! 本地订单序号: " << localOrderID << ", 报单引用: " << orderRef << endl;

        // 报单笔数统计与阈值警示
        ++orderCount;
        checkOrderCountThreshold();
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

        if (!accountTradingEnabled) {
            cout << "风控拒绝[撤单]: 账号交易权限已关闭，禁止交易。" << endl;
            return;
        }
        if (strategyExecutionPaused) {
            cout << "风控拒绝[撤单]: 策略执行已暂停，禁止交易。" << endl;
            return;
        }

        // 检查订单状态是否可以撤单
        if (order.status == "全部成交" || order.status == "已撤销" || order.status == "已拒绝") {
            cout << "订单状态为 " << order.status << "，无法撤单!" << endl;
            return;
        }

        // 检查是否已经在撤单中
        if (order.status == "撤单中") {
            cout << "订单已经在撤单中，请勿重复撤单!" << endl;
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

        // 记录撤单信息
        CancelInfo cancelInfo;
        cancelInfo.localOrderID = order.localOrderID;
        cancelInfo.orderSysID = order.orderSysID;
        cancelInfo.instrumentID = order.instrumentID;
        cancelInfo.direction = order.direction;
        cancelInfo.orderType = order.orderType;
        cancelInfo.status = order.status;
        cancelInfo.cancelTime = time(nullptr);
        cancelRecords.push_back(cancelInfo);

        // 保存订单
        saveOrders();
        
        cout << "撤单指令发送成功!" << endl;

        // 报撤单笔数统计与阈值警示
        ++cancelCount;
        checkCancelCountThreshold();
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
        bool hasUpdate = false;
        for (auto& pair : orders) {
            OrderInfo& order = pair.second;
            auto it = pUserSpi->interactiveOrderUpdates.find(order.requestID);
            if (it != pUserSpi->interactiveOrderUpdates.end()) {
                const auto& update = it->second;
                bool orderUpdated = false;

                // 更新订单系统ID
                if (!update.orderSysID.empty() && order.orderSysID.empty()) {
                    order.orderSysID = update.orderSysID;
                    orderUpdated = true;
                }

                // 更新订单状态
                string oldStatus = order.status;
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

                if (order.status != oldStatus) {
                    orderUpdated = true;
                }

                if (orderUpdated) {
                    hasUpdate = true;
                }
            }
        }

        // 如果有更新，保存订单
        if (hasUpdate) {
            saveOrders();
        }
    }

    void showOrders() {
        if (!isLoggedIn) {
            cout << "请先登录!" << endl;
            return;
        }
        
        // 更新订单状态
        updateOrderStatus();
        
        cout << "\n========== 报单列表 ==========" << endl;
        if (orders.empty()) {
            cout << "暂无报单记录" << endl;
        } else {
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
        }
        cout << "报单数量: " << orders.size() << endl;

        cout << "\n========== 撤单列表 ==========" << endl;
        if (cancelRecords.empty()) {
            cout << "暂无撤单记录" << endl;
        } else {
            cout << "序号\t原订单序号\t合约代码\t方向\t类型\t状态\t订单号\t撤单时间" << endl;
            cout << "----------------------------------------------------------------------------------------" << endl;
            for (size_t i = 0; i < cancelRecords.size(); ++i) {
                const CancelInfo& c = cancelRecords[i];
                char timeStr[64];
                struct tm* timeinfo = localtime(&c.cancelTime);
                strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", timeinfo);

                cout << i + 1 << "\t"
                     << c.localOrderID << "\t"
                     << c.instrumentID << "\t"
                     << c.direction << "\t"
                     << c.orderType << "\t"
                     << c.status << "\t"
                     << (c.orderSysID.empty() ? "待分配" : c.orderSysID) << "\t"
                     << timeStr << endl;
            }
        }
        cout << "撤单数量: " << cancelRecords.size() << endl;
        cout << "总数(报单+撤单): " << (orders.size() + cancelRecords.size()) << endl;
    }

    void showSystemInfo() {
        cout << "\n========== 系统信息 ==========" << endl;
        cout << "API版本: " << pUserApi->GetApiVersion() << endl;
        cout << "数据采集API版本: " << CTP_GetDataCollectApiVersion() << endl;
        cout << "前置地址: " << frontAddr << endl;
        cout << "连接状态: " << (isConnected ? "已连接" : "未连接") << endl;
        cout << "登录状态: " << (isLoggedIn ? "已登录" : "未登录") << endl;
        cout << "报单笔数统计: " << orderCount << " / 阈值: " << orderCountThreshold << endl;
        cout << "报撤单笔数统计: " << cancelCount << " / 阈值: " << cancelCountThreshold << endl;
        cout << "账号交易权限: " << (accountTradingEnabled ? "开启" : "关闭") << endl;
        cout << "策略执行状态: " << (strategyExecutionPaused ? "已暂停" : "运行中") << endl;
        cout << "单笔最大委托数量: " << maxOrderVolumePerOrder << endl;
        cout << "允许委托价格区间: [" << minOrderPrice << ", " << maxOrderPrice << "]" << endl;
        cout << "允许合约白名单数量: " << allowedInstruments.size() << endl;
        cout << "=============================" << endl;
    }

    void retryOrder() {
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

        cout << "\n========== 重试操作 ==========" << endl;
        cout << "请选择重试类型:" << endl;
        cout << "1. 重试开仓订单" << endl;
        cout << "2. 重试平仓订单" << endl;
        cout << "3. 重试撤单" << endl;
        cout << "0. 取消" << endl;
        cout << "=============================" << endl;
        cout << "请选择: ";

        int retryType;
        cin >> retryType;

        if (retryType == 0) {
            return;
        }

        // 显示可重试的订单列表
        cout << "\n可重试的订单列表:" << endl;
        cout << "序号\t合约代码\t方向\t类型\t价格\t数量\t状态\t订单号" << endl;
        cout << "------------------------------------------------------------" << endl;

        vector<int> availableOrders;
        for (const auto& pair : orders) {
            const OrderInfo& order = pair.second;
            bool showOrder = false;

            if (retryType == 1 && order.orderType == "开仓" &&
                (order.status == "已撤销" || order.status == "已拒绝" || order.status == "全部成交")) {
                showOrder = true;
            } else if (retryType == 2 && order.orderType == "平仓" &&
                       (order.status == "已撤销" || order.status == "已拒绝" || order.status == "全部成交")) {
                showOrder = true;
            } else if (retryType == 3 &&
                       (order.status == "未成交" || order.status == "部分成交" || order.status == "排队中")) {
                showOrder = true;
            }

            if (showOrder) {
                cout << order.localOrderID << "\t"
                     << order.instrumentID << "\t"
                     << order.direction << "\t"
                     << order.orderType << "\t"
                     << order.price << "\t"
                     << order.volume << "\t"
                     << order.status << "\t"
                     << (order.orderSysID.empty() ? "待分配" : order.orderSysID) << endl;
                availableOrders.push_back(order.localOrderID);
            }
        }

        if (availableOrders.empty()) {
            cout << "没有可重试的订单!" << endl;
            return;
        }

        int localOrderID;
        cout << "\n请输入要重试的本地订单序号 (输入0取消): ";
        cin >> localOrderID;

        if (localOrderID == 0) {
            return;
        }

        auto it = orders.find(localOrderID);
        if (it == orders.end()) {
            cout << "未找到订单序号: " << localOrderID << endl;
            return;
        }

        OrderInfo& order = it->second;

        if (retryType == 1 || retryType == 2) {
            // 重试开仓或平仓
            TThostFtdcDirectionType direction;
            if (order.direction == "买入") {
                direction = THOST_FTDC_D_Buy;
            } else {
                direction = THOST_FTDC_D_Sell;
            }

            // 开仓: 买入开多(isOpen=true), 卖出开空(isOpen=false)
            // 平仓: 卖出平多(isOpen=true), 买入平空(isOpen=false)
            bool isBackup;
            if (order.orderType == "开仓") {
                pUserSpi->isOpen = (direction == THOST_FTDC_D_Buy);
                isBackup = false;
            } else {
                pUserSpi->isOpen = (direction == THOST_FTDC_D_Sell);
                // 保持与closePosition一致: 买入平空→backup=true(平今), 卖出平多→backup=false(平今)
                isBackup = (direction == THOST_FTDC_D_Buy);
            }

            // 生成本地订单序号和请求ID
            int newLocalOrderID = nextLocalOrderID++;
            int reqID = newLocalOrderID + 10000;

            if (!validatePreTrade(order.instrumentID, order.price, order.volume, "重试" + order.orderType)) {
                return;
            }

            string strategyId = (order.orderType == "开仓" ? "interactive_" : "interactive_close_") + to_string(newLocalOrderID);
            int orderRef = pUserSpi->ReqOrderInsert(strategyId, direction, isBackup, order.price, order.volume, reqID, exchangeID, order.instrumentID);

            // 创建新订单记录
            OrderInfo newOrderInfo;
            newOrderInfo.localOrderID = newLocalOrderID;
            newOrderInfo.requestID = reqID;
            newOrderInfo.orderSysID = "";
            newOrderInfo.instrumentID = order.instrumentID;
            newOrderInfo.direction = order.direction;
            newOrderInfo.price = order.price;
            newOrderInfo.volume = order.volume;
            newOrderInfo.orderType = order.orderType;
            newOrderInfo.status = "已提交";
            newOrderInfo.orderRef = to_string(orderRef);
            newOrderInfo.submitTime = time(nullptr);
            orders[newLocalOrderID] = newOrderInfo;

            saveOrders();

            cout << "重试" << order.orderType << "指令发送成功! 新本地订单序号: " << newLocalOrderID << ", 报单引用: " << orderRef << endl;

            // 报单笔数统计与阈值警示
            ++orderCount;
            checkOrderCountThreshold();

        } else if (retryType == 3) {
            // 重试撤单
            if (order.status == "已撤销" || order.status == "全部成交") {
                cout << "订单状态为 " << order.status << "，无法撤单!" << endl;
                return;
            }

            if (!accountTradingEnabled) {
                cout << "风控拒绝[重试撤单]: 账号交易权限已关闭，禁止交易。" << endl;
                return;
            }
            if (strategyExecutionPaused) {
                cout << "风控拒绝[重试撤单]: 策略执行已暂停，禁止交易。" << endl;
                return;
            }

            if (!order.orderSysID.empty()) {
                cout << "发送撤单指令 (订单号: " << order.orderSysID << ")..." << endl;
                pUserSpi->ReqOrderAction_ByOrderSysID(order.orderSysID.c_str());
                order.status = "撤单中";
            } else {
                cout << "订单尚未分配系统订单号，使用默认撤单方式..." << endl;
                pUserSpi->ReqOrderAction_Ordinary();
                order.status = "撤单中";
            }

            // 记录撤单信息
            CancelInfo cancelInfo;
            cancelInfo.localOrderID = order.localOrderID;
            cancelInfo.orderSysID = order.orderSysID;
            cancelInfo.instrumentID = order.instrumentID;
            cancelInfo.direction = order.direction;
            cancelInfo.orderType = order.orderType;
            cancelInfo.status = order.status;
            cancelInfo.cancelTime = time(nullptr);
            cancelRecords.push_back(cancelInfo);

            saveOrders();
            
            cout << "重试撤单指令发送成功!" << endl;

            // 报撤单笔数统计与阈值警示
            ++cancelCount;
            checkCancelCountThreshold();
        }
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
                case 13:
                    retryOrder();
                    break;
                case 14:
                    setOrderCountThreshold();
                    break;
                case 15:
                    setCancelCountThreshold();
                    break;
                case 16:
                    setAllowedInstruments();
                    break;
                case 17:
                    setMaxOrderVolumePerOrder();
                    break;
                case 18:
                    setMinOrderPrice();
                    break;
                case 19:
                    setMaxOrderPrice();
                    break;
                case 20:
                    setAccountTradingPermission();
                    break;
                case 21:
                    setStrategyExecutionPause();
                    break;
                case 22:
                    forceLogoutAndPauseTrading();
                    break;
                case 23:
                    showAllowedInstruments();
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
