#include "stdafx.h"
#include "traderSpi.h"
#include <stdio.h>
#include <cstring>
#include <future>
#include <chrono>
#include <thread>
#include <iconv.h>
#include <errno.h>

static std::string GbkToUtf8(const char* gbkStr)
{
	if (gbkStr == nullptr || *gbkStr == '\0') {
		return "";
	}

	iconv_t cd = iconv_open("UTF-8", "GBK");
	if (cd == (iconv_t)-1) {
		return std::string(gbkStr);
	}

	size_t inBytesLeft = std::strlen(gbkStr);
	size_t outBytesLeft = inBytesLeft * 3 + 1;
	std::string out(outBytesLeft, '\0');

	char* inBuf = const_cast<char*>(gbkStr);
	char* outBuf = &out[0];

	size_t ret = iconv(cd, &inBuf, &inBytesLeft, &outBuf, &outBytesLeft);
	iconv_close(cd);

	if (ret == (size_t)-1) {
		return std::string(gbkStr);
	}

	out.resize(out.size() - outBytesLeft);
	return out;
}

void CTraderSpi::OnFrontConnected()
{
	XLOG_INFO("<OnFrontConnected>");
	if (isInteractiveMode) {
		XLOG_INFO("<OnFrontConnected> interactive mode, skipping auto-authenticate");
		return;
	}
	this->ReqAuthenticate();
};

void CTraderSpi::OnFrontDisconnected(int nReason)
{
	XLOG_INFO("<OnFrontDisconnected> nReason=[{}]", nReason);
}

void CTraderSpi::OnRspAuthenticate(CThostFtdcRspAuthenticateField *pRspAuthenticateField, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	std::string errorMsgUtf8 = (pRspInfo ? GbkToUtf8(pRspInfo->ErrorMsg) : "");
	XLOG_INFO("<OnRspAuthenticate> ErrorID=[{}], ErrorMsg=[{}]", pRspInfo ? pRspInfo->ErrorID : -1, errorMsgUtf8);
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
	std::string errorMsgUtf8 = (pRspInfo ? GbkToUtf8(pRspInfo->ErrorMsg) : "");
	XLOG_INFO("<OnRspUserLogin> SessionID=[{}], ErrorID=[{}], ErrorMsg=[{}], nRequestID=[{}], isLast=[{}]",
		pRspUserLogin ? pRspUserLogin->SessionID : -1,
		pRspInfo ? pRspInfo->ErrorID : -1,
		errorMsgUtf8,
		nRequestID,
		bIsLast);
	this->SessionList.insert(pRspUserLogin->SessionID);
	this->SessionID = pRspUserLogin->SessionID;
	this->ReqSettlementInfoConfirm();
};

