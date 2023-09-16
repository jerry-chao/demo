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
		LOG("logout num = %d\n", num);
	}

	virtual void OnHeartBeatWarning(int nTimeLapse)
	{
		LOG("<OnHeartBeatWarning>, nTimeLapse: [%d]", nTimeLapse);
	}

	virtual void OnFrontDisconnected(int nReason)
	{
		LOG("<OnFrontDisconnected> nReason= = [%d]", nReason);
	}

	// 当客户端发出登录请求之后，该方法会被调用，通知客户端登录是否成功
	virtual void OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin,
		CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUserLogin>\n");
		if (pRspUserLogin)
		{
			LOG("TradingDay [%s]", pRspUserLogin->TradingDay);
			LOG("LoginTime [%s]", pRspUserLogin->LoginTime);
			LOG("BrokerID [%s]", pRspUserLogin->BrokerID);
			LOG("UserID [%s]", pRspUserLogin->UserID);
			LOG("SystemName [%s]", pRspUserLogin->SystemName);
			LOG("MaxOrderRef [%s]", pRspUserLogin->MaxOrderRef);
			LOG("SHFETime [%s]", pRspUserLogin->SHFETime);
			LOG("DCETime [%s]", pRspUserLogin->DCETime);
			LOG("CZCETime [%s]", pRspUserLogin->CZCETime);
			LOG("FFEXTime [%s]", pRspUserLogin->FFEXTime);
			LOG("INETime [%s]", pRspUserLogin->INETime);
			LOG("FrontID [%d]", pRspUserLogin->FrontID);
			LOG("SessionID [%d]", pRspUserLogin->SessionID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
		LOG("</OnRspUserLogin>\n");
		if (pRspInfo->ErrorID != 0) {
			// 端登失败，客户端需进行错误处理
			LOG("Failed to login, errorcode=%d errormsg=%s requestid=%d chain = %d",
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
			LOG("BrokerID [%s]", pUserLogout->BrokerID);
			LOG("UserID [%s]", pUserLogout->UserID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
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
				LOG((result == 0) ? "退订行情请求1......发送成功\n" : "退订行情请求1......发送失败，错误序号=[%d]", result);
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
				LOG((result == 0) ? "退订行情请求2......发送成功\n" : "退订行情请求2......发送失败，错误序号=[%d]", result);
			}
		}
	}

	virtual void OnRspUnSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUnSubMarketData>\n");
		if (pSpecificInstrument)
		{
			LOG("InstrumentID [%s]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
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
				LOG((result == 0) ? "订阅行情请求1......发送成功\n" : "订阅行情请求1......发送失败，错误序号=[%d]", result);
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
				LOG((result == 0) ? "订阅行情请求2......发送成功\n" : "订阅行情请求2......发送失败，错误序号=[%d]", result);
			}
		}
	}

	virtual void OnRspSubMarketData(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspSubMarketData>\n");
		if (pSpecificInstrument)
		{
			LOG("InstrumentID [%s]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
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
			LOG("TradingDay [%s]", pDepthMarketData->TradingDay);
			LOG("InstrumentID [%s]", pDepthMarketData->InstrumentID);
			LOG("ExchangeID [%s]", pDepthMarketData->ExchangeID);
			LOG("ExchangeInstID [%s]", pDepthMarketData->ExchangeInstID);
			LOG("UpdateTime [%s]", pDepthMarketData->UpdateTime);
			LOG("ActionDay [%s]", pDepthMarketData->ActionDay);
			LOG("Volume [%d]", pDepthMarketData->Volume);
			LOG("UpdateMillisec [%d]", pDepthMarketData->UpdateMillisec);
			LOG("BidVolume1 [%d]", pDepthMarketData->BidVolume1);
			LOG("AskVolume1 [%d]", pDepthMarketData->AskVolume1);
			LOG("BidVolume2 [%d]", pDepthMarketData->BidVolume2);
			LOG("AskVolume2 [%d]", pDepthMarketData->AskVolume2);
			LOG("BidVolume3 [%d]", pDepthMarketData->BidVolume3);
			LOG("AskVolume3 [%d]", pDepthMarketData->AskVolume3);
			LOG("BidVolume4 [%d]", pDepthMarketData->BidVolume4);
			LOG("AskVolume4 [%d]", pDepthMarketData->AskVolume4);
			LOG("BidVolume5 [%d]", pDepthMarketData->BidVolume5);
			LOG("AskVolume5 [%d]", pDepthMarketData->AskVolume5);
			LOG("LastPrice [%.8lf]", (pDepthMarketData->LastPrice > 10000000) ? 0 : pDepthMarketData->LastPrice);
			LOG("PreSettlementPrice [%.8lf]", (pDepthMarketData->PreSettlementPrice > 10000000) ? 0 : pDepthMarketData->PreSettlementPrice);
			LOG("PreClosePrice [%.8lf]", (pDepthMarketData->PreClosePrice > 10000000) ? 0 : pDepthMarketData->PreClosePrice);
			LOG("PreOpenInterest [%.8lf]", (pDepthMarketData->PreOpenInterest > 10000000) ? 0 : pDepthMarketData->PreOpenInterest);
			LOG("OpenPrice [%.8lf]", (pDepthMarketData->OpenPrice > 10000000) ? 0 : pDepthMarketData->OpenPrice);
			LOG("HighestPrice [%.8lf]", (pDepthMarketData->HighestPrice > 10000000) ? 0 : pDepthMarketData->HighestPrice);
			LOG("LowestPrice [%.8lf]", (pDepthMarketData->LowestPrice > 10000000) ? 0 : pDepthMarketData->LowestPrice);
			LOG("Turnover [%.8lf]", (pDepthMarketData->Turnover > 10000000) ? 0 : pDepthMarketData->Turnover);
			LOG("OpenInterest [%.8lf]", (pDepthMarketData->OpenInterest > 10000000) ? 0 : pDepthMarketData->OpenInterest);
			LOG("ClosePrice [%.8lf]", (pDepthMarketData->ClosePrice > 10000000) ? 0 : pDepthMarketData->ClosePrice);
			LOG("SettlementPrice [%.8lf]", (pDepthMarketData->SettlementPrice > 10000000) ? 0 : pDepthMarketData->SettlementPrice);
			LOG("UpperLimitPrice [%.8lf]", (pDepthMarketData->UpperLimitPrice > 10000000) ? 0 : pDepthMarketData->UpperLimitPrice);
			LOG("LowerLimitPrice [%.8lf]", (pDepthMarketData->LowerLimitPrice > 10000000) ? 0 : pDepthMarketData->LowerLimitPrice);
			LOG("PreDelta [%.8lf]", (pDepthMarketData->PreDelta > 10000000) ? 0 : pDepthMarketData->PreDelta);
			LOG("CurrDelta [%.8lf]", (pDepthMarketData->CurrDelta > 10000000) ? 0 : pDepthMarketData->CurrDelta);
			LOG("BidPrice1 [%.8lf]", (pDepthMarketData->BidPrice1 > 10000000) ? 0 : pDepthMarketData->BidPrice1);
			LOG("AskPrice1 [%.8lf]", (pDepthMarketData->AskPrice1 > 10000000) ? 0 : pDepthMarketData->AskPrice1);
			LOG("BidPrice2 [%.8lf]", (pDepthMarketData->BidPrice2 > 10000000) ? 0 : pDepthMarketData->BidPrice2);
			LOG("AskPrice2 [%.8lf]", (pDepthMarketData->AskPrice2 > 10000000) ? 0 : pDepthMarketData->AskPrice2);
			LOG("BidPrice3 [%.8lf]", (pDepthMarketData->BidPrice3 > 10000000) ? 0 : pDepthMarketData->BidPrice3);
			LOG("AskPrice3 [%.8lf]", (pDepthMarketData->AskPrice3 > 10000000) ? 0 : pDepthMarketData->AskPrice3);
			LOG("BidPrice4 [%.8lf]", (pDepthMarketData->BidPrice4 > 10000000) ? 0 : pDepthMarketData->BidPrice4);
			LOG("AskPrice4 [%.8lf]", (pDepthMarketData->AskPrice4 > 10000000) ? 0 : pDepthMarketData->AskPrice4);
			LOG("BidPrice5 [%.8lf]", (pDepthMarketData->BidPrice5 > 10000000) ? 0 : pDepthMarketData->BidPrice5);
			LOG("AskPrice5 [%.8lf]", (pDepthMarketData->AskPrice5 > 10000000) ? 0 : pDepthMarketData->AskPrice5);
			LOG("AveragePrice [%.8lf]", (pDepthMarketData->AveragePrice > 10000000) ? 0 : pDepthMarketData->AveragePrice);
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
				LOG((result == 0) ? "订阅询价请求1......发送成功\n" : "订阅询价请求1......发送失败，错误序号=[%d]", result);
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
				LOG((result == 0) ? "订阅询价请求2......发送成功\n" : "订阅询价请求2......发送失败，错误序号=[%d]", result);
			}
		}
	}

	virtual void OnRspSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			LOG("InstrumentID [%s]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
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
				LOG((result == 0) ? "退订询价请求1......发送成功\n" : "退订询价请求1......发送失败，错误序号=[%d]", result);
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
				LOG((result == 0) ? "退订询价请求2......发送成功\n" : "退订询价请求2......发送失败，错误序号=[%d]", result);
			}
		}
	}

	virtual void OnRspUnSubForQuoteRsp(CThostFtdcSpecificInstrumentField *pSpecificInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspUnSubForQuoteRsp>\n");
		if (pSpecificInstrument)
		{
			LOG("InstrumentID [%s]", pSpecificInstrument->InstrumentID);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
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
			LOG("TradingDay [%s]", pForQuoteRsp->TradingDay);
			LOG("InstrumentID [%s]", pForQuoteRsp->InstrumentID);
			LOG("ForQuoteSysID [%s]", pForQuoteRsp->ForQuoteSysID);
			LOG("ForQuoteTime [%s]", pForQuoteRsp->ForQuoteTime);
			LOG("ActionDay [%s]", pForQuoteRsp->ActionDay);
			LOG("ExchangeID [%s]", pForQuoteRsp->ExchangeID);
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
		LOG((b == 0) ? "请求查询组播合约......发送成功\n" : "请求查询组播合约......发送失败，序号=[%d]", b);
	}

	virtual void OnRspQryMulticastInstrument(CThostFtdcMulticastInstrumentField *pMulticastInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
	{
		LOG("<OnRspQryMulticastInstrument>\n");
		if (pMulticastInstrument)
		{
			LOG("InstrumentID [%s]", pMulticastInstrument->InstrumentID);
			LOG("TopicID [%d]", pMulticastInstrument->TopicID);
			LOG("InstrumentNo [%d]", pMulticastInstrument->InstrumentNo);
			LOG("VolumeMultiple [%d]", pMulticastInstrument->VolumeMultiple);
			LOG("CodePrice [%.8lf]", (pMulticastInstrument->CodePrice > 10000000) ? 0 : pMulticastInstrument->CodePrice);
			LOG("PriceTick [%.8lf]", (pMulticastInstrument->PriceTick > 10000000) ? 0 : pMulticastInstrument->PriceTick);
		}
		if (pRspInfo)
		{
			LOG("ErrorMsg [%s]", pRspInfo->ErrorMsg);
			LOG("ErrorID [%d]", pRspInfo->ErrorID);
		}
		LOG("nRequestID [%d]", nRequestID);
		LOG("bIsLast [%d]", bIsLast);
		LOG("</OnRspQryMulticastInstrument>\n");
	};

private:
	CThostFtdcMdApi *m_pUserMdApi;
	TThostFtdcBrokerIDType g_chBrokerID;
	TThostFtdcUserIDType g_chUserID;
	TThostFtdcPasswordType g_chPassword;
};
