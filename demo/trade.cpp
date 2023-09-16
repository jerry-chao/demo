#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
#include <chrono>
#include <ctime>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"

FILE *logfile;
char time_str[100];

void get_time_str()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    strftime(time_str, sizeof(time_str), "%Y-%m-{} %H:%M:{}", localtime(&time));
}

auto logger = spdlog::basic_logger_mt("trade", "logs/trade.txt");

int main()
{
    spdlog::set_level(spdlog::level::debug);
    XLOG_INFO( "start test programe");
    logfile = fopen(".\\sys.log", "w");
    XLOG_INFO("start test programe");
    string g_chFrontaddr = getConfig("config", "FrontAddr");
    cout << "g_chFrontaddr = " << g_chFrontaddr << "\n" << endl;
    CTraderApi *pUserApi = new CTraderApi();
    pUserApi->CreateFtdcTraderApi(".\\flow\\");
    XLOG_INFO("[{}] api Version: {:s}", time_str, pUserApi->GetApiVersion());
    XLOG_INFO("[{}] DataCollect Version: {}\n", time_str, CTP_GetDataCollectApiVersion());
    CTraderSpi sh(pUserApi);
    pUserApi->RegisterSpi(&sh);
    pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
    pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
    pUserApi->RegisterFront(const_cast<char *>(g_chFrontaddr.c_str()));
    pUserApi->Init();

    // request order 
    // cout << "request order " << endl;
    // cin.get();
    // sh.ReqOrderInsert_Ordinary();

    // // cancel request order
    // cout << "cancel order" << endl;
    // cin.get();
    // sh.ReqOrderAction_Ordinary();
    
    // pUserApi->Join();
}