void CTraderSpi::OnRspOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	std::string errorMsgUtf8 = (pRspInfo ? GbkToUtf8(pRspInfo->ErrorMsg) : "");
	XLOG_INFO("<OnRspOrderInsert> UserID=[{}], AccountID=[{}], CombOffsetFlag=[{}], RequestID=[{}], Direction=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8f}], ErrorID=[{}], ErrorMsg=[{}]",
		pInputOrder ? pInputOrder->UserID : "",
		pInputOrder ? pInputOrder->AccountID : "",
		pInputOrder ? pInputOrder->CombOffsetFlag : "",
		pInputOrder ? pInputOrder->RequestID : -1,
		pInputOrder ? pInputOrder->Direction : '\0',
		pInputOrder ? pInputOrder->LimitPrice : 0.0,
		pInputOrder ? pInputOrder->StopPrice : 0.0,
		pRspInfo ? pRspInfo->ErrorID : -1,
		errorMsgUtf8);
	if (pRspInfo)
	{
		if (pRspInfo->ErrorID == 50 || pRspInfo->ErrorID == 51)
		{
			// sell again with old
			auto it = strategys.find(nRequestID);
			if (it != strategys.end())
			{
				auto strategy = it->second;
				if (strategy.today == true)
				{
					strategy.today = false;
					int reqID = this->nRequestID++;
					std::string orderRef;
					if (pRspInfo->ErrorID == 50) {
						orderRef = this->ReqOrderInsert(strategy.id,THOST_FTDC_D_Sell, true, strategy.price, reqID);
					} else {
						orderRef = this->ReqOrderInsert(strategy.id,THOST_FTDC_D_Buy, true, strategy.price, reqID);
					}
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
	std::string errorMsgUtf8 = (pRspInfo ? GbkToUtf8(pRspInfo->ErrorMsg) : "");
	XLOG_INFO("<OnRspSettlementInfoConfirm>, ConfirmDate=[{}], ConfirmTime=[{}], AccountID=[{}], ErrorID=[{}], ErrorMsg=[{}], nRequestID=[{}], isLast=[{}]",
		pSettlementInfoConfirm ? pSettlementInfoConfirm->ConfirmDate : "",
		pSettlementInfoConfirm ? pSettlementInfoConfirm->ConfirmTime : "",
		pSettlementInfoConfirm ? pSettlementInfoConfirm->AccountID : "",
		pRspInfo ? pRspInfo->ErrorID : -1,
		errorMsgUtf8,
		nRequestID,
		bIsLast);
	// this->ReqQryInvestorPosition();
	// this->ReqQryTradingAccount();
	// this->ReqQryInvestorPositionDetail();

	// request sell
	if (status == false && !isInteractiveMode) {
		for (auto it = strategys.begin(); it != strategys.end(); ++it)
		{
			if (it->second.isSell)
			{
				auto orderRef = this->ReqOrderInsert(it->second.id,THOST_FTDC_D_Sell, false, it->second.price, it->first);
				it->second.orderRef = orderRef;
			}
			else
			{
				auto orderRef = this->ReqOrderInsert(it->second.id, THOST_FTDC_D_Buy, false, it->second.price, it->first);
				it->second.orderRef = orderRef;
			}
		}
		status = true;
	}
};


void CTraderSpi::OnRtnOrder(CThostFtdcOrderField *pOrder)
{
	if (SessionList.find(pOrder->SessionID) != SessionList.end()) {
		std::string statusMsgUtf8 = GbkToUtf8(pOrder->StatusMsg);
		XLOG_INFO("<OnRtnOrder> localSessionID=[{}], localInstrumentID=[{}], SessionID=[{}],RequestID=[{}],InstrumentID=[{}],Direction=[{}], CombOffsetFlag=[{}], OrderSysID=[{}], OrderStatus=[{}], StatusMsg=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8}], SequenceNo=[{}], OrderLocalID=[{}], OrderRef=[{}]", SessionID, g_chInstrumentID, pOrder->SessionID, pOrder->RequestID, pOrder->InstrumentID, pOrder->Direction, pOrder->CombOffsetFlag, pOrder->OrderSysID, pOrder->OrderStatus, statusMsgUtf8, pOrder->LimitPrice, pOrder->StopPrice, pOrder->SequenceNo, pOrder->OrderLocalID, pOrder->OrderRef);
		
		// 查找策略（在更外层作用域声明，以便后续代码使用）
		auto strategyIt = strategys.find(pOrder->RequestID);
		
		// 检查是否是交互式订单并更新状态
		// 交互式订单的 RequestID 范围是 >= 10000 (localOrderID + 10000)
		bool isInteractiveOrder = (pOrder->RequestID >= 10000);
		if (!isInteractiveOrder && strategyIt != strategys.end()) {
			// 也检查 strategys 中是否有以 "interactive" 开头的策略
			isInteractiveOrder = (strategyIt->second.id.find("interactive") == 0);
		}
		
		// 如果是交互式订单，更新订单状态
		if (isInteractiveOrder) {
			InteractiveOrderUpdate update;
			update.orderSysID = std::string(pOrder->OrderSysID);
			update.orderStatus = pOrder->OrderStatus;
			update.statusMsg = GbkToUtf8(pOrder->StatusMsg);
			interactiveOrderUpdates[pOrder->RequestID] = update;
			XLOG_INFO("<OnRtnOrder> Updated interactive order status, RequestID=[{}], OrderSysID=[{}], OrderStatus=[{}]", pOrder->RequestID, pOrder->OrderSysID, pOrder->OrderStatus);
		}
		
		if (pOrder->OrderStatus == THOST_FTDC_OST_NoTradeQueueing || pOrder->OrderStatus == THOST_FTDC_OST_AllTraded)
		{
			if (strategyIt != strategys.end())
			{
				Strategy strategy = strategyIt->second;
				auto strategy_id = atoi(pOrder->OrderSysID);
				XLOG_INFO("<OnRtnOrder> strategyId=[{}],RequestID=[{}],Direction=[{}], CombOffsetFlag=[{}], OrderSysID=[{}], OrderStatus=[{}], LimitPrice=[{:.8f}], StopPrice=[{:.8f}]", strategy.id, pOrder->RequestID, pOrder->Direction, pOrder->CombOffsetFlag, pOrder->OrderSysID, pOrder->OrderStatus, pOrder->LimitPrice, pOrder->StopPrice);
				strcpy(strategy.orderSysID, pOrder->OrderSysID);
				strategys.erase(pOrder->RequestID);
				strategys.insert(std::make_pair(strategy_id, strategy));
			}
		} else if (pOrder->OrderStatus == THOST_FTDC_OST_Canceled) {
			// retry after 10s interval and retry 10 times
			if (strategyIt != strategys.end())
			{
				if (strategyIt->second.retry > 0) {
					auto strategy = strategyIt->second;
					strategy.isRetry = true;
					int reqID = this->nRequestID++;
					strategys.erase(nRequestID);
					strategys.insert(std::make_pair(reqID, strategy));
					XLOG_INFO("retry sell again with old, first=[{}], second=[{}], price=[{}], isRetry=[{}],retry=[{}]", strategyIt->first, strategy.id, strategy.price, strategy.isRetry, strategy.retry);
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
		Strategy strategy = it->second;
		// 检查是否是交互模式的订单（strategy.id 以 "interactive" 开头）
		bool isInteractiveOrder = (strategy.id.find("interactive") == 0);
		
		auto new_strategy_id = nRequestID++;
		XLOG_INFO("<OnRtnTrade> strategyId=[{}], UserID=[{}], OrderSysID=[{}], SequenceNo=[{}], Direction=[{}], OffsetFlag=[{}], Price=[{:.8f}]", strategy.id, pTrade->UserID, pTrade->OrderSysID, pTrade->SequenceNo, pTrade->Direction, pTrade->OffsetFlag, pTrade->Price);
		
		// 交互模式的订单不执行自动重新下单逻辑
		if (!isInteractiveOrder) {
			if (strategy.isSell)
			{
				strategy.price = strategy.price - strategy.step;
				strategy.isSell = false;
				strategy.today = true;
				auto orderRef = this->ReqOrderInsert(strategy.id, THOST_FTDC_D_Buy, false, strategy.price, new_strategy_id);
				strategy.orderRef = orderRef;
			}
			else
			{
				strategy.price = strategy.price + strategy.step;
				strategy.isSell = true;
				strategy.today = true;
				auto orderRef = this->ReqOrderInsert(strategy.id, THOST_FTDC_D_Sell, false, strategy.price, new_strategy_id);
				strategy.orderRef = orderRef;
			}
			strategys.erase(strategy_id);
			strategys.insert(std::make_pair(new_strategy_id, strategy));
		} else {
			// 交互模式的订单，只从策略列表中移除，不自动重新下单
			strategys.erase(strategy_id);
		}
	}
};