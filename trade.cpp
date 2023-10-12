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
        for (auto it = spi->strategys.begin(); it != spi->strategys.end(); ++it)
	    {
            auto strategy = it->second;
            if (strategy.isRetry && strategy.retry >= 0) {
                strategy.retry = strategy.retry-1;
                if (strategy.isSell)
                {
                    auto orderRef = spi->ReqOrderInsert_Ordinary(strategy.id,THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, strategy.price, it->first);
                    strategy.orderRef = orderRef;
                }
                else
                {
                    auto orderRef = spi->ReqOrderInsert_Ordinary(strategy.id, THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, strategy.price, it->first);
                    strategy.orderRef = orderRef;
                }
                XLOG_INFO("retry send order, first=[{}], second=[{}], price=[{}], isRetry=[{}], retry=[{}]", it->first, strategy.id, strategy.price, strategy.isRetry, strategy.retry);
            }  
            if (strategy.isRetry) {
                strategy.isRetry = false;
            }
            spi->strategys.erase(it->first);
			spi->strategys.insert(std::make_pair(it->first, strategy));
        }
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
}

void reconnect(CTraderSpi *spi) {
    XLOG_INFO("reconnect started");
    std::this_thread::sleep_for(std::chrono::seconds(5));
    XLOG_INFO("reconnect started");
    // disconnect
    spi->ReqUserLogout();
    // connect
    spi->ReqUserLogin();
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