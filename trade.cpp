#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
FILE *logfile;

int main()
{
    logfile = fopen("sys.log", "a");
    string g_chFrontaddr = getConfig("config", "FrontAddr");
    cout << "g_chFrontaddr = " << g_chFrontaddr << "\n" << endl;
    CTraderApi *pUserApi = new CTraderApi();
    pUserApi->CreateFtdcTraderApi(".\\flow\\");
    LOG("api Version: %s\n",pUserApi->GetApiVersion());
    LOG("DataCollect Version: %s\n",CTP_GetDataCollectApiVersion());
    cout << endl;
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