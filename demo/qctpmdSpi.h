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
		XLOG_INFO("OnFrontConnected\n");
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
		XLOG_INFO("login num = {}\n", num);
	}

	void ReqUserLogout()
	{
		CThostFtdcUserLogoutField a = { 0 };
		strcpy(a.BrokerID, g_chBrokerID);
		strcpy(a.UserID, g_chUserID);
		int num = m_pUserMdApi->ReqUserLogout(&a, 1);
		XLOG_INFO("logout num = {}\n", num);
	}

	virtual void OnHeartBeatWarning(int nTimeLapse)
	{
		XLOG_INFO("<OnHeartBeatWarning>, nTimeLapse: [{}]", nTimeLapse);
	}

	virtual void OnFrontDisconnected(int nReason)
	{
		XLOG_INFO("<OnFrontDisconnected> nReason= = [{}]", nReason);
	}

	// 当客户端发出登录请求之后，该方法会被调用，通知客户端登录是否成功
	virtual void OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin,
		CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspUserLogin>\n");
		if (pRspUserLogin)
		{
			XLOG_INFO("TradingDay [{}]", pRspUserLogin->TradingDay);
			XLOG_INFO("LoginTime [{}]", pRspUserLogin->LoginTime);
			XLOG_INFO("BrokerID [{}]", pRspUserLogin->BrokerID);
			XLOG_INFO("UserID [{}]", pRspUserLogin->UserID);
			XLOG_INFO("SystemName [{}]", pRspUserLogin->SystemName);
			XLOG_INFO("MaxOrderRef [{}]", pRspUserLogin->MaxOrderRef);
			XLOG_INFO("SHFETime [{}]", pRspUserLogin->SHFETime);
			XLOG_INFO("DCETime [{}]", pRspUserLogin->DCETime);
			XLOG_INFO("CZCETime [{}]", pRspUserLogin->CZCETime);
			XLOG_INFO("FFEXTime [{}]", pRspUserLogin->FFEXTime);
			XLOG_INFO("INETime [{}]", pRspUserLogin->INETime);
			XLOG_INFO("FrontID [{}]", pRspUserLogin->FrontID);
			XLOG_INFO("SessionID [{}]", pRspUserLogin->SessionID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspUserLogin>\n");
		if (pRspInfo->ErrorID != 0) {
			// 端登失败，客户端需进行错误处理
			XLOG_INFO("Failed to login, errorcode={} errormsg={} requestid={} chain = {}",
				pRspInfo->ErrorID, pRspInfo->ErrorMsg, nRequestID, bIsLast);
			cin.get();
			cin.ignore();
			exit(-1);
		}
	}

	///登出请求响应
	virtual void OnRspUserLogout(CThostFtdcUserLogoutField* pUserLogout, CThostFtdcRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspUserLogout>\n");
		if (pUserLogout)
		{
			XLOG_INFO("BrokerID [{}]", pUserLogout->BrokerID);
			XLOG_INFO("UserID [{}]", pUserLogout->UserID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspUserLogout>\n");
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
				XLOG_INFO((result == 0) ? "退订行情请求1......发送成功\n" : "退订行情请求1......发送失败，错误序号=[{}]", result);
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
				XLOG_INFO((result == 0) ? "退订行情请求2......发送成功\n" : "退订行情请求2......发送失败，错误序号=[{}]", result);
			}
		}
	}

	virtual void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspUnSubMarketData>\n");
		if (pSpecificInstrument)
		{
			XLOG_INFO("InstrumentID [{}]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspUnSubMarketData>\n");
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
				XLOG_INFO((result == 0) ? "订阅行情请求1......发送成功\n" : "订阅行情请求1......发送失败，错误序号=[{}]", result);
			}
			else if (count1 == md_InstrumentID.size() / 500)
			{
				int count2 = 0;
				for (count2; count2 < md_InstrumentID.size() % 500; count2++)
				{
					ppInstrumentID[count2] = const_cast<char *>(md_InstrumentID.at(md_num).c_str());
					md_num++;
				}
				XLOG_INFO("send subscribe request [{}] \n", count2);
				int result = m_pUserMdApi->SubscribeMarketData(ppInstrumentID, count2);
				XLOG_INFO((result == 0) ? "订阅行情请求2......发送成功\n" : "订阅行情请求2......发送失败，错误序号=[{}]", result);
			}
		}
	}

	virtual void OnRspSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspSubMarketData>\n");
		if (pSpecificInstrument)
		{
			XLOG_INFO("InstrumentID [{}]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspSubMarketData>\n");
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
		XLOG_INFO("%02d:%02d:%02d.%03d\t",
			systm->tm_hour,
			systm->tm_min,
			systm->tm_sec,
			static_cast<int>(now_ms.count()));
		XLOG_INFO("<OnRtnDepthMarketData>");
		if (pDepthMarketData)
		{
			XLOG_INFO("TradingDay [{}]", pDepthMarketData->TradingDay);
			XLOG_INFO("InstrumentID [{}]", pDepthMarketData->InstrumentID);
			XLOG_INFO("ExchangeID [{}]", pDepthMarketData->ExchangeID);
			XLOG_INFO("ExchangeInstID [{}]", pDepthMarketData->ExchangeInstID);
			XLOG_INFO("UpdateTime [{}]", pDepthMarketData->UpdateTime);
			XLOG_INFO("ActionDay [{}]", pDepthMarketData->ActionDay);
			XLOG_INFO("Volume [{}]", pDepthMarketData->Volume);
			XLOG_INFO("UpdateMillisec [{}]", pDepthMarketData->UpdateMillisec);
			XLOG_INFO("BidVolume1 [{}]", pDepthMarketData->BidVolume1);
			XLOG_INFO("AskVolume1 [{}]", pDepthMarketData->AskVolume1);
			XLOG_INFO("BidVolume2 [{}]", pDepthMarketData->BidVolume2);
			XLOG_INFO("AskVolume2 [{}]", pDepthMarketData->AskVolume2);
			XLOG_INFO("BidVolume3 [{}]", pDepthMarketData->BidVolume3);
			XLOG_INFO("AskVolume3 [{}]", pDepthMarketData->AskVolume3);
			XLOG_INFO("BidVolume4 [{}]", pDepthMarketData->BidVolume4);
			XLOG_INFO("AskVolume4 [{}]", pDepthMarketData->AskVolume4);
			XLOG_INFO("BidVolume5 [{}]", pDepthMarketData->BidVolume5);
			XLOG_INFO("AskVolume5 [{}]", pDepthMarketData->AskVolume5);
			XLOG_INFO("LastPrice [%.8lf]", (pDepthMarketData->LastPrice > 10000000) ? 0 : pDepthMarketData->LastPrice);
			XLOG_INFO("PreSettlementPrice [%.8lf]", (pDepthMarketData->PreSettlementPrice > 10000000) ? 0 : pDepthMarketData->PreSettlementPrice);
			XLOG_INFO("PreClosePrice [%.8lf]", (pDepthMarketData->PreClosePrice > 10000000) ? 0 : pDepthMarketData->PreClosePrice);
			XLOG_INFO("PreOpenInterest [%.8lf]", (pDepthMarketData->PreOpenInterest > 10000000) ? 0 : pDepthMarketData->PreOpenInterest);
			XLOG_INFO("OpenPrice [%.8lf]", (pDepthMarketData->OpenPrice > 10000000) ? 0 : pDepthMarketData->OpenPrice);
			XLOG_INFO("HighestPrice [%.8lf]", (pDepthMarketData->HighestPrice > 10000000) ? 0 : pDepthMarketData->HighestPrice);
			XLOG_INFO("LowestPrice [%.8lf]", (pDepthMarketData->LowestPrice > 10000000) ? 0 : pDepthMarketData->LowestPrice);
			XLOG_INFO("Turnover [%.8lf]", (pDepthMarketData->Turnover > 10000000) ? 0 : pDepthMarketData->Turnover);
			XLOG_INFO("OpenInterest [%.8lf]", (pDepthMarketData->OpenInterest > 10000000) ? 0 : pDepthMarketData->OpenInterest);
			XLOG_INFO("ClosePrice [%.8lf]", (pDepthMarketData->ClosePrice > 10000000) ? 0 : pDepthMarketData->ClosePrice);
			XLOG_INFO("SettlementPrice [%.8lf]", (pDepthMarketData->SettlementPrice > 10000000) ? 0 : pDepthMarketData->SettlementPrice);
			XLOG_INFO("UpperLimitPrice [%.8lf]", (pDepthMarketData->UpperLimitPrice > 10000000) ? 0 : pDepthMarketData->UpperLimitPrice);
			XLOG_INFO("LowerLimitPrice [%.8lf]", (pDepthMarketData->LowerLimitPrice > 10000000) ? 0 : pDepthMarketData->LowerLimitPrice);
			XLOG_INFO("PreDelta [%.8lf]", (pDepthMarketData->PreDelta > 10000000) ? 0 : pDepthMarketData->PreDelta);
			XLOG_INFO("CurrDelta [%.8lf]", (pDepthMarketData->CurrDelta > 10000000) ? 0 : pDepthMarketData->CurrDelta);
			XLOG_INFO("BidPrice1 [%.8lf]", (pDepthMarketData->BidPrice1 > 10000000) ? 0 : pDepthMarketData->BidPrice1);
			XLOG_INFO("AskPrice1 [%.8lf]", (pDepthMarketData->AskPrice1 > 10000000) ? 0 : pDepthMarketData->AskPrice1);
			XLOG_INFO("BidPrice2 [%.8lf]", (pDepthMarketData->BidPrice2 > 10000000) ? 0 : pDepthMarketData->BidPrice2);
			XLOG_INFO("AskPrice2 [%.8lf]", (pDepthMarketData->AskPrice2 > 10000000) ? 0 : pDepthMarketData->AskPrice2);
			XLOG_INFO("BidPrice3 [%.8lf]", (pDepthMarketData->BidPrice3 > 10000000) ? 0 : pDepthMarketData->BidPrice3);
			XLOG_INFO("AskPrice3 [%.8lf]", (pDepthMarketData->AskPrice3 > 10000000) ? 0 : pDepthMarketData->AskPrice3);
			XLOG_INFO("BidPrice4 [%.8lf]", (pDepthMarketData->BidPrice4 > 10000000) ? 0 : pDepthMarketData->BidPrice4);
			XLOG_INFO("AskPrice4 [%.8lf]", (pDepthMarketData->AskPrice4 > 10000000) ? 0 : pDepthMarketData->AskPrice4);
			XLOG_INFO("BidPrice5 [%.8lf]", (pDepthMarketData->BidPrice5 > 10000000) ? 0 : pDepthMarketData->BidPrice5);
			XLOG_INFO("AskPrice5 [%.8lf]", (pDepthMarketData->AskPrice5 > 10000000) ? 0 : pDepthMarketData->AskPrice5);
			XLOG_INFO("AveragePrice [%.8lf]", (pDepthMarketData->AveragePrice > 10000000) ? 0 : pDepthMarketData->AveragePrice);
		}
		XLOG_INFO("</OnRtnDepthMarketData>\n");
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
				XLOG_INFO((result == 0) ? "订阅询价请求1......发送成功\n" : "订阅询价请求1......发送失败，错误序号=[{}]", result);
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
				XLOG_INFO((result == 0) ? "订阅询价请求2......发送成功\n" : "订阅询价请求2......发送失败，错误序号=[{}]", result);
			}
		}
	}

	virtual void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			XLOG_INFO("InstrumentID [{}]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspSubForQuoteRsp>\n");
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
				XLOG_INFO((result == 0) ? "退订询价请求1......发送成功\n" : "退订询价请求1......发送失败，错误序号=[{}]", result);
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
				XLOG_INFO((result == 0) ? "退订询价请求2......发送成功\n" : "退订询价请求2......发送失败，错误序号=[{}]", result);
			}
		}
	}

	virtual void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspUnSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			XLOG_INFO("InstrumentID [{}]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspUnSubForQuoteRsp>\n");
		if (bIsLast)
		{
			//SetEvent(xinhao);
		}
	};

	///询价通知
	virtual void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField *pForQuoteRsp)
	{
		XLOG_INFO("<OnRtnForQuoteRsp>\n");
		if (pForQuoteRsp)
		{
			XLOG_INFO("TradingDay [{}]", pForQuoteRsp->TradingDay);
			XLOG_INFO("InstrumentID [{}]", pForQuoteRsp->InstrumentID);
			XLOG_INFO("ForQuoteSysID [{}]", pForQuoteRsp->ForQuoteSysID);
			XLOG_INFO("ForQuoteTime [{}]", pForQuoteRsp->ForQuoteTime);
			XLOG_INFO("ActionDay [{}]", pForQuoteRsp->ActionDay);
			XLOG_INFO("ExchangeID [{}]", pForQuoteRsp->ExchangeID);
		}
		XLOG_INFO("</OnRtnForQuoteRsp>\n");
	}

	void ReqQryMulticastInstrument()
	{
		string new_TopicID;
		XLOG_INFO("请输入TopicID的值:\n");
		cin >> new_TopicID;

		CThostFtdcQryMulticastInstrumentField a = { 0 };
		a.TopicID = atoi(new_TopicID.c_str());
		//strcpy(a.InstrumentID, "");
		int b = m_pUserMdApi->ReqQryMulticastInstrument(&a, nRequestID++);
		XLOG_INFO((b == 0) ? "请求查询组播合约......发送成功\n" : "请求查询组播合约......发送失败，序号=[{}]", b);
	}

	virtual void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField *pMulticastInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		XLOG_INFO("<OnRspQryMulticastInstrument>\n");
		if (pMulticastInstrument)
		{
			XLOG_INFO("InstrumentID [{}]", pMulticastInstrument->InstrumentID);
			XLOG_INFO("TopicID [{}]", pMulticastInstrument->TopicID);
			XLOG_INFO("InstrumentNo [{}]", pMulticastInstrument->InstrumentNo);
			XLOG_INFO("VolumeMultiple [{}]", pMulticastInstrument->VolumeMultiple);
			XLOG_INFO("CodePrice [%.8lf]", (pMulticastInstrument->CodePrice > 10000000) ? 0 : pMulticastInstrument->CodePrice);
			XLOG_INFO("PriceTick [%.8lf]", (pMulticastInstrument->PriceTick > 10000000) ? 0 : pMulticastInstrument->PriceTick);
		}
		if (pRspInfo)
		{
			XLOG_INFO("ErrorMsg [{}]", pRspInfo->ErrorMsg);
			XLOG_INFO("ErrorID [{}]", pRspInfo->ErrorID);
		}
		XLOG_INFO("nRequestID [{}]", nRequestID);
		XLOG_INFO("bIsLast [{}]", bIsLast);
		XLOG_INFO("</OnRspQryMulticastInstrument>\n");
	};

private:
	CThostFtdcMdApi *m_pUserMdApi;
	TThostFtdcBrokerIDType g_chBrokerID;
	TThostFtdcUserIDType g_chUserID;
	TThostFtdcPasswordType g_chPassword;
};
