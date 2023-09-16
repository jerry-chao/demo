#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
#include <chrono>
#include <ctime>

FILE *logfile;
char time_str[100];

void get_time_str()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&time));
}

int main()
{
    logfile = fopen(".\\sys.log", "w");
    LOG("start test programe");
    string g_chFrontaddr = getConfig("config", "FrontAddr");
    cout << "g_chFrontaddr = " << g_chFrontaddr << "\n" << endl;
    CTraderApi *pUserApi = new CTraderApi();
    pUserApi->CreateFtdcTraderApi(".\\flow\\");
    LOG("[%s] api Version: %s\n", time_str, pUserApi->GetApiVersion());
    LOG("[%s] DataCollect Version: %s\n", time_str, CTP_GetDataCollectApiVersion());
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
    
    pUserApi->Join();
}