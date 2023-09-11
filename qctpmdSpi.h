#pragma once
#include "stdafx.h"
#include <list>
#include <iostream>
#include <sstream>
#include <cstring>
#include <stdio.h>
#include <time.h>
#include "ThostFtdcTraderApi.h"
#include "ThostFtdcMdApi.h"
#include "DataCollect.h"
#include "getconfig.h"
#include "traderApi.h"
#include "traderSpi.h"
#include "define.h"
#include <vector>
#include <map>
#include <thread>
#include "timing.h"

using namespace std;

// market data
class QCTPMdSpi : public CThostFtdcMdSpi
{
public:
	// 构造函数，需要一个有效的指向CThostFtdcMduserApi实例的指针
	QCTPMdSpi(CThostFtdcMdApi *pUserApi) : m_pUserMdApi(pUserApi) {
		strcpy(g_chBrokerID, getConfig("config", "BrokerID").c_str());
		strcpy(g_chUserID, getConfig("config", "UserID").c_str());
		strcpy(g_chPassword, getConfig("config", "Password").c_str());
	}
	~QCTPMdSpi() {}
	// 当客户端与交易托管系统建立起通信连接，客户端需要进行登录
	void deletemyself()
	{
		delete this;
	}

	virtual void OnFrontConnected()
	{
		LOG("OnFrontConnected\n");
		ReqUserLogin();
	}

	void RegisterFensUserInfo()
	{
		CThostFtdcFensUserInfoField pFens = { 0 };
		strcpy(pFens.BrokerID, g_chBrokerID);
		strcpy(pFens.UserID, g_chUserID);
		pFens.LoginMode = THOST_FTDC_LM_Trade;
		m_pUserMdApi->RegisterFensUserInfo(&pFens);
	}

	void ReqUserLogin()
	{
		CThostFtdcReqUserLoginField reqUserLogin = { 0 };
		strcpy(reqUserLogin.BrokerID, g_chBrokerID);
		strcpy(reqUserLogin.UserID, g_chUserID);
		strcpy(reqUserLogin.Password, g_chPassword);
		printf("start login\n");
		int num = m_pUserMdApi->ReqUserLogin(&reqUserLogin, 2);
		LOG("login num = %d\n", num);
	}

	void ReqUserLogout()
	{
		CThostFtdcUserLogoutField a = { 0 };
		strcpy(a.BrokerID, g_chBrokerID);
		strcpy(a.UserID, g_chUserID);
		int num = m_pUserMdApi->ReqUserLogout(&a, 1);
		LOG("\tlogout num = %d\n", num);
	}

	virtual void OnHeartBeatWarning(int nTimeLapse)
	{
		LOG("<OnHeartBeatWarning>, nTimeLapse: [%d]\n", nTimeLapse);
	}

	virtual void OnFrontDisconnected(int nReason)
	{
		LOG("<OnFrontDisconnected> nReason= = [%d]\n", nReason);
	}

	// 当客户端发出登录请求之后，该方法会被调用，通知客户端登录是否成功
	virtual void OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin,
		CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUserLogin>\n");
		if (pRspUserLogin)
		{
			LOG("\tTradingDay [%s]\n", pRspUserLogin->TradingDay);
			LOG("\tLoginTime [%s]\n", pRspUserLogin->LoginTime);
			LOG("\tBrokerID [%s]\n", pRspUserLogin->BrokerID);
			LOG("\tUserID [%s]\n", pRspUserLogin->UserID);
			LOG("\tSystemName [%s]\n", pRspUserLogin->SystemName);
			LOG("\tMaxOrderRef [%s]\n", pRspUserLogin->MaxOrderRef);
			LOG("\tSHFETime [%s]\n", pRspUserLogin->SHFETime);
			LOG("\tDCETime [%s]\n", pRspUserLogin->DCETime);
			LOG("\tCZCETime [%s]\n", pRspUserLogin->CZCETime);
			LOG("\tFFEXTime [%s]\n", pRspUserLogin->FFEXTime);
			LOG("\tINETime [%s]\n", pRspUserLogin->INETime);
			LOG("\tFrontID [%d]\n", pRspUserLogin->FrontID);
			LOG("\tSessionID [%d]\n", pRspUserLogin->SessionID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspUserLogin>\n");
		if (pRspInfo->ErrorID != 0) {
			// 端登失败，客户端需进行错误处理
			LOG("\tFailed to login, errorcode=%d errormsg=%s requestid=%d chain = %d",
				pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
			cin.get();
			cin.ignore();
			exit(-1);
		}
	}

	///登出请求响应
	virtual void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUserLogout>\n");
		if (pUserLogout)
		{
			LOG("\tBrokerID [%s]\n", pUserLogout->BrokerID);
			LOG("\tUserID [%s]\n", pUserLogout->UserID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspUserLogout>\n");
		//SetEvent(xinhao);
		//pUserApi->Release();
	}

	void UnSubscribeMarketData()
	{
		int md_num = 0;
		char **ppInstrumentID = new char*[5000];
		for (int count1 = 0; count1 <= md_InstrumentID.size() / 500; count1++)
		{
			if (count1 < md_InstrumentID.size() / 500)
			{
				int a = 0;
				for (a; a < 500; a++)
				{
					ppInstrumentID[a] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->UnSubscribeMarketData(ppInstrumentID, a);
				LOG((result == 0) ? "退订行情请求1......发送成功\n" : "退订行情请求1......发送失败，错误序号=[%d]\n", result);
			}
			else if (count1 == md_InstrumentID.size() / 500)
			{
				int count2 = 0;
				for (count2; count2 < md_InstrumentID.size() % 500; count2++)
				{
					ppInstrumentID[count2] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->UnSubscribeMarketData(ppInstrumentID, count2);
				LOG((result == 0) ? "退订行情请求2......发送成功\n" : "退订行情请求2......发送失败，错误序号=[%d]\n", result);
			}
		}
	}

	virtual void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUnSubMarketData>\n");
		if (pSpecificInstrument)
		{
			LOG("\tInstrumentID [%s]\n", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspUnSubMarketData>\n");
		if (bIsLast)
		{
			//SetEvent(xinhao);
		}
	};

	void SubscribeMarketData()
	{
		int md_num = 0;
		char **ppInstrumentID = new char*[5000];
		for (int count1 = 0; count1 <= md_InstrumentID.size() / 500; count1++)
		{
			if (count1 < md_InstrumentID.size() / 500)
			{
				int a = 0;
				for (a; a < 500; a++)
				{
					ppInstrumentID[a] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->SubscribeMarketData(ppInstrumentID, a);
				LOG((result == 0) ? "订阅行情请求1......发送成功\n" : "订阅行情请求1......发送失败，错误序号=[%d]\n", result);
			}
			else if (count1 == md_InstrumentID.size() / 500)
			{
				int count2 = 0;
				for (count2; count2 < md_InstrumentID.size() % 500; count2++)
				{
					ppInstrumentID[count2] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				LOG("send subscribe request [%d] \n", count2);
				int result = m_pUserMdApi->SubscribeMarketData(ppInstrumentID, count2);
				LOG((result == 0) ? "订阅行情请求2......发送成功\n" : "订阅行情请求2......发送失败，错误序号=[%d]\n", result);
			}
		}
	}

	virtual void OnRspSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspSubMarketData>\n");
		if (pSpecificInstrument)
		{
			LOG("\tInstrumentID [%s]\n", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspSubMarketData>\n");
		if (bIsLast)
		{
			//SetEvent(xinhao);
		}
	};

	///深度行情通知
	virtual void OnRtnDepthMarketData(CThostFtdcDepthMarketDataField *pDepthMarketData)
	{
		//获取系统时间
		auto now = std::chrono::system_clock::now();
		auto now_c = std::chrono::system_clock::to_time_t(now);
		auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
		auto systm = std::localtime(&now_c);
		LOG("%02d:%02d:%02d.%03d\t",
			systm->tm_hour,
			systm->tm_min,
			systm->tm_sec,
			static_cast<int>(now_ms.count()));
		LOG("<OnRtnDepthMarketData>");
		if (pDepthMarketData)
		{
			LOG("\tTradingDay [%s]\n", pDepthMarketData->TradingDay);
			LOG("\tInstrumentID [%s]", pDepthMarketData->InstrumentID);
			LOG("\tExchangeID [%s]", pDepthMarketData->ExchangeID);
			LOG("\tExchangeInstID [%s]\n", pDepthMarketData->ExchangeInstID);
			LOG("\tUpdateTime [%s]", pDepthMarketData->UpdateTime);
			LOG("\tActionDay [%s]\n", pDepthMarketData->ActionDay);
			LOG("\tVolume [%d]\n", pDepthMarketData->Volume);
			LOG("\tUpdateMillisec [%d]", pDepthMarketData->UpdateMillisec);
			LOG("\tBidVolume1 [%d]\n", pDepthMarketData->BidVolume1);
			LOG("\tAskVolume1 [%d]\n", pDepthMarketData->AskVolume1);
			LOG("\tBidVolume2 [%d]\n", pDepthMarketData->BidVolume2);
			LOG("\tAskVolume2 [%d]\n", pDepthMarketData->AskVolume2);
			LOG("\tBidVolume3 [%d]\n", pDepthMarketData->BidVolume3);
			LOG("\tAskVolume3 [%d]\n", pDepthMarketData->AskVolume3);
			LOG("\tBidVolume4 [%d]\n", pDepthMarketData->BidVolume4);
			LOG("\tAskVolume4 [%d]\n", pDepthMarketData->AskVolume4);
			LOG("\tBidVolume5 [%d]\n", pDepthMarketData->BidVolume5);
			LOG("\tAskVolume5 [%d]\n", pDepthMarketData->AskVolume5);
			LOG("\tLastPrice [%.8lf]\n", (pDepthMarketData->LastPrice > 10000000) ? 0 : pDepthMarketData->LastPrice);
			LOG("\tPreSettlementPrice [%.8lf]\n", (pDepthMarketData->PreSettlementPrice > 10000000) ? 0 : pDepthMarketData->PreSettlementPrice);
			LOG("\tPreClosePrice [%.8lf]\n", (pDepthMarketData->PreClosePrice > 10000000) ? 0 : pDepthMarketData->PreClosePrice);
			LOG("\tPreOpenInterest [%.8lf]\n", (pDepthMarketData->PreOpenInterest > 10000000) ? 0 : pDepthMarketData->PreOpenInterest);
			LOG("\tOpenPrice [%.8lf]\n", (pDepthMarketData->OpenPrice > 10000000) ? 0 : pDepthMarketData->OpenPrice);
			LOG("\tHighestPrice [%.8lf]\n", (pDepthMarketData->HighestPrice > 10000000) ? 0 : pDepthMarketData->HighestPrice);
			LOG("\tLowestPrice [%.8lf]\n", (pDepthMarketData->LowestPrice > 10000000) ? 0 : pDepthMarketData->LowestPrice);
			LOG("\tTurnover [%.8lf]\n", (pDepthMarketData->Turnover > 10000000) ? 0 : pDepthMarketData->Turnover);
			LOG("\tOpenInterest [%.8lf]\n", (pDepthMarketData->OpenInterest > 10000000) ? 0 : pDepthMarketData->OpenInterest);
			LOG("\tClosePrice [%.8lf]\n", (pDepthMarketData->ClosePrice > 10000000) ? 0 : pDepthMarketData->ClosePrice);
			LOG("\tSettlementPrice [%.8lf]\n", (pDepthMarketData->SettlementPrice > 10000000) ? 0 : pDepthMarketData->SettlementPrice);
			LOG("\tUpperLimitPrice [%.8lf]\n", (pDepthMarketData->UpperLimitPrice > 10000000) ? 0 : pDepthMarketData->UpperLimitPrice);
			LOG("\tLowerLimitPrice [%.8lf]\n", (pDepthMarketData->LowerLimitPrice > 10000000) ? 0 : pDepthMarketData->LowerLimitPrice);
			LOG("\tPreDelta [%.8lf]\n", (pDepthMarketData->PreDelta > 10000000) ? 0 : pDepthMarketData->PreDelta);
			LOG("\tCurrDelta [%.8lf]\n", (pDepthMarketData->CurrDelta > 10000000) ? 0 : pDepthMarketData->CurrDelta);
			LOG("\tBidPrice1 [%.8lf]\n", (pDepthMarketData->BidPrice1 > 10000000) ? 0 : pDepthMarketData->BidPrice1);
			LOG("\tAskPrice1 [%.8lf]\n", (pDepthMarketData->AskPrice1 > 10000000) ? 0 : pDepthMarketData->AskPrice1);
			LOG("\tBidPrice2 [%.8lf]\n", (pDepthMarketData->BidPrice2 > 10000000) ? 0 : pDepthMarketData->BidPrice2);
			LOG("\tAskPrice2 [%.8lf]\n", (pDepthMarketData->AskPrice2 > 10000000) ? 0 : pDepthMarketData->AskPrice2);
			LOG("\tBidPrice3 [%.8lf]\n", (pDepthMarketData->BidPrice3 > 10000000) ? 0 : pDepthMarketData->BidPrice3);
			LOG("\tAskPrice3 [%.8lf]\n", (pDepthMarketData->AskPrice3 > 10000000) ? 0 : pDepthMarketData->AskPrice3);
			LOG("\tBidPrice4 [%.8lf]\n", (pDepthMarketData->BidPrice4 > 10000000) ? 0 : pDepthMarketData->BidPrice4);
			LOG("\tAskPrice4 [%.8lf]\n", (pDepthMarketData->AskPrice4 > 10000000) ? 0 : pDepthMarketData->AskPrice4);
			LOG("\tBidPrice5 [%.8lf]\n", (pDepthMarketData->BidPrice5 > 10000000) ? 0 : pDepthMarketData->BidPrice5);
			LOG("\tAskPrice5 [%.8lf]\n", (pDepthMarketData->AskPrice5 > 10000000) ? 0 : pDepthMarketData->AskPrice5);
			LOG("\tAveragePrice [%.8lf]\n", (pDepthMarketData->AveragePrice > 10000000) ? 0 : pDepthMarketData->AveragePrice);
		}
		LOG("</OnRtnDepthMarketData>\n");
	};

	///订阅询价请求
	void SubscribeForQuoteRsp()
	{
		int md_num = 0;
		char **ppInstrumentID = new char*[5000];
		for (int count1 = 0; count1 <= md_InstrumentID.size() / 500; count1++)
		{
			if (count1 < md_InstrumentID.size() / 500)
			{
				int a = 0;
				for (a; a < 500; a++)
				{
					ppInstrumentID[a] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->SubscribeForQuoteRsp(ppInstrumentID, a);
				LOG((result == 0) ? "订阅询价请求1......发送成功\n" : "订阅询价请求1......发送失败，错误序号=[%d]\n", result);
			}
			else if (count1 == md_InstrumentID.size() / 500)
			{
				int count2 = 0;
				for (count2; count2 < md_InstrumentID.size() % 500; count2++)
				{
					ppInstrumentID[count2] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->SubscribeForQuoteRsp(ppInstrumentID, count2);
				LOG((result == 0) ? "订阅询价请求2......发送成功\n" : "订阅询价请求2......发送失败，错误序号=[%d]\n", result);
			}
		}
	}

	virtual void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			LOG("\tInstrumentID [%s]\n", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspSubForQuoteRsp>\n");
		if (bIsLast)
		{
			//SetEvent(xinhao);
		}
	};

	void UnSubscribeForQuoteRsp()
	{
		int md_num = 0;
		char **ppInstrumentID = new char*[5000];
		for (int count1 = 0; count1 <= md_InstrumentID.size() / 500; count1++)
		{
			if (count1 < md_InstrumentID.size() / 500)
			{
				int a = 0;
				for (a; a < 500; a++)
				{
					ppInstrumentID[a] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->UnSubscribeForQuoteRsp(ppInstrumentID, a);
				LOG((result == 0) ? "退订询价请求1......发送成功\n" : "退订询价请求1......发送失败，错误序号=[%d]\n", result);
			}
			else if (count1 == md_InstrumentID.size() / 500)
			{
				int count2 = 0;
				for (count2; count2 < md_InstrumentID.size() % 500; count2++)
				{
					ppInstrumentID[count2] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				int result = m_pUserMdApi->UnSubscribeForQuoteRsp(ppInstrumentID, count2);
				LOG((result == 0) ? "退订询价请求2......发送成功\n" : "退订询价请求2......发送失败，错误序号=[%d]\n", result);
			}
		}
	}

	virtual void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUnSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			LOG("\tInstrumentID [%s]\n", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspUnSubForQuoteRsp>\n");
		if (bIsLast)
		{
			//SetEvent(xinhao);
		}
	};

	///询价通知
	virtual void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField *pForQuoteRsp)
	{
		LOG("<OnRtnForQuoteRsp>\n");
		if (pForQuoteRsp)
		{
			LOG("\tTradingDay [%s]\n", pForQuoteRsp->TradingDay);
			LOG("\tInstrumentID [%s]\n", pForQuoteRsp->InstrumentID);
			LOG("\tForQuoteSysID [%s]\n", pForQuoteRsp->ForQuoteSysID);
			LOG("\tForQuoteTime [%s]\n", pForQuoteRsp->ForQuoteTime);
			LOG("\tActionDay [%s]\n", pForQuoteRsp->ActionDay);
			LOG("\tExchangeID [%s]\n", pForQuoteRsp->ExchangeID);
		}
		LOG("</OnRtnForQuoteRsp>\n");
	}

	void ReqQryMulticastInstrument()
	{
		string new_TopicID;
		LOG("请输入TopicID的值:\n");
		cin >> new_TopicID;

		CThostFtdcQryMulticastInstrumentField a = { 0 };
		a.TopicID = atoi(new_TopicID.c_str());
		//strcpy(a.InstrumentID, "");
		int b = m_pUserMdApi->ReqQryMulticastInstrument(&a, nRequestID++);
		LOG((b == 0) ? "请求查询组播合约......发送成功\n" : "请求查询组播合约......发送失败，序号=[%d]\n", b);
	}

	virtual void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField *pMulticastInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspQryMulticastInstrument>\n");
		if (pMulticastInstrument)
		{
			LOG("\tInstrumentID [%s]\n", pMulticastInstrument->InstrumentID);
			LOG("\tTopicID [%d]\n", pMulticastInstrument->TopicID);
			LOG("\tInstrumentNo [%d]\n", pMulticastInstrument->InstrumentNo);
			LOG("\tVolumeMultiple [%d]\n", pMulticastInstrument->VolumeMultiple);
			LOG("\tCodePrice [%.8lf]\n", (pMulticastInstrument->CodePrice > 10000000) ? 0 : pMulticastInstrument->CodePrice);
			LOG("\tPriceTick [%.8lf]\n", (pMulticastInstrument->PriceTick > 10000000) ? 0 : pMulticastInstrument->PriceTick);
		}
		if (pRspInfo)
		{
			LOG("\tErrorMsg [%s]\n", pRspInfo->ErrorMsg);
			LOG("\tErrorID [%d]\n", pRspInfo->ErrorID);
		}
		LOG("\tnRequestID [%d]\n", nRequestID);
		LOG("\tbIsLast [%d]\n", bIsLast);
		LOG("</OnRspQryMulticastInstrument>\n");
	};

private:
	CThostFtdcMdApi *m_pUserMdApi;
	TThostFtdcBrokerIDType g_chBrokerID;
	TThostFtdcUserIDType g_chUserID;
	TThostFtdcPasswordType g_chPassword;
};
