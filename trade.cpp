#include "stdafx.h"
#include "main.h"

int main()
{
    logfile = fopen("sys.log", "w");
    string g_chFrontaddr = getConfig("config", "FrontAddr");
    cout << "g_chFrontaddr = " << g_chFrontaddr << "\n" << endl;
    CTraderApi *pUserApi = new CTraderApi;
    pUserApi->CreateFtdcTraderApi(".\\flow\\");
    LOG("\napi版本: \n%s",pUserApi->GetApiVersion());
    LOG("\n采集库版本：\n%s",CTP_GetDataCollectApiVersion());
    cout << endl;
    CSimpleHandler sh(pUserApi);
    pUserApi->RegisterSpi(&sh);
    pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
    pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
    pUserApi->RegisterFront(const_cast<char *>(g_chFrontaddr.c_str()));
    pUserApi->Init();

    cout << "trade api init finished" << endl;
    cout << "start login to server" << endl;
    cin.get();

    // connect to server
    sh.ReqAuthenticate();
    sh.ReqUserLogin();

    cout << "waiting login response " << endl;
    cin.get();

     // set settlement info confirm
     cout << "set settlement info confirm" << endl;
     cin.get();
     sh.ReqSettlementInfoConfirm();

    // get investor position
    // cout << "get investor position" << endl;
    // cin.get();
    // sh.ReqQryInvestorPosition();

    // get trading account info
    // cout << "get trading account info" << endl;
    // cin.get();
    // sh.ReqQryTradingAccount();

    // get investor position detail    
    // cout << "get investor position detail" << endl;
    // cin.get();
    // sh.ReqQryInvestorPositionDetail();

    // request order 
    cout << "request order " << endl;
    cin.get();
    sh.ReqOrderInsert_Ordinary();

    // cancel request order
    cout << "cancel order" << endl;
    cin.get();
    sh.ReqOrderAction_Ordinary();
    
    cin.get();
    cout << "finish all test" << endl;
    cin.get();
    cin.get();
}