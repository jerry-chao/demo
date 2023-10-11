#include "stdafx.h"
#include "traderSpi.h"
#include <stdio.h>
#include <cstring>
#include <future>
#include <chrono>
#include <thread>

void CTraderSpi::OnFrontConnected()
{
	XLOG_INFO("<OnFrontConnected>");
	this->ReqAuthenticate();
};

void CTraderSpi::OnFrontDisconnected(int nReason)
{
	XLOG_INFO("<OnFrontDisconnected> nReason=[{}]", nReason);
}

void CTraderSpi::OnRspAuthenticate(CThostFtdcRspAuthenticateField *pRspAuthenticateField, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspAuthenticate> ErrorID=[{}], ErrorMsg=[{}]", pRspInfo->ErrorID, pRspInfo->ErrorMsg);
	if (pRspInfo->ErrorID == 0) {
		this->ReqUserLogin();
	} else {
		// retry after 10s
		std::this_thread::sleep_for(std::chrono::seconds(10));
		this->ReqAuthenticate();
	}
};

void CTraderSpi::OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspUserLogin> SessionID=[{}], ErrorID=[{}], ErrorMsg=[{}], nRequestID=[{}], isLast=[{}]", pRspUserLogin->SessionID, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
	this->SessionID = pRspUserLogin->SessionID;
	this->ReqSettlementInfoConfirm();
};

void CTraderSpi::OnRspOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspOrderInsert> UserID=[{}], AccountID=[{}], CombOffsetFlag=[{}], RequestID=[{}], Direction=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8f}], ErrorID=[{}], ErrorMsg=[{}]", pInputOrder->UserID, pInputOrder->AccountID, pInputOrder->CombOffsetFlag, pInputOrder->RequestID, pInputOrder->Direction, pInputOrder->LimitPrice, pInputOrder->StopPrice, pRspInfo->ErrorID, pRspInfo->ErrorMsg);
	if (pRspInfo)
	{
		if (pRspInfo->ErrorID == 50)
		{
			// sell again with old
			auto it = strategys.find(nRequestID);
			if (it != strategys.end())
			{

				// if (it->second.retry > 0) {
				// 	auto strategy = it->second;
				// 	strategy.isRetry = true;
				// 	int reqID = this->nRequestID++;
				// 	strategys.erase(nRequestID);
				// 	strategys.insert(std::make_pair(reqID, strategy));
				// 	XLOG_INFO("retry sell again with old, first=[{}], second=[{}], price=[{}], isRetry=[{}],retry=[{}]", it->first, strategy.id, strategy.price, strategy.isRetry, strategy.retry);
				// }

				auto strategy = it->second;
				if (strategy.today == true)
				{
					strategy.today = false;
					int reqID = this->nRequestID++;
					auto orderRef = this->ReqOrderInsert_Ordinary(strategy.id,THOST_FTDC_D_Sell, THOST_FTDC_OF_Close, strategy.price, reqID);
					strategy.orderRef = orderRef;
					strategys.erase(nRequestID);
					strategys.insert(std::make_pair(reqID, strategy));
				}
			}
		}
	}
};

void CTraderSpi::OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspSettlementInfoConfirm>, ConfirmDate=[{}], ConfirmTime=[{}], AccountID=[{}], ErrorID=[{}], ErrorMsg=[{}], nRequestID=[{}], isLast=[{}]", pSettlementInfoConfirm->ConfirmDate, pSettlementInfoConfirm->ConfirmTime, pSettlementInfoConfirm->AccountID, pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
	// this->ReqQryInvestorPosition();
	// this->ReqQryTradingAccount();
	// this->ReqQryInvestorPositionDetail();

	// request sell
	for (auto it = strategys.begin(); it != strategys.end(); ++it)
	{
		
		if (it->second.isSell)
		{
			auto orderRef = this->ReqOrderInsert_Ordinary(it->second.id,THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, it->second.price, it->first);
			it->second.orderRef = orderRef;
		}
		else
		{
			auto orderRef = this->ReqOrderInsert_Ordinary(it->second.id, THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, it->second.price, it->first);
			it->second.orderRef = orderRef;
		}
	}
};

void retry_order(CTraderSpi* spi, int requestId, std::chrono::seconds retry_interval) {
    std::this_thread::sleep_for(retry_interval);
	auto strategys = spi->strategys;
	auto it = strategys.find(requestId);
	if (it != strategys.end())
	{
		Strategy strategy = it->second;
		XLOG_INFO("<RetryOrder> strategyId=[{}],RequestID=[{}]", strategy.id, requestId);
		int new_strategy_id = spi->nRequestID++;
		auto orderRef = spi->ReqOrderInsert_Ordinary(strategy.id, THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, 0, new_strategy_id);
		strategy.orderRef = orderRef;
		strategys.erase(requestId);
		strategys.insert(std::make_pair(new_strategy_id, strategy));
	}
}

void CTraderSpi::OnRtnOrder(CThostFtdcOrderField *pOrder)
{
	XLOG_INFO("<OnRtnOrder> localSessionID=[{}], localInstrumentID=[{}], SessionID=[{}],RequestID=[{}],InstrumentID=[{}],Direction=[{}], CombOffsetFlag=[{}], OrderSysID=[{}], OrderStatus=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8}], SequenceNo=[{}], OrderLocalID=[{}], OrderRef=[{}]", SessionID, g_chInstrumentID, pOrder->SessionID, pOrder->RequestID, pOrder->InstrumentID, pOrder->Direction, pOrder->CombOffsetFlag, pOrder->OrderSysID, pOrder->OrderStatus, pOrder->LimitPrice, pOrder->StopPrice, pOrder->SequenceNo, pOrder->OrderLocalID, pOrder->OrderRef);
	if (SessionID == pOrder->SessionID) {
		if (pOrder->OrderStatus == THOST_FTDC_OST_NoTradeQueueing || pOrder->OrderStatus == THOST_FTDC_OST_AllTraded)
		{
			auto it = strategys.find(pOrder->RequestID);
			if (it != strategys.end())
			{
				Strategy strategy = it->second;
				auto strategy_id = atoi(pOrder->OrderSysID);
				XLOG_INFO("<OnRtnOrder> strategyId=[{}],RequestID=[{}],Direction=[{}], CombOffsetFlag=[{}], OrderSysID=[{}], OrderStatus=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8f}]", strategy.id, pOrder->RequestID, pOrder->Direction, pOrder->CombOffsetFlag, pOrder->OrderSysID, pOrder->OrderStatus, pOrder->LimitPrice, pOrder->StopPrice);
				strcpy(strategy.orderSysID, pOrder->OrderSysID);
				strategys.erase(pOrder->RequestID);
				strategys.insert(std::make_pair(strategy_id, strategy));
			}
		} else if (pOrder->OrderStatus == THOST_FTDC_OST_Canceled) {
			// retry after 10s interval and retry 10 times
			auto it = strategys.find(pOrder->RequestID);
			if (it != strategys.end())
			{
				if (it->second.retry > 0) {
					auto strategy = it->second;
					strategy.isRetry = true;
					int reqID = this->nRequestID++;
					strategys.erase(nRequestID);
					strategys.insert(std::make_pair(reqID, strategy));
					XLOG_INFO("retry sell again with old, first=[{}], second=[{}], price=[{}], isRetry=[{}],retry=[{}]", it->first, strategy.id, strategy.price, strategy.isRetry, strategy.retry);
				}
			}
		}
	}
};

void CTraderSpi::OnRtnTrade(CThostFtdcTradeField *pTrade)
{
	XLOG_INFO("<OnRtnTrade> UserID=[{}], OrderSysID=[{}], Direction=[{}], OffsetFlag=[{}], Price=[{:.8f}], SequenceNo=[{}], OrderLocalID=[{}], OrderRef=[{}]", pTrade->UserID, pTrade->OrderSysID, pTrade->Direction, pTrade->OffsetFlag, pTrade->Price, pTrade->SequenceNo, pTrade->OrderLocalID, pTrade->OrderRef);
	auto strategy_id = atoi(pTrade->OrderSysID);
	auto it = strategys.find(strategy_id);
	if (it != strategys.end())
	{
		cout << "success trade " << endl;
		Strategy strategy = it->second;
		auto new_strategy_id = nRequestID++;
		XLOG_INFO("<OnRtnTrade> strategyId=[{}], UserID=[{}], OrderSysID=[{}], SequenceNo=[{}], Direction=[{}], OffsetFlag=[{}], Price=[{:.8f}]", strategy.id, pTrade->UserID, pTrade->OrderSysID, pTrade->SequenceNo, pTrade->Direction, pTrade->OffsetFlag, pTrade->Price);
		if (strategy.isSell)
		{
			strategy.price = strategy.price - strategy.step;
			cout << "new price" << strategy.price << endl;
			cout << "new step" << strategy.step << endl;
			strategy.isSell = false;
			auto orderRef = this->ReqOrderInsert_Ordinary(strategy.id, THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, strategy.price, new_strategy_id);
			strategy.orderRef = orderRef;
		}
		else
		{
			strategy.price = strategy.price + strategy.step;
			cout << "new price" << strategy.price << endl;
			cout << "new step" << strategy.step << endl;			
			strategy.isSell = true;
			auto orderRef = this->ReqOrderInsert_Ordinary(strategy.id, THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, strategy.price, new_strategy_id);
			strategy.orderRef = orderRef;
		}
		strategys.erase(strategy_id);
		strategys.insert(std::make_pair(new_strategy_id, strategy));
	}
};