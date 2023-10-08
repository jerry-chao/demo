#include "stdafx.h"
#include "traderSpi.h"
#include "traderApi.h"
#include "DataCollect.h"
#include <chrono>
#include <ctime>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "timer.h"
#include <future>
#include <thread>

FILE *logfile;
char time_str[100];

void get_time_str()
{
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    strftime(time_str, sizeof(time_str), "%Y-%m-{} %H:%M:{}", localtime(&time));
}

void retry_send_order(CTraderSpi *spi) {
    while (true) {
        auto strategys = spi->strategys;
        for (auto it = strategys.begin(); it != strategys.end(); ++it)
	    {
            if (it->second.isRetry && it->second.retry > 0) {
                it->second.retry--;
                if (it->second.isSell)
                {
                    spi->ReqOrderInsert_Ordinary(it->second.id,THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, it->second.price, it->first);
                }
                else
                {
                    spi->ReqOrderInsert_Ordinary(it->second.id, THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, it->second.price, it->first);
                }
                XLOG_INFO("retry send order, first=[{}], second=[{}], price=[{}], isRetry=[{}]", it->first, it->second.id, it->second.price, it->second.isRetry);
            }        
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main()
{
    spdlog::set_level(spdlog::level::info);
    string g_chFrontaddr = getConfig("config", "FrontAddr");
    cout << "g_chFrontaddr = " << g_chFrontaddr << "\n" << endl;
    CTraderApi *pUserApi = new CTraderApi();
    pUserApi->CreateFtdcTraderApi(".\\flow\\");
    cout << "api Version: " << pUserApi->GetApiVersion() << endl;
    cout << "DataCollect Version:" << CTP_GetDataCollectApiVersion() << endl;
    CTraderSpi sh(pUserApi);
    pUserApi->RegisterSpi(&sh);
    pUserApi->SubscribePrivateTopic(THOST_TERT_QUICK);
    pUserApi->SubscribePublicTopic(THOST_TERT_QUICK);
    pUserApi->RegisterFront(const_cast<char *>(g_chFrontaddr.c_str()));
    pUserApi->Init();
    Timer timer;
    std::async(std::launch::async, retry_send_order, &sh);

    pUserApi->Join();
}