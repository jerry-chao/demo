#include "stdafx.h"
#include "traderSpi.h"
#include <stdio.h>
#include <cstring>

void CTraderSpi::OnFrontConnected()
{
	XLOG_INFO("[{}] <OnFrontConnected>\n", time_str);
	this->ReqAuthenticate();
};

void CTraderSpi::OnFrontDisconnected(int nReason)
{
	XLOG_INFO("<OnFrontDisconnected> nReason [{}] \n", nReason);
}

void CTraderSpi::OnHeartBeatWarning(int nTimeLapse)
{
	XLOG_INFO("<OnHeartBeatWarning> ");
	XLOG_INFO("nTimeLapse [{}] ", nTimeLapse);
	XLOG_INFO("</OnHeartBeatWarning> \n");
}

void CTraderSpi::OnRspAuthenticate(CThostFtdcRspAuthenticateField *pRspAuthenticateField, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("[{}] <OnRspAuthenticate> ", time_str);
	if (pRspAuthenticateField)
	{
		XLOG_INFO("BrokerID [{}] ", pRspAuthenticateField->BrokerID);
		XLOG_INFO("UserID [{}] ", pRspAuthenticateField->UserID);
		XLOG_INFO("UserProductInfo [{}] ", pRspAuthenticateField->UserProductInfo);
		XLOG_INFO("AppID [{}] ", pRspAuthenticateField->AppID);
		XLOG_INFO("AppType [%c] ", pRspAuthenticateField->AppType);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspAuthenticate>\n");
	this->ReqUserLogin();
};

void CTraderSpi::OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("[{}] <OnRspUserLogin> ", time_str);
	if (pRspUserLogin)
	{
		XLOG_INFO("TradingDay [{}] ", pRspUserLogin->TradingDay);
		XLOG_INFO("LoginTime [{}] ", pRspUserLogin->LoginTime);
		XLOG_INFO("BrokerID [{}] ", pRspUserLogin->BrokerID);
		XLOG_INFO("UserID [{}] ", pRspUserLogin->UserID);
		XLOG_INFO("SystemName [{}] ", pRspUserLogin->SystemName);
		XLOG_INFO("MaxOrderRef [{}] ", pRspUserLogin->MaxOrderRef);
		XLOG_INFO("SHFETime [{}] ", pRspUserLogin->SHFETime);
		XLOG_INFO("DCETime [{}] ", pRspUserLogin->DCETime);
		XLOG_INFO("CZCETime [{}] ", pRspUserLogin->CZCETime);
		XLOG_INFO("FFEXTime [{}] ", pRspUserLogin->FFEXTime);
		XLOG_INFO("INETime [{}] ", pRspUserLogin->INETime);
		XLOG_INFO("SysVersion [{}] ", pRspUserLogin->SysVersion);
		XLOG_INFO("GFEXTime [{}] ", pRspUserLogin->GFEXTime);
		XLOG_INFO("FrontID [{}] ", pRspUserLogin->FrontID);
		XLOG_INFO("SessionID [{}] ", pRspUserLogin->SessionID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspUserLogin>\n");
	this->ReqSettlementInfoConfirm();
};

void CTraderSpi::OnRspUserLogout(CThostFtdcUserLogoutField *pUserLogout, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspUserLogout> ");
	if (pUserLogout)
	{
		XLOG_INFO("BrokerID [{}] ", pUserLogout->BrokerID);
		XLOG_INFO("UserID [{}] ", pUserLogout->UserID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspUserLogout>\n");
};

void CTraderSpi::OnRspUserPasswordUpdate(CThostFtdcUserPasswordUpdateField *pUserPasswordUpdate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspUserPasswordUpdate> ");
	if (pUserPasswordUpdate)
	{
		XLOG_INFO("BrokerID [{}] ", pUserPasswordUpdate->BrokerID);
		XLOG_INFO("UserID [{}] ", pUserPasswordUpdate->UserID);
		XLOG_INFO("OldPassword [{}] ", pUserPasswordUpdate->OldPassword);
		XLOG_INFO("NewPassword [{}] ", pUserPasswordUpdate->NewPassword);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspUserPasswordUpdate>\n");
};

void CTraderSpi::OnRspTradingAccountPasswordUpdate(CThostFtdcTradingAccountPasswordUpdateField *pTradingAccountPasswordUpdate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspTradingAccountPasswordUpdate> ");
	if (pTradingAccountPasswordUpdate)
	{
		XLOG_INFO("BrokerID [{}] ", pTradingAccountPasswordUpdate->BrokerID);
		XLOG_INFO("AccountID [{}] ", pTradingAccountPasswordUpdate->AccountID);
		XLOG_INFO("OldPassword [{}] ", pTradingAccountPasswordUpdate->OldPassword);
		XLOG_INFO("NewPassword [{}] ", pTradingAccountPasswordUpdate->NewPassword);
		XLOG_INFO("CurrencyID [{}] ", pTradingAccountPasswordUpdate->CurrencyID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspTradingAccountPasswordUpdate>\n");
};

void CTraderSpi::OnRspUserAuthMethod(CThostFtdcRspUserAuthMethodField *pRspUserAuthMethod, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspUserAuthMethod> ");
	if (pRspUserAuthMethod)
	{
		XLOG_INFO("UsableAuthMethod [{}] ", pRspUserAuthMethod->UsableAuthMethod);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspUserAuthMethod>\n");
};

void CTraderSpi::OnRspGenUserCaptcha(CThostFtdcRspGenUserCaptchaField *pRspGenUserCaptcha, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspGenUserCaptcha> ");
	if (pRspGenUserCaptcha)
	{
		XLOG_INFO("BrokerID [{}] ", pRspGenUserCaptcha->BrokerID);
		XLOG_INFO("UserID [{}] ", pRspGenUserCaptcha->UserID);
		XLOG_INFO("CaptchaInfo [{}] ", pRspGenUserCaptcha->CaptchaInfo);
		XLOG_INFO("CaptchaInfoLen [{}] ", pRspGenUserCaptcha->CaptchaInfoLen);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspGenUserCaptcha>\n");
};

void CTraderSpi::OnRspGenUserText(CThostFtdcRspGenUserTextField *pRspGenUserText, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspGenUserText> ");
	if (pRspGenUserText)
	{
		XLOG_INFO("UserTextSeq [{}] ", pRspGenUserText->UserTextSeq);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspGenUserText>\n");
};

void CTraderSpi::OnRspOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("[{}] <OnRspOrderInsert> ", time_str);
	if (pInputOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pInputOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pInputOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pInputOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pInputOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pInputOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pInputOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pInputOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pInputOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pInputOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pInputOrder->RequestID);
		XLOG_INFO("UserForceClose [{}] ", pInputOrder->UserForceClose);
		XLOG_INFO("IsSwapOrder [{}] ", pInputOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pInputOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pInputOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pInputOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pInputOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pInputOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pInputOrder->ForceCloseReason);
		XLOG_INFO("LimitPrice [%.8lf] ", pInputOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pInputOrder->StopPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
		if (pRspInfo->ErrorID == 50)
		{
			// sell again with old
			auto it = strategys.find(nRequestID);
			if (it != strategys.end())
			{
				Strategy strategy = it->second;
				if (strategy.today == true)
				{
					strategy.today = false;
					int reqID = this->nRequestID++;
					this->ReqOrderInsert_Ordinary(THOST_FTDC_D_Sell, THOST_FTDC_OF_Close, strategy.price, reqID);
					strategys.erase(nRequestID);
					strategys.insert(std::make_pair(reqID, strategy));
				}
			}
		}
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspOrderInsert>\n");
};

void CTraderSpi::OnRspParkedOrderInsert(CThostFtdcParkedOrderField *pParkedOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspParkedOrderInsert> ");
	if (pParkedOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pParkedOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pParkedOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pParkedOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pParkedOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pParkedOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pParkedOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pParkedOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pParkedOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pParkedOrder->ExchangeID);
		XLOG_INFO("ParkedOrderID [{}] ", pParkedOrder->ParkedOrderID);
		XLOG_INFO("ErrorMsg [{}] ", pParkedOrder->ErrorMsg);
		XLOG_INFO("AccountID [{}] ", pParkedOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pParkedOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pParkedOrder->ClientID);
		XLOG_INFO("InvestUnitID [{}] ", pParkedOrder->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pParkedOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pParkedOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pParkedOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pParkedOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pParkedOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pParkedOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pParkedOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pParkedOrder->RequestID);
		XLOG_INFO("UserForceClose [{}] ", pParkedOrder->UserForceClose);
		XLOG_INFO("ErrorID [{}] ", pParkedOrder->ErrorID);
		XLOG_INFO("IsSwapOrder [{}] ", pParkedOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pParkedOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pParkedOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pParkedOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pParkedOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pParkedOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pParkedOrder->ForceCloseReason);
		XLOG_INFO("UserType [%c] ", pParkedOrder->UserType);
		XLOG_INFO("Status [%c] ", pParkedOrder->Status);
		XLOG_INFO("LimitPrice [%.8lf] ", pParkedOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pParkedOrder->StopPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspParkedOrderInsert>\n");
};

void CTraderSpi::OnRspParkedOrderAction(CThostFtdcParkedOrderActionField *pParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspParkedOrderAction> ");
	if (pParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pParkedOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}] ", pParkedOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}] ", pParkedOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}] ", pParkedOrderAction->OrderSysID);
		XLOG_INFO("UserID [{}] ", pParkedOrderAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pParkedOrderAction->reserve1);
		XLOG_INFO("ParkedOrderActionID [{}] ", pParkedOrderAction->ParkedOrderActionID);
		XLOG_INFO("ErrorMsg [{}] ", pParkedOrderAction->ErrorMsg);
		XLOG_INFO("InvestUnitID [{}] ", pParkedOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pParkedOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pParkedOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pParkedOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pParkedOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pParkedOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pParkedOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pParkedOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pParkedOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}] ", pParkedOrderAction->VolumeChange);
		XLOG_INFO("ErrorID [{}] ", pParkedOrderAction->ErrorID);
		XLOG_INFO("ActionFlag [%c] ", pParkedOrderAction->ActionFlag);
		XLOG_INFO("UserType [%c] ", pParkedOrderAction->UserType);
		XLOG_INFO("Status [%c] ", pParkedOrderAction->Status);
		XLOG_INFO("LimitPrice [%.8lf] ", pParkedOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspParkedOrderAction>\n");
};

void CTraderSpi::OnRspOrderAction(CThostFtdcInputOrderActionField *pInputOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspOrderAction> ");
	if (pInputOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}] ", pInputOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}] ", pInputOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}] ", pInputOrderAction->OrderSysID);
		XLOG_INFO("UserID [{}] ", pInputOrderAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pInputOrderAction->reserve1);
		XLOG_INFO("InvestUnitID [{}] ", pInputOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pInputOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pInputOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pInputOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pInputOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}] ", pInputOrderAction->VolumeChange);
		XLOG_INFO("ActionFlag [%c] ", pInputOrderAction->ActionFlag);
		XLOG_INFO("LimitPrice [%.8lf] ", pInputOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspOrderAction>\n");
};

void CTraderSpi::OnRspQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField *pQryMaxOrderVolume, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryMaxOrderVolume> ");
	if (pQryMaxOrderVolume)
	{
		XLOG_INFO("BrokerID [{}] ", pQryMaxOrderVolume->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pQryMaxOrderVolume->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pQryMaxOrderVolume->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pQryMaxOrderVolume->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pQryMaxOrderVolume->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pQryMaxOrderVolume->InstrumentID);
		XLOG_INFO("MaxVolume [{}] ", pQryMaxOrderVolume->MaxVolume);
		XLOG_INFO("Direction [%c] ", pQryMaxOrderVolume->Direction);
		XLOG_INFO("OffsetFlag [%c] ", pQryMaxOrderVolume->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pQryMaxOrderVolume->HedgeFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryMaxOrderVolume>\n");
};

void CTraderSpi::OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("[{}] <OnRspSettlementInfoConfirm> ", time_str);
	if (pSettlementInfoConfirm)
	{
		XLOG_INFO("BrokerID [{}] ", pSettlementInfoConfirm->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pSettlementInfoConfirm->InvestorID);
		XLOG_INFO("ConfirmDate [{}] ", pSettlementInfoConfirm->ConfirmDate);
		XLOG_INFO("ConfirmTime [{}] ", pSettlementInfoConfirm->ConfirmTime);
		XLOG_INFO("AccountID [{}] ", pSettlementInfoConfirm->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pSettlementInfoConfirm->CurrencyID);
		XLOG_INFO("SettlementID [{}] ", pSettlementInfoConfirm->SettlementID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspSettlementInfoConfirm>\n");

	// this->ReqQryInvestorPosition();
	// this->ReqQryTradingAccount();
	// this->ReqQryInvestorPositionDetail();

	// request sell
	for (auto it = strategys.begin(); it != strategys.end(); ++it)
	{
		if (it->second.isSell)
		{
			this->ReqOrderInsert_Ordinary(THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, it->second.price, it->first);
		}
		else
		{
			this->ReqOrderInsert_Ordinary(THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, it->second.price, it->first);
		}
	}
};

void CTraderSpi::OnRspRemoveParkedOrder(CThostFtdcRemoveParkedOrderField *pRemoveParkedOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspRemoveParkedOrder> ");
	if (pRemoveParkedOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pRemoveParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pRemoveParkedOrder->InvestorID);
		XLOG_INFO("ParkedOrderID [{}] ", pRemoveParkedOrder->ParkedOrderID);
		XLOG_INFO("InvestUnitID [{}] ", pRemoveParkedOrder->InvestUnitID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspRemoveParkedOrder>\n");
};

void CTraderSpi::OnRspRemoveParkedOrderAction(CThostFtdcRemoveParkedOrderActionField *pRemoveParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspRemoveParkedOrderAction> ");
	if (pRemoveParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pRemoveParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pRemoveParkedOrderAction->InvestorID);
		XLOG_INFO("ParkedOrderActionID [{}] ", pRemoveParkedOrderAction->ParkedOrderActionID);
		XLOG_INFO("InvestUnitID [{}] ", pRemoveParkedOrderAction->InvestUnitID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspRemoveParkedOrderAction>\n");
};

void CTraderSpi::OnRspExecOrderInsert(CThostFtdcInputExecOrderField *pInputExecOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspExecOrderInsert> ");
	if (pInputExecOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pInputExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputExecOrder->reserve1);
		XLOG_INFO("ExecOrderRef [{}] ", pInputExecOrder->ExecOrderRef);
		XLOG_INFO("UserID [{}] ", pInputExecOrder->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputExecOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputExecOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputExecOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputExecOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputExecOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputExecOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputExecOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputExecOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputExecOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputExecOrder->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputExecOrder->Volume);
		XLOG_INFO("RequestID [{}] ", pInputExecOrder->RequestID);
		XLOG_INFO("OffsetFlag [%c] ", pInputExecOrder->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pInputExecOrder->HedgeFlag);
		XLOG_INFO("ActionType [%c] ", pInputExecOrder->ActionType);
		XLOG_INFO("PosiDirection [%c] ", pInputExecOrder->PosiDirection);
		XLOG_INFO("ReservePositionFlag [%c] ", pInputExecOrder->ReservePositionFlag);
		XLOG_INFO("CloseFlag [%c] ", pInputExecOrder->CloseFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspExecOrderInsert>\n");
};

void CTraderSpi::OnRspExecOrderAction(CThostFtdcInputExecOrderActionField *pInputExecOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspExecOrderAction> ");
	if (pInputExecOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputExecOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputExecOrderAction->InvestorID);
		XLOG_INFO("ExecOrderRef [{}] ", pInputExecOrderAction->ExecOrderRef);
		XLOG_INFO("ExchangeID [{}] ", pInputExecOrderAction->ExchangeID);
		XLOG_INFO("ExecOrderSysID [{}] ", pInputExecOrderAction->ExecOrderSysID);
		XLOG_INFO("UserID [{}] ", pInputExecOrderAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pInputExecOrderAction->reserve1);
		XLOG_INFO("InvestUnitID [{}] ", pInputExecOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pInputExecOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputExecOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputExecOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputExecOrderAction->IPAddress);
		XLOG_INFO("ExecOrderActionRef [{}] ", pInputExecOrderAction->ExecOrderActionRef);
		XLOG_INFO("RequestID [{}] ", pInputExecOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pInputExecOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputExecOrderAction->SessionID);
		XLOG_INFO("ActionFlag [%c] ", pInputExecOrderAction->ActionFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspExecOrderAction>\n");
};

void CTraderSpi::OnRspForQuoteInsert(CThostFtdcInputForQuoteField *pInputForQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspForQuoteInsert> ");
	if (pInputForQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pInputForQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputForQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputForQuote->reserve1);
		XLOG_INFO("ForQuoteRef [{}] ", pInputForQuote->ForQuoteRef);
		XLOG_INFO("UserID [{}] ", pInputForQuote->UserID);
		XLOG_INFO("ExchangeID [{}] ", pInputForQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputForQuote->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pInputForQuote->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputForQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputForQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputForQuote->IPAddress);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspForQuoteInsert>\n");
};

void CTraderSpi::OnRspQuoteInsert(CThostFtdcInputQuoteField *pInputQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQuoteInsert> ");
	if (pInputQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pInputQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputQuote->reserve1);
		XLOG_INFO("QuoteRef [{}] ", pInputQuote->QuoteRef);
		XLOG_INFO("UserID [{}] ", pInputQuote->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputQuote->BusinessUnit);
		XLOG_INFO("AskOrderRef [{}] ", pInputQuote->AskOrderRef);
		XLOG_INFO("BidOrderRef [{}] ", pInputQuote->BidOrderRef);
		XLOG_INFO("ForQuoteSysID [{}] ", pInputQuote->ForQuoteSysID);
		XLOG_INFO("ExchangeID [{}] ", pInputQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputQuote->InvestUnitID);
		XLOG_INFO("ClientID [{}] ", pInputQuote->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputQuote->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputQuote->IPAddress);
		XLOG_INFO("ReplaceSysID [{}] ", pInputQuote->ReplaceSysID);
		XLOG_INFO("AskVolume [{}] ", pInputQuote->AskVolume);
		XLOG_INFO("BidVolume [{}] ", pInputQuote->BidVolume);
		XLOG_INFO("RequestID [{}] ", pInputQuote->RequestID);
		XLOG_INFO("AskOffsetFlag [%c] ", pInputQuote->AskOffsetFlag);
		XLOG_INFO("BidOffsetFlag [%c] ", pInputQuote->BidOffsetFlag);
		XLOG_INFO("AskHedgeFlag [%c] ", pInputQuote->AskHedgeFlag);
		XLOG_INFO("BidHedgeFlag [%c] ", pInputQuote->BidHedgeFlag);
		XLOG_INFO("AskPrice [%.8lf] ", pInputQuote->AskPrice);
		XLOG_INFO("BidPrice [%.8lf] ", pInputQuote->BidPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQuoteInsert>\n");
};

void CTraderSpi::OnRspQuoteAction(CThostFtdcInputQuoteActionField *pInputQuoteAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQuoteAction> ");
	if (pInputQuoteAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputQuoteAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputQuoteAction->InvestorID);
		XLOG_INFO("QuoteRef [{}] ", pInputQuoteAction->QuoteRef);
		XLOG_INFO("ExchangeID [{}] ", pInputQuoteAction->ExchangeID);
		XLOG_INFO("QuoteSysID [{}] ", pInputQuoteAction->QuoteSysID);
		XLOG_INFO("UserID [{}] ", pInputQuoteAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pInputQuoteAction->reserve1);
		XLOG_INFO("InvestUnitID [{}] ", pInputQuoteAction->InvestUnitID);
		XLOG_INFO("ClientID [{}] ", pInputQuoteAction->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputQuoteAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputQuoteAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputQuoteAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputQuoteAction->IPAddress);
		XLOG_INFO("QuoteActionRef [{}] ", pInputQuoteAction->QuoteActionRef);
		XLOG_INFO("RequestID [{}] ", pInputQuoteAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pInputQuoteAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputQuoteAction->SessionID);
		XLOG_INFO("ActionFlag [%c] ", pInputQuoteAction->ActionFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQuoteAction>\n");
};

void CTraderSpi::OnRspBatchOrderAction(CThostFtdcInputBatchOrderActionField *pInputBatchOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspBatchOrderAction> ");
	if (pInputBatchOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputBatchOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputBatchOrderAction->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pInputBatchOrderAction->ExchangeID);
		XLOG_INFO("UserID [{}] ", pInputBatchOrderAction->UserID);
		XLOG_INFO("InvestUnitID [{}] ", pInputBatchOrderAction->InvestUnitID);
		XLOG_INFO("reserve1 [{}] ", pInputBatchOrderAction->reserve1);
		XLOG_INFO("MacAddress [{}] ", pInputBatchOrderAction->MacAddress);
		XLOG_INFO("IPAddress [{}] ", pInputBatchOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pInputBatchOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pInputBatchOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pInputBatchOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputBatchOrderAction->SessionID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspBatchOrderAction>\n");
};

void CTraderSpi::OnRspOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField *pInputOptionSelfClose, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspOptionSelfCloseInsert> ");
	if (pInputOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputOptionSelfClose->reserve1);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pInputOptionSelfClose->OptionSelfCloseRef);
		XLOG_INFO("UserID [{}] ", pInputOptionSelfClose->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputOptionSelfClose->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputOptionSelfClose->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputOptionSelfClose->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputOptionSelfClose->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputOptionSelfClose->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputOptionSelfClose->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputOptionSelfClose->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOptionSelfClose->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOptionSelfClose->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOptionSelfClose->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputOptionSelfClose->Volume);
		XLOG_INFO("RequestID [{}] ", pInputOptionSelfClose->RequestID);
		XLOG_INFO("HedgeFlag [%c] ", pInputOptionSelfClose->HedgeFlag);
		XLOG_INFO("OptSelfCloseFlag [%c] ", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspOptionSelfCloseInsert>\n");
};

void CTraderSpi::OnRspOptionSelfCloseAction(CThostFtdcInputOptionSelfCloseActionField *pInputOptionSelfCloseAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspOptionSelfCloseAction> ");
	if (pInputOptionSelfCloseAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOptionSelfCloseAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOptionSelfCloseAction->InvestorID);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pInputOptionSelfCloseAction->OptionSelfCloseRef);
		XLOG_INFO("ExchangeID [{}] ", pInputOptionSelfCloseAction->ExchangeID);
		XLOG_INFO("OptionSelfCloseSysID [{}] ", pInputOptionSelfCloseAction->OptionSelfCloseSysID);
		XLOG_INFO("UserID [{}] ", pInputOptionSelfCloseAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pInputOptionSelfCloseAction->reserve1);
		XLOG_INFO("InvestUnitID [{}] ", pInputOptionSelfCloseAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pInputOptionSelfCloseAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOptionSelfCloseAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOptionSelfCloseAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOptionSelfCloseAction->IPAddress);
		XLOG_INFO("OptionSelfCloseActionRef [{}] ", pInputOptionSelfCloseAction->OptionSelfCloseActionRef);
		XLOG_INFO("RequestID [{}] ", pInputOptionSelfCloseAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pInputOptionSelfCloseAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputOptionSelfCloseAction->SessionID);
		XLOG_INFO("ActionFlag [%c] ", pInputOptionSelfCloseAction->ActionFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspOptionSelfCloseAction>\n");
};

void CTraderSpi::OnRspCombActionInsert(CThostFtdcInputCombActionField *pInputCombAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspCombActionInsert> ");
	if (pInputCombAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputCombAction->reserve1);
		XLOG_INFO("CombActionRef [{}] ", pInputCombAction->CombActionRef);
		XLOG_INFO("UserID [{}] ", pInputCombAction->UserID);
		XLOG_INFO("ExchangeID [{}] ", pInputCombAction->ExchangeID);
		XLOG_INFO("reserve2 [{}] ", pInputCombAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputCombAction->MacAddress);
		XLOG_INFO("InvestUnitID [{}] ", pInputCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInputCombAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputCombAction->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputCombAction->Volume);
		XLOG_INFO("FrontID [{}] ", pInputCombAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputCombAction->SessionID);
		XLOG_INFO("Direction [%c] ", pInputCombAction->Direction);
		XLOG_INFO("CombDirection [%c] ", pInputCombAction->CombDirection);
		XLOG_INFO("HedgeFlag [%c] ", pInputCombAction->HedgeFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspCombActionInsert>\n");
};

void CTraderSpi::OnRspQryOrder(CThostFtdcOrderField *pOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryOrder> ");
	if (pOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pOrder->BusinessUnit);
		XLOG_INFO("OrderLocalID [{}] ", pOrder->OrderLocalID);
		XLOG_INFO("ExchangeID [{}] ", pOrder->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pOrder->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pOrder->reserve2);
		XLOG_INFO("TraderID [{}] ", pOrder->TraderID);
		XLOG_INFO("TradingDay [{}] ", pOrder->TradingDay);
		XLOG_INFO("OrderSysID [{}] ", pOrder->OrderSysID);
		XLOG_INFO("InsertDate [{}] ", pOrder->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pOrder->InsertTime);
		XLOG_INFO("ActiveTime [{}] ", pOrder->ActiveTime);
		XLOG_INFO("SuspendTime [{}] ", pOrder->SuspendTime);
		XLOG_INFO("UpdateTime [{}] ", pOrder->UpdateTime);
		XLOG_INFO("CancelTime [{}] ", pOrder->CancelTime);
		XLOG_INFO("ActiveTraderID [{}] ", pOrder->ActiveTraderID);
		XLOG_INFO("ClearingPartID [{}] ", pOrder->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pOrder->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pOrder->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pOrder->ActiveUserID);
		XLOG_INFO("RelativeOrderSysID [{}] ", pOrder->RelativeOrderSysID);
		XLOG_INFO("BranchID [{}] ", pOrder->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pOrder->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pOrder->reserve3);
		XLOG_INFO("MacAddress [{}] ", pOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOrder->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pOrder->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pOrder->RequestID);
		XLOG_INFO("InstallID [{}] ", pOrder->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pOrder->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pOrder->SettlementID);
		XLOG_INFO("VolumeTraded [{}] ", pOrder->VolumeTraded);
		XLOG_INFO("VolumeTotal [{}] ", pOrder->VolumeTotal);
		XLOG_INFO("SequenceNo [{}] ", pOrder->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pOrder->FrontID);
		XLOG_INFO("SessionID [{}] ", pOrder->SessionID);
		XLOG_INFO("UserForceClose [{}] ", pOrder->UserForceClose);
		XLOG_INFO("BrokerOrderSeq [{}] ", pOrder->BrokerOrderSeq);
		XLOG_INFO("ZCETotalTradedVolume [{}] ", pOrder->ZCETotalTradedVolume);
		XLOG_INFO("IsSwapOrder [{}] ", pOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pOrder->ForceCloseReason);
		XLOG_INFO("OrderSubmitStatus [%c] ", pOrder->OrderSubmitStatus);
		XLOG_INFO("OrderSource [%c] ", pOrder->OrderSource);
		XLOG_INFO("OrderStatus [%c] ", pOrder->OrderStatus);
		XLOG_INFO("OrderType [%c] ", pOrder->OrderType);
		XLOG_INFO("LimitPrice [%.8lf] ", pOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pOrder->StopPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryOrder>\n");
};

void CTraderSpi::OnRspQryTrade(CThostFtdcTradeField *pTrade, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTrade> ");
	if (pTrade)
	{
		XLOG_INFO("BrokerID [{}] ", pTrade->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pTrade->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pTrade->reserve1);
		XLOG_INFO("OrderRef [{}] ", pTrade->OrderRef);
		XLOG_INFO("UserID [{}] ", pTrade->UserID);
		XLOG_INFO("ExchangeID [{}] ", pTrade->ExchangeID);
		XLOG_INFO("TradeID [{}] ", pTrade->TradeID);
		XLOG_INFO("OrderSysID [{}] ", pTrade->OrderSysID);
		XLOG_INFO("ParticipantID [{}] ", pTrade->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pTrade->ClientID);
		XLOG_INFO("reserve2 [{}] ", pTrade->reserve2);
		XLOG_INFO("TradeDate [{}] ", pTrade->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pTrade->TradeTime);
		XLOG_INFO("TraderID [{}] ", pTrade->TraderID);
		XLOG_INFO("OrderLocalID [{}] ", pTrade->OrderLocalID);
		XLOG_INFO("ClearingPartID [{}] ", pTrade->ClearingPartID);
		XLOG_INFO("BusinessUnit [{}] ", pTrade->BusinessUnit);
		XLOG_INFO("TradingDay [{}] ", pTrade->TradingDay);
		XLOG_INFO("InvestUnitID [{}] ", pTrade->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pTrade->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pTrade->ExchangeInstID);
		XLOG_INFO("Volume [{}] ", pTrade->Volume);
		XLOG_INFO("SequenceNo [{}] ", pTrade->SequenceNo);
		XLOG_INFO("SettlementID [{}] ", pTrade->SettlementID);
		XLOG_INFO("BrokerOrderSeq [{}] ", pTrade->BrokerOrderSeq);
		XLOG_INFO("Direction [%c] ", pTrade->Direction);
		XLOG_INFO("TradingRole [%c] ", pTrade->TradingRole);
		XLOG_INFO("OffsetFlag [%c] ", pTrade->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pTrade->HedgeFlag);
		XLOG_INFO("TradeType [%c] ", pTrade->TradeType);
		XLOG_INFO("PriceSource [%c] ", pTrade->PriceSource);
		XLOG_INFO("TradeSource [%c] ", pTrade->TradeSource);
		XLOG_INFO("Price [%.8lf] ", pTrade->Price);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTrade>\n");
};

void CTraderSpi::OnRspQryInvestorPosition(CThostFtdcInvestorPositionField *pInvestorPosition, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestorPosition> ");
	if (pInvestorPosition)
	{
		XLOG_INFO("reserve1 [{}] ", pInvestorPosition->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInvestorPosition->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInvestorPosition->InvestorID);
		XLOG_INFO("TradingDay [{}] ", pInvestorPosition->TradingDay);
		XLOG_INFO("ExchangeID [{}] ", pInvestorPosition->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInvestorPosition->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInvestorPosition->InstrumentID);
		XLOG_INFO("YdPosition [{}] ", pInvestorPosition->YdPosition);
		XLOG_INFO("Position [{}] ", pInvestorPosition->Position);
		XLOG_INFO("LongFrozen [{}] ", pInvestorPosition->LongFrozen);
		XLOG_INFO("ShortFrozen [{}] ", pInvestorPosition->ShortFrozen);
		XLOG_INFO("OpenVolume [{}] ", pInvestorPosition->OpenVolume);
		XLOG_INFO("CloseVolume [{}] ", pInvestorPosition->CloseVolume);
		XLOG_INFO("SettlementID [{}] ", pInvestorPosition->SettlementID);
		XLOG_INFO("CombPosition [{}] ", pInvestorPosition->CombPosition);
		XLOG_INFO("CombLongFrozen [{}] ", pInvestorPosition->CombLongFrozen);
		XLOG_INFO("CombShortFrozen [{}] ", pInvestorPosition->CombShortFrozen);
		XLOG_INFO("TodayPosition [{}] ", pInvestorPosition->TodayPosition);
		XLOG_INFO("StrikeFrozen [{}] ", pInvestorPosition->StrikeFrozen);
		XLOG_INFO("AbandonFrozen [{}] ", pInvestorPosition->AbandonFrozen);
		XLOG_INFO("YdStrikeFrozen [{}] ", pInvestorPosition->YdStrikeFrozen);
		XLOG_INFO("TasPosition [{}] ", pInvestorPosition->TasPosition);
		XLOG_INFO("PosiDirection [%c] ", pInvestorPosition->PosiDirection);
		XLOG_INFO("HedgeFlag [%c] ", pInvestorPosition->HedgeFlag);
		XLOG_INFO("PositionDate [%c] ", pInvestorPosition->PositionDate);
		XLOG_INFO("LongFrozenAmount [%.8lf] ", pInvestorPosition->LongFrozenAmount);
		XLOG_INFO("ShortFrozenAmount [%.8lf] ", pInvestorPosition->ShortFrozenAmount);
		XLOG_INFO("OpenAmount [%.8lf] ", pInvestorPosition->OpenAmount);
		XLOG_INFO("CloseAmount [%.8lf] ", pInvestorPosition->CloseAmount);
		XLOG_INFO("PositionCost [%.8lf] ", pInvestorPosition->PositionCost);
		XLOG_INFO("PreMargin [%.8lf] ", pInvestorPosition->PreMargin);
		XLOG_INFO("UseMargin [%.8lf] ", pInvestorPosition->UseMargin);
		XLOG_INFO("FrozenMargin [%.8lf] ", pInvestorPosition->FrozenMargin);
		XLOG_INFO("FrozenCash [%.8lf] ", pInvestorPosition->FrozenCash);
		XLOG_INFO("FrozenCommission [%.8lf] ", pInvestorPosition->FrozenCommission);
		XLOG_INFO("CashIn [%.8lf] ", pInvestorPosition->CashIn);
		XLOG_INFO("Commission [%.8lf] ", pInvestorPosition->Commission);
		XLOG_INFO("CloseProfit [%.8lf] ", pInvestorPosition->CloseProfit);
		XLOG_INFO("PositionProfit [%.8lf] ", pInvestorPosition->PositionProfit);
		XLOG_INFO("PreSettlementPrice [%.8lf] ", pInvestorPosition->PreSettlementPrice);
		XLOG_INFO("SettlementPrice [%.8lf] ", pInvestorPosition->SettlementPrice);
		XLOG_INFO("OpenCost [%.8lf] ", pInvestorPosition->OpenCost);
		XLOG_INFO("ExchangeMargin [%.8lf] ", pInvestorPosition->ExchangeMargin);
		XLOG_INFO("CloseProfitByDate [%.8lf] ", pInvestorPosition->CloseProfitByDate);
		XLOG_INFO("CloseProfitByTrade [%.8lf] ", pInvestorPosition->CloseProfitByTrade);
		XLOG_INFO("MarginRateByMoney [%.8lf] ", pInvestorPosition->MarginRateByMoney);
		XLOG_INFO("MarginRateByVolume [%.8lf] ", pInvestorPosition->MarginRateByVolume);
		XLOG_INFO("StrikeFrozenAmount [%.8lf] ", pInvestorPosition->StrikeFrozenAmount);
		XLOG_INFO("PositionCostOffset [%.8lf] ", pInvestorPosition->PositionCostOffset);
		XLOG_INFO("TasPositionCost [%.8lf] ", pInvestorPosition->TasPositionCost);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestorPosition>\n");
};

void CTraderSpi::OnRspQryTradingAccount(CThostFtdcTradingAccountField *pTradingAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTradingAccount> ");
	if (pTradingAccount)
	{
		XLOG_INFO("BrokerID [{}] ", pTradingAccount->BrokerID);
		XLOG_INFO("AccountID [{}] ", pTradingAccount->AccountID);
		XLOG_INFO("TradingDay [{}] ", pTradingAccount->TradingDay);
		XLOG_INFO("CurrencyID [{}] ", pTradingAccount->CurrencyID);
		XLOG_INFO("SettlementID [{}] ", pTradingAccount->SettlementID);
		XLOG_INFO("BizType [%c] ", pTradingAccount->BizType);
		XLOG_INFO("PreMortgage [%.8lf] ", pTradingAccount->PreMortgage);
		XLOG_INFO("PreCredit [%.8lf] ", pTradingAccount->PreCredit);
		XLOG_INFO("PreDeposit [%.8lf] ", pTradingAccount->PreDeposit);
		XLOG_INFO("PreBalance [%.8lf] ", pTradingAccount->PreBalance);
		XLOG_INFO("PreMargin [%.8lf] ", pTradingAccount->PreMargin);
		XLOG_INFO("InterestBase [%.8lf] ", pTradingAccount->InterestBase);
		XLOG_INFO("Interest [%.8lf] ", pTradingAccount->Interest);
		XLOG_INFO("Deposit [%.8lf] ", pTradingAccount->Deposit);
		XLOG_INFO("Withdraw [%.8lf] ", pTradingAccount->Withdraw);
		XLOG_INFO("FrozenMargin [%.8lf] ", pTradingAccount->FrozenMargin);
		XLOG_INFO("FrozenCash [%.8lf] ", pTradingAccount->FrozenCash);
		XLOG_INFO("FrozenCommission [%.8lf] ", pTradingAccount->FrozenCommission);
		XLOG_INFO("CurrMargin [%.8lf] ", pTradingAccount->CurrMargin);
		XLOG_INFO("CashIn [%.8lf] ", pTradingAccount->CashIn);
		XLOG_INFO("Commission [%.8lf] ", pTradingAccount->Commission);
		XLOG_INFO("CloseProfit [%.8lf] ", pTradingAccount->CloseProfit);
		XLOG_INFO("PositionProfit [%.8lf] ", pTradingAccount->PositionProfit);
		XLOG_INFO("Balance [%.8lf] ", pTradingAccount->Balance);
		XLOG_INFO("Available [%.8lf] ", pTradingAccount->Available);
		XLOG_INFO("WithdrawQuota [%.8lf] ", pTradingAccount->WithdrawQuota);
		XLOG_INFO("Reserve [%.8lf] ", pTradingAccount->Reserve);
		XLOG_INFO("Credit [%.8lf] ", pTradingAccount->Credit);
		XLOG_INFO("Mortgage [%.8lf] ", pTradingAccount->Mortgage);
		XLOG_INFO("ExchangeMargin [%.8lf] ", pTradingAccount->ExchangeMargin);
		XLOG_INFO("DeliveryMargin [%.8lf] ", pTradingAccount->DeliveryMargin);
		XLOG_INFO("ExchangeDeliveryMargin [%.8lf] ", pTradingAccount->ExchangeDeliveryMargin);
		XLOG_INFO("ReserveBalance [%.8lf] ", pTradingAccount->ReserveBalance);
		XLOG_INFO("PreFundMortgageIn [%.8lf] ", pTradingAccount->PreFundMortgageIn);
		XLOG_INFO("PreFundMortgageOut [%.8lf] ", pTradingAccount->PreFundMortgageOut);
		XLOG_INFO("FundMortgageIn [%.8lf] ", pTradingAccount->FundMortgageIn);
		XLOG_INFO("FundMortgageOut [%.8lf] ", pTradingAccount->FundMortgageOut);
		XLOG_INFO("FundMortgageAvailable [%.8lf] ", pTradingAccount->FundMortgageAvailable);
		XLOG_INFO("MortgageableFund [%.8lf] ", pTradingAccount->MortgageableFund);
		XLOG_INFO("SpecProductMargin [%.8lf] ", pTradingAccount->SpecProductMargin);
		XLOG_INFO("SpecProductFrozenMargin [%.8lf] ", pTradingAccount->SpecProductFrozenMargin);
		XLOG_INFO("SpecProductCommission [%.8lf] ", pTradingAccount->SpecProductCommission);
		XLOG_INFO("SpecProductFrozenCommission [%.8lf] ", pTradingAccount->SpecProductFrozenCommission);
		XLOG_INFO("SpecProductPositionProfit [%.8lf] ", pTradingAccount->SpecProductPositionProfit);
		XLOG_INFO("SpecProductCloseProfit [%.8lf] ", pTradingAccount->SpecProductCloseProfit);
		XLOG_INFO("SpecProductPositionProfitByAlg [%.8lf] ", pTradingAccount->SpecProductPositionProfitByAlg);
		XLOG_INFO("SpecProductExchangeMargin [%.8lf] ", pTradingAccount->SpecProductExchangeMargin);
		XLOG_INFO("FrozenSwap [%.8lf] ", pTradingAccount->FrozenSwap);
		XLOG_INFO("RemainSwap [%.8lf] ", pTradingAccount->RemainSwap);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTradingAccount>\n");
};

void CTraderSpi::OnRspQryInvestor(CThostFtdcInvestorField *pInvestor, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestor> ");
	if (pInvestor)
	{
		XLOG_INFO("InvestorID [{}] ", pInvestor->InvestorID);
		XLOG_INFO("BrokerID [{}] ", pInvestor->BrokerID);
		XLOG_INFO("InvestorGroupID [{}] ", pInvestor->InvestorGroupID);
		XLOG_INFO("InvestorName [{}] ", pInvestor->InvestorName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pInvestor->IdentifiedCardNo);
		XLOG_INFO("Telephone [{}] ", pInvestor->Telephone);
		XLOG_INFO("Address [{}] ", pInvestor->Address);
		XLOG_INFO("OpenDate [{}] ", pInvestor->OpenDate);
		XLOG_INFO("Mobile [{}] ", pInvestor->Mobile);
		XLOG_INFO("CommModelID [{}] ", pInvestor->CommModelID);
		XLOG_INFO("MarginModelID [{}] ", pInvestor->MarginModelID);
		XLOG_INFO("IsActive [{}] ", pInvestor->IsActive);
		XLOG_INFO("IdentifiedCardType [%c] ", pInvestor->IdentifiedCardType);
		XLOG_INFO("IsOrderFreq [%c] ", pInvestor->IsOrderFreq);
		XLOG_INFO("IsOpenVolLimit [%c] ", pInvestor->IsOpenVolLimit);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestor>\n");
};

void CTraderSpi::OnRspQryTradingCode(CThostFtdcTradingCodeField *pTradingCode, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTradingCode> ");
	if (pTradingCode)
	{
		XLOG_INFO("InvestorID [{}] ", pTradingCode->InvestorID);
		XLOG_INFO("BrokerID [{}] ", pTradingCode->BrokerID);
		XLOG_INFO("ExchangeID [{}] ", pTradingCode->ExchangeID);
		XLOG_INFO("ClientID [{}] ", pTradingCode->ClientID);
		XLOG_INFO("BranchID [{}] ", pTradingCode->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pTradingCode->InvestUnitID);
		XLOG_INFO("IsActive [{}] ", pTradingCode->IsActive);
		XLOG_INFO("ClientIDType [%c] ", pTradingCode->ClientIDType);
		XLOG_INFO("BizType [%c] ", pTradingCode->BizType);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTradingCode>\n");
};

void CTraderSpi::OnRspQryInstrumentMarginRate(CThostFtdcInstrumentMarginRateField *pInstrumentMarginRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInstrumentMarginRate> ");
	if (pInstrumentMarginRate)
	{
		XLOG_INFO("reserve1 [{}] ", pInstrumentMarginRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInstrumentMarginRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInstrumentMarginRate->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pInstrumentMarginRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInstrumentMarginRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInstrumentMarginRate->InstrumentID);
		XLOG_INFO("IsRelative [{}] ", pInstrumentMarginRate->IsRelative);
		XLOG_INFO("InvestorRange [%c] ", pInstrumentMarginRate->InvestorRange);
		XLOG_INFO("HedgeFlag [%c] ", pInstrumentMarginRate->HedgeFlag);
		XLOG_INFO("LongMarginRatioByMoney [%.8lf] ", pInstrumentMarginRate->LongMarginRatioByMoney);
		XLOG_INFO("LongMarginRatioByVolume [%.8lf] ", pInstrumentMarginRate->LongMarginRatioByVolume);
		XLOG_INFO("ShortMarginRatioByMoney [%.8lf] ", pInstrumentMarginRate->ShortMarginRatioByMoney);
		XLOG_INFO("ShortMarginRatioByVolume [%.8lf] ", pInstrumentMarginRate->ShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInstrumentMarginRate>\n");
};

void CTraderSpi::OnRspQryInstrumentCommissionRate(CThostFtdcInstrumentCommissionRateField *pInstrumentCommissionRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInstrumentCommissionRate> ");
	if (pInstrumentCommissionRate)
	{
		XLOG_INFO("reserve1 [{}] ", pInstrumentCommissionRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInstrumentCommissionRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInstrumentCommissionRate->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pInstrumentCommissionRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInstrumentCommissionRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInstrumentCommissionRate->InstrumentID);
		XLOG_INFO("InvestorRange [%c] ", pInstrumentCommissionRate->InvestorRange);
		XLOG_INFO("BizType [%c] ", pInstrumentCommissionRate->BizType);
		XLOG_INFO("OpenRatioByMoney [%.8lf] ", pInstrumentCommissionRate->OpenRatioByMoney);
		XLOG_INFO("OpenRatioByVolume [%.8lf] ", pInstrumentCommissionRate->OpenRatioByVolume);
		XLOG_INFO("CloseRatioByMoney [%.8lf] ", pInstrumentCommissionRate->CloseRatioByMoney);
		XLOG_INFO("CloseRatioByVolume [%.8lf] ", pInstrumentCommissionRate->CloseRatioByVolume);
		XLOG_INFO("CloseTodayRatioByMoney [%.8lf] ", pInstrumentCommissionRate->CloseTodayRatioByMoney);
		XLOG_INFO("CloseTodayRatioByVolume [%.8lf] ", pInstrumentCommissionRate->CloseTodayRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInstrumentCommissionRate>\n");
};

void CTraderSpi::OnRspQryExchange(CThostFtdcExchangeField *pExchange, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryExchange> ");
	if (pExchange)
	{
		XLOG_INFO("ExchangeID [{}] ", pExchange->ExchangeID);
		XLOG_INFO("ExchangeName [{}] ", pExchange->ExchangeName);
		XLOG_INFO("ExchangeProperty [%c] ", pExchange->ExchangeProperty);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryExchange>\n");
};

void CTraderSpi::OnRspQryProduct(CThostFtdcProductField *pProduct, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryProduct> ");
	if (pProduct)
	{
		XLOG_INFO("reserve1 [{}] ", pProduct->reserve1);
		XLOG_INFO("ProductName [{}] ", pProduct->ProductName);
		XLOG_INFO("ExchangeID [{}] ", pProduct->ExchangeID);
		XLOG_INFO("TradeCurrencyID [{}] ", pProduct->TradeCurrencyID);
		XLOG_INFO("reserve2 [{}] ", pProduct->reserve2);
		XLOG_INFO("ProductID [{}] ", pProduct->ProductID);
		XLOG_INFO("ExchangeProductID [{}] ", pProduct->ExchangeProductID);
		XLOG_INFO("VolumeMultiple [{}] ", pProduct->VolumeMultiple);
		XLOG_INFO("MaxMarketOrderVolume [{}] ", pProduct->MaxMarketOrderVolume);
		XLOG_INFO("MinMarketOrderVolume [{}] ", pProduct->MinMarketOrderVolume);
		XLOG_INFO("MaxLimitOrderVolume [{}] ", pProduct->MaxLimitOrderVolume);
		XLOG_INFO("MinLimitOrderVolume [{}] ", pProduct->MinLimitOrderVolume);
		XLOG_INFO("ProductClass [%c] ", pProduct->ProductClass);
		XLOG_INFO("PositionType [%c] ", pProduct->PositionType);
		XLOG_INFO("PositionDateType [%c] ", pProduct->PositionDateType);
		XLOG_INFO("CloseDealType [%c] ", pProduct->CloseDealType);
		XLOG_INFO("MortgageFundUseRange [%c] ", pProduct->MortgageFundUseRange);
		XLOG_INFO("OpenLimitControlLevel [%c] ", pProduct->OpenLimitControlLevel);
		XLOG_INFO("OrderFreqControlLevel [%c] ", pProduct->OrderFreqControlLevel);
		XLOG_INFO("PriceTick [%.8lf] ", pProduct->PriceTick);
		XLOG_INFO("UnderlyingMultiple [%.8lf] ", pProduct->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryProduct>\n");
};

void CTraderSpi::OnRspQryInstrument(CThostFtdcInstrumentField *pInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInstrument> ");
	if (pInstrument)
	{
		XLOG_INFO("reserve1 [{}] ", pInstrument->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pInstrument->ExchangeID);
		XLOG_INFO("InstrumentName [{}] ", pInstrument->InstrumentName);
		XLOG_INFO("reserve2 [{}] ", pInstrument->reserve2);
		XLOG_INFO("reserve3 [{}] ", pInstrument->reserve3);
		XLOG_INFO("CreateDate [{}] ", pInstrument->CreateDate);
		XLOG_INFO("OpenDate [{}] ", pInstrument->OpenDate);
		XLOG_INFO("ExpireDate [{}] ", pInstrument->ExpireDate);
		XLOG_INFO("StartDelivDate [{}] ", pInstrument->StartDelivDate);
		XLOG_INFO("EndDelivDate [{}] ", pInstrument->EndDelivDate);
		XLOG_INFO("reserve4 [{}] ", pInstrument->reserve4);
		XLOG_INFO("InstrumentID [{}] ", pInstrument->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pInstrument->ExchangeInstID);
		XLOG_INFO("ProductID [{}] ", pInstrument->ProductID);
		XLOG_INFO("UnderlyingInstrID [{}] ", pInstrument->UnderlyingInstrID);
		XLOG_INFO("DeliveryYear [{}] ", pInstrument->DeliveryYear);
		XLOG_INFO("DeliveryMonth [{}] ", pInstrument->DeliveryMonth);
		XLOG_INFO("MaxMarketOrderVolume [{}] ", pInstrument->MaxMarketOrderVolume);
		XLOG_INFO("MinMarketOrderVolume [{}] ", pInstrument->MinMarketOrderVolume);
		XLOG_INFO("MaxLimitOrderVolume [{}] ", pInstrument->MaxLimitOrderVolume);
		XLOG_INFO("MinLimitOrderVolume [{}] ", pInstrument->MinLimitOrderVolume);
		XLOG_INFO("VolumeMultiple [{}] ", pInstrument->VolumeMultiple);
		XLOG_INFO("IsTrading [{}] ", pInstrument->IsTrading);
		XLOG_INFO("ProductClass [%c] ", pInstrument->ProductClass);
		XLOG_INFO("InstLifePhase [%c] ", pInstrument->InstLifePhase);
		XLOG_INFO("PositionType [%c] ", pInstrument->PositionType);
		XLOG_INFO("PositionDateType [%c] ", pInstrument->PositionDateType);
		XLOG_INFO("MaxMarginSideAlgorithm [%c] ", pInstrument->MaxMarginSideAlgorithm);
		XLOG_INFO("OptionsType [%c] ", pInstrument->OptionsType);
		XLOG_INFO("CombinationType [%c] ", pInstrument->CombinationType);
		XLOG_INFO("PriceTick [%.8lf] ", pInstrument->PriceTick);
		XLOG_INFO("LongMarginRatio [%.8lf] ", pInstrument->LongMarginRatio);
		XLOG_INFO("ShortMarginRatio [%.8lf] ", pInstrument->ShortMarginRatio);
		XLOG_INFO("StrikePrice [%.8lf] ", pInstrument->StrikePrice);
		XLOG_INFO("UnderlyingMultiple [%.8lf] ", pInstrument->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInstrument>\n");
};

void CTraderSpi::OnRspQryDepthMarketData(CThostFtdcDepthMarketDataField *pDepthMarketData, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryDepthMarketData> ");
	if (pDepthMarketData)
	{
		XLOG_INFO("TradingDay [{}] ", pDepthMarketData->TradingDay);
		XLOG_INFO("reserve1 [{}] ", pDepthMarketData->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pDepthMarketData->ExchangeID);
		XLOG_INFO("reserve2 [{}] ", pDepthMarketData->reserve2);
		XLOG_INFO("UpdateTime [{}] ", pDepthMarketData->UpdateTime);
		XLOG_INFO("ActionDay [{}] ", pDepthMarketData->ActionDay);
		XLOG_INFO("InstrumentID [{}] ", pDepthMarketData->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pDepthMarketData->ExchangeInstID);
		XLOG_INFO("Volume [{}] ", pDepthMarketData->Volume);
		XLOG_INFO("UpdateMillisec [{}] ", pDepthMarketData->UpdateMillisec);
		XLOG_INFO("BidVolume1 [{}] ", pDepthMarketData->BidVolume1);
		XLOG_INFO("AskVolume1 [{}] ", pDepthMarketData->AskVolume1);
		XLOG_INFO("BidVolume2 [{}] ", pDepthMarketData->BidVolume2);
		XLOG_INFO("AskVolume2 [{}] ", pDepthMarketData->AskVolume2);
		XLOG_INFO("BidVolume3 [{}] ", pDepthMarketData->BidVolume3);
		XLOG_INFO("AskVolume3 [{}] ", pDepthMarketData->AskVolume3);
		XLOG_INFO("BidVolume4 [{}] ", pDepthMarketData->BidVolume4);
		XLOG_INFO("AskVolume4 [{}] ", pDepthMarketData->AskVolume4);
		XLOG_INFO("BidVolume5 [{}] ", pDepthMarketData->BidVolume5);
		XLOG_INFO("AskVolume5 [{}] ", pDepthMarketData->AskVolume5);
		XLOG_INFO("LastPrice [%.8lf] ", pDepthMarketData->LastPrice);
		XLOG_INFO("PreSettlementPrice [%.8lf] ", pDepthMarketData->PreSettlementPrice);
		XLOG_INFO("PreClosePrice [%.8lf] ", pDepthMarketData->PreClosePrice);
		XLOG_INFO("PreOpenInterest [%.8lf] ", pDepthMarketData->PreOpenInterest);
		XLOG_INFO("OpenPrice [%.8lf] ", pDepthMarketData->OpenPrice);
		XLOG_INFO("HighestPrice [%.8lf] ", pDepthMarketData->HighestPrice);
		XLOG_INFO("LowestPrice [%.8lf] ", pDepthMarketData->LowestPrice);
		XLOG_INFO("Turnover [%.8lf] ", pDepthMarketData->Turnover);
		XLOG_INFO("OpenInterest [%.8lf] ", pDepthMarketData->OpenInterest);
		XLOG_INFO("ClosePrice [%.8lf] ", pDepthMarketData->ClosePrice);
		XLOG_INFO("SettlementPrice [%.8lf] ", pDepthMarketData->SettlementPrice);
		XLOG_INFO("UpperLimitPrice [%.8lf] ", pDepthMarketData->UpperLimitPrice);
		XLOG_INFO("LowerLimitPrice [%.8lf] ", pDepthMarketData->LowerLimitPrice);
		XLOG_INFO("PreDelta [%.8lf] ", pDepthMarketData->PreDelta);
		XLOG_INFO("CurrDelta [%.8lf] ", pDepthMarketData->CurrDelta);
		XLOG_INFO("BidPrice1 [%.8lf] ", pDepthMarketData->BidPrice1);
		XLOG_INFO("AskPrice1 [%.8lf] ", pDepthMarketData->AskPrice1);
		XLOG_INFO("BidPrice2 [%.8lf] ", pDepthMarketData->BidPrice2);
		XLOG_INFO("AskPrice2 [%.8lf] ", pDepthMarketData->AskPrice2);
		XLOG_INFO("BidPrice3 [%.8lf] ", pDepthMarketData->BidPrice3);
		XLOG_INFO("AskPrice3 [%.8lf] ", pDepthMarketData->AskPrice3);
		XLOG_INFO("BidPrice4 [%.8lf] ", pDepthMarketData->BidPrice4);
		XLOG_INFO("AskPrice4 [%.8lf] ", pDepthMarketData->AskPrice4);
		XLOG_INFO("BidPrice5 [%.8lf] ", pDepthMarketData->BidPrice5);
		XLOG_INFO("AskPrice5 [%.8lf] ", pDepthMarketData->AskPrice5);
		XLOG_INFO("AveragePrice [%.8lf] ", pDepthMarketData->AveragePrice);
		XLOG_INFO("BandingUpperPrice [%.8lf] ", pDepthMarketData->BandingUpperPrice);
		XLOG_INFO("BandingLowerPrice [%.8lf] ", pDepthMarketData->BandingLowerPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryDepthMarketData>\n");
};

void CTraderSpi::OnRspQryTraderOffer(CThostFtdcTraderOfferField *pTraderOffer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTraderOffer> ");
	if (pTraderOffer)
	{
		XLOG_INFO("ExchangeID [{}] ", pTraderOffer->ExchangeID);
		XLOG_INFO("TraderID [{}] ", pTraderOffer->TraderID);
		XLOG_INFO("ParticipantID [{}] ", pTraderOffer->ParticipantID);
		XLOG_INFO("Password [{}] ", pTraderOffer->Password);
		XLOG_INFO("OrderLocalID [{}] ", pTraderOffer->OrderLocalID);
		XLOG_INFO("ConnectRequestDate [{}] ", pTraderOffer->ConnectRequestDate);
		XLOG_INFO("ConnectRequestTime [{}] ", pTraderOffer->ConnectRequestTime);
		XLOG_INFO("LastReportDate [{}] ", pTraderOffer->LastReportDate);
		XLOG_INFO("LastReportTime [{}] ", pTraderOffer->LastReportTime);
		XLOG_INFO("ConnectDate [{}] ", pTraderOffer->ConnectDate);
		XLOG_INFO("ConnectTime [{}] ", pTraderOffer->ConnectTime);
		XLOG_INFO("StartDate [{}] ", pTraderOffer->StartDate);
		XLOG_INFO("StartTime [{}] ", pTraderOffer->StartTime);
		XLOG_INFO("TradingDay [{}] ", pTraderOffer->TradingDay);
		XLOG_INFO("BrokerID [{}] ", pTraderOffer->BrokerID);
		XLOG_INFO("MaxTradeID [{}] ", pTraderOffer->MaxTradeID);
		XLOG_INFO("MaxOrderMessageReference [{}] ", pTraderOffer->MaxOrderMessageReference);
		XLOG_INFO("InstallID [{}] ", pTraderOffer->InstallID);
		XLOG_INFO("TraderConnectStatus [%c] ", pTraderOffer->TraderConnectStatus);
		XLOG_INFO("OrderCancelAlg [%c] ", pTraderOffer->OrderCancelAlg);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTraderOffer>\n");
};

void CTraderSpi::OnRspQrySettlementInfo(CThostFtdcSettlementInfoField *pSettlementInfo, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySettlementInfo> ");
	if (pSettlementInfo)
	{
		XLOG_INFO("TradingDay [{}] ", pSettlementInfo->TradingDay);
		XLOG_INFO("BrokerID [{}] ", pSettlementInfo->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pSettlementInfo->InvestorID);
		XLOG_INFO("Content [{}] ", pSettlementInfo->Content);
		XLOG_INFO("AccountID [{}] ", pSettlementInfo->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pSettlementInfo->CurrencyID);
		XLOG_INFO("SettlementID [{}] ", pSettlementInfo->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pSettlementInfo->SequenceNo);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySettlementInfo>\n");
};

void CTraderSpi::OnRspQryTransferBank(CThostFtdcTransferBankField *pTransferBank, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTransferBank> ");
	if (pTransferBank)
	{
		XLOG_INFO("BankID [{}] ", pTransferBank->BankID);
		XLOG_INFO("BankBrchID [{}] ", pTransferBank->BankBrchID);
		XLOG_INFO("BankName [{}] ", pTransferBank->BankName);
		XLOG_INFO("IsActive [{}] ", pTransferBank->IsActive);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTransferBank>\n");
};

void CTraderSpi::OnRspQryInvestorPositionDetail(CThostFtdcInvestorPositionDetailField *pInvestorPositionDetail, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestorPositionDetail> ");
	if (pInvestorPositionDetail)
	{
		XLOG_INFO("reserve1 [{}] ", pInvestorPositionDetail->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInvestorPositionDetail->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInvestorPositionDetail->InvestorID);
		XLOG_INFO("OpenDate [{}] ", pInvestorPositionDetail->OpenDate);
		XLOG_INFO("TradeID [{}] ", pInvestorPositionDetail->TradeID);
		XLOG_INFO("TradingDay [{}] ", pInvestorPositionDetail->TradingDay);
		XLOG_INFO("reserve2 [{}] ", pInvestorPositionDetail->reserve2);
		XLOG_INFO("ExchangeID [{}] ", pInvestorPositionDetail->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInvestorPositionDetail->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInvestorPositionDetail->InstrumentID);
		XLOG_INFO("CombInstrumentID [{}] ", pInvestorPositionDetail->CombInstrumentID);
		XLOG_INFO("Volume [{}] ", pInvestorPositionDetail->Volume);
		XLOG_INFO("SettlementID [{}] ", pInvestorPositionDetail->SettlementID);
		XLOG_INFO("CloseVolume [{}] ", pInvestorPositionDetail->CloseVolume);
		XLOG_INFO("TimeFirstVolume [{}] ", pInvestorPositionDetail->TimeFirstVolume);
		XLOG_INFO("HedgeFlag [%c] ", pInvestorPositionDetail->HedgeFlag);
		XLOG_INFO("Direction [%c] ", pInvestorPositionDetail->Direction);
		XLOG_INFO("TradeType [%c] ", pInvestorPositionDetail->TradeType);
		XLOG_INFO("SpecPosiType [%c] ", pInvestorPositionDetail->SpecPosiType);
		XLOG_INFO("OpenPrice [%.8lf] ", pInvestorPositionDetail->OpenPrice);
		XLOG_INFO("CloseProfitByDate [%.8lf] ", pInvestorPositionDetail->CloseProfitByDate);
		XLOG_INFO("CloseProfitByTrade [%.8lf] ", pInvestorPositionDetail->CloseProfitByTrade);
		XLOG_INFO("PositionProfitByDate [%.8lf] ", pInvestorPositionDetail->PositionProfitByDate);
		XLOG_INFO("PositionProfitByTrade [%.8lf] ", pInvestorPositionDetail->PositionProfitByTrade);
		XLOG_INFO("Margin [%.8lf] ", pInvestorPositionDetail->Margin);
		XLOG_INFO("ExchMargin [%.8lf] ", pInvestorPositionDetail->ExchMargin);
		XLOG_INFO("MarginRateByMoney [%.8lf] ", pInvestorPositionDetail->MarginRateByMoney);
		XLOG_INFO("MarginRateByVolume [%.8lf] ", pInvestorPositionDetail->MarginRateByVolume);
		XLOG_INFO("LastSettlementPrice [%.8lf] ", pInvestorPositionDetail->LastSettlementPrice);
		XLOG_INFO("SettlementPrice [%.8lf] ", pInvestorPositionDetail->SettlementPrice);
		XLOG_INFO("CloseAmount [%.8lf] ", pInvestorPositionDetail->CloseAmount);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestorPositionDetail>\n");
};

void CTraderSpi::OnRspQryNotice(CThostFtdcNoticeField *pNotice, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryNotice> ");
	if (pNotice)
	{
		XLOG_INFO("BrokerID [{}] ", pNotice->BrokerID);
		XLOG_INFO("Content [{}] ", pNotice->Content);
		XLOG_INFO("SequenceLabel [{}] ", pNotice->SequenceLabel);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryNotice>\n");
};

void CTraderSpi::OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySettlementInfoConfirm> ");
	if (pSettlementInfoConfirm)
	{
		XLOG_INFO("BrokerID [{}] ", pSettlementInfoConfirm->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pSettlementInfoConfirm->InvestorID);
		XLOG_INFO("ConfirmDate [{}] ", pSettlementInfoConfirm->ConfirmDate);
		XLOG_INFO("ConfirmTime [{}] ", pSettlementInfoConfirm->ConfirmTime);
		XLOG_INFO("AccountID [{}] ", pSettlementInfoConfirm->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pSettlementInfoConfirm->CurrencyID);
		XLOG_INFO("SettlementID [{}] ", pSettlementInfoConfirm->SettlementID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySettlementInfoConfirm>\n");
};

void CTraderSpi::OnRspQryInvestorPositionCombineDetail(CThostFtdcInvestorPositionCombineDetailField *pInvestorPositionCombineDetail, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestorPositionCombineDetail> ");
	if (pInvestorPositionCombineDetail)
	{
		XLOG_INFO("TradingDay [{}] ", pInvestorPositionCombineDetail->TradingDay);
		XLOG_INFO("OpenDate [{}] ", pInvestorPositionCombineDetail->OpenDate);
		XLOG_INFO("ExchangeID [{}] ", pInvestorPositionCombineDetail->ExchangeID);
		XLOG_INFO("BrokerID [{}] ", pInvestorPositionCombineDetail->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInvestorPositionCombineDetail->InvestorID);
		XLOG_INFO("ComTradeID [{}] ", pInvestorPositionCombineDetail->ComTradeID);
		XLOG_INFO("TradeID [{}] ", pInvestorPositionCombineDetail->TradeID);
		XLOG_INFO("reserve1 [{}] ", pInvestorPositionCombineDetail->reserve1);
		XLOG_INFO("reserve2 [{}] ", pInvestorPositionCombineDetail->reserve2);
		XLOG_INFO("InvestUnitID [{}] ", pInvestorPositionCombineDetail->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInvestorPositionCombineDetail->InstrumentID);
		XLOG_INFO("CombInstrumentID [{}] ", pInvestorPositionCombineDetail->CombInstrumentID);
		XLOG_INFO("SettlementID [{}] ", pInvestorPositionCombineDetail->SettlementID);
		XLOG_INFO("TotalAmt [{}] ", pInvestorPositionCombineDetail->TotalAmt);
		XLOG_INFO("LegID [{}] ", pInvestorPositionCombineDetail->LegID);
		XLOG_INFO("LegMultiple [{}] ", pInvestorPositionCombineDetail->LegMultiple);
		XLOG_INFO("TradeGroupID [{}] ", pInvestorPositionCombineDetail->TradeGroupID);
		XLOG_INFO("HedgeFlag [%c] ", pInvestorPositionCombineDetail->HedgeFlag);
		XLOG_INFO("Direction [%c] ", pInvestorPositionCombineDetail->Direction);
		XLOG_INFO("Margin [%.8lf] ", pInvestorPositionCombineDetail->Margin);
		XLOG_INFO("ExchMargin [%.8lf] ", pInvestorPositionCombineDetail->ExchMargin);
		XLOG_INFO("MarginRateByMoney [%.8lf] ", pInvestorPositionCombineDetail->MarginRateByMoney);
		XLOG_INFO("MarginRateByVolume [%.8lf] ", pInvestorPositionCombineDetail->MarginRateByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestorPositionCombineDetail>\n");
};

void CTraderSpi::OnRspQryCFMMCTradingAccountKey(CThostFtdcCFMMCTradingAccountKeyField *pCFMMCTradingAccountKey, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryCFMMCTradingAccountKey> ");
	if (pCFMMCTradingAccountKey)
	{
		XLOG_INFO("BrokerID [{}] ", pCFMMCTradingAccountKey->BrokerID);
		XLOG_INFO("ParticipantID [{}] ", pCFMMCTradingAccountKey->ParticipantID);
		XLOG_INFO("AccountID [{}] ", pCFMMCTradingAccountKey->AccountID);
		XLOG_INFO("CurrentKey [{}] ", pCFMMCTradingAccountKey->CurrentKey);
		XLOG_INFO("KeyID [{}] ", pCFMMCTradingAccountKey->KeyID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryCFMMCTradingAccountKey>\n");
};

void CTraderSpi::OnRspQryEWarrantOffset(CThostFtdcEWarrantOffsetField *pEWarrantOffset, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryEWarrantOffset> ");
	if (pEWarrantOffset)
	{
		XLOG_INFO("TradingDay [{}] ", pEWarrantOffset->TradingDay);
		XLOG_INFO("BrokerID [{}] ", pEWarrantOffset->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pEWarrantOffset->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pEWarrantOffset->ExchangeID);
		XLOG_INFO("reserve1 [{}] ", pEWarrantOffset->reserve1);
		XLOG_INFO("InvestUnitID [{}] ", pEWarrantOffset->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pEWarrantOffset->InstrumentID);
		XLOG_INFO("Volume [{}] ", pEWarrantOffset->Volume);
		XLOG_INFO("Direction [%c] ", pEWarrantOffset->Direction);
		XLOG_INFO("HedgeFlag [%c] ", pEWarrantOffset->HedgeFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryEWarrantOffset>\n");
};

void CTraderSpi::OnRspQryInvestorProductGroupMargin(CThostFtdcInvestorProductGroupMarginField *pInvestorProductGroupMargin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestorProductGroupMargin> ");
	if (pInvestorProductGroupMargin)
	{
		XLOG_INFO("reserve1 [{}] ", pInvestorProductGroupMargin->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInvestorProductGroupMargin->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInvestorProductGroupMargin->InvestorID);
		XLOG_INFO("TradingDay [{}] ", pInvestorProductGroupMargin->TradingDay);
		XLOG_INFO("ExchangeID [{}] ", pInvestorProductGroupMargin->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInvestorProductGroupMargin->InvestUnitID);
		XLOG_INFO("ProductGroupID [{}] ", pInvestorProductGroupMargin->ProductGroupID);
		XLOG_INFO("SettlementID [{}] ", pInvestorProductGroupMargin->SettlementID);
		XLOG_INFO("HedgeFlag [%c] ", pInvestorProductGroupMargin->HedgeFlag);
		XLOG_INFO("FrozenMargin [%.8lf] ", pInvestorProductGroupMargin->FrozenMargin);
		XLOG_INFO("LongFrozenMargin [%.8lf] ", pInvestorProductGroupMargin->LongFrozenMargin);
		XLOG_INFO("ShortFrozenMargin [%.8lf] ", pInvestorProductGroupMargin->ShortFrozenMargin);
		XLOG_INFO("UseMargin [%.8lf] ", pInvestorProductGroupMargin->UseMargin);
		XLOG_INFO("LongUseMargin [%.8lf] ", pInvestorProductGroupMargin->LongUseMargin);
		XLOG_INFO("ShortUseMargin [%.8lf] ", pInvestorProductGroupMargin->ShortUseMargin);
		XLOG_INFO("ExchMargin [%.8lf] ", pInvestorProductGroupMargin->ExchMargin);
		XLOG_INFO("LongExchMargin [%.8lf] ", pInvestorProductGroupMargin->LongExchMargin);
		XLOG_INFO("ShortExchMargin [%.8lf] ", pInvestorProductGroupMargin->ShortExchMargin);
		XLOG_INFO("CloseProfit [%.8lf] ", pInvestorProductGroupMargin->CloseProfit);
		XLOG_INFO("FrozenCommission [%.8lf] ", pInvestorProductGroupMargin->FrozenCommission);
		XLOG_INFO("Commission [%.8lf] ", pInvestorProductGroupMargin->Commission);
		XLOG_INFO("FrozenCash [%.8lf] ", pInvestorProductGroupMargin->FrozenCash);
		XLOG_INFO("CashIn [%.8lf] ", pInvestorProductGroupMargin->CashIn);
		XLOG_INFO("PositionProfit [%.8lf] ", pInvestorProductGroupMargin->PositionProfit);
		XLOG_INFO("OffsetAmount [%.8lf] ", pInvestorProductGroupMargin->OffsetAmount);
		XLOG_INFO("LongOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->LongOffsetAmount);
		XLOG_INFO("ShortOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ShortOffsetAmount);
		XLOG_INFO("ExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ExchOffsetAmount);
		XLOG_INFO("LongExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->LongExchOffsetAmount);
		XLOG_INFO("ShortExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ShortExchOffsetAmount);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestorProductGroupMargin>\n");
};

void CTraderSpi::OnRspQryExchangeMarginRate(CThostFtdcExchangeMarginRateField *pExchangeMarginRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryExchangeMarginRate> ");
	if (pExchangeMarginRate)
	{
		XLOG_INFO("BrokerID [{}] ", pExchangeMarginRate->BrokerID);
		XLOG_INFO("reserve1 [{}] ", pExchangeMarginRate->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pExchangeMarginRate->ExchangeID);
		XLOG_INFO("InstrumentID [{}] ", pExchangeMarginRate->InstrumentID);
		XLOG_INFO("HedgeFlag [%c] ", pExchangeMarginRate->HedgeFlag);
		XLOG_INFO("LongMarginRatioByMoney [%.8lf] ", pExchangeMarginRate->LongMarginRatioByMoney);
		XLOG_INFO("LongMarginRatioByVolume [%.8lf] ", pExchangeMarginRate->LongMarginRatioByVolume);
		XLOG_INFO("ShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRate->ShortMarginRatioByMoney);
		XLOG_INFO("ShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRate->ShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryExchangeMarginRate>\n");
};

void CTraderSpi::OnRspQryExchangeMarginRateAdjust(CThostFtdcExchangeMarginRateAdjustField *pExchangeMarginRateAdjust, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryExchangeMarginRateAdjust> ");
	if (pExchangeMarginRateAdjust)
	{
		XLOG_INFO("BrokerID [{}] ", pExchangeMarginRateAdjust->BrokerID);
		XLOG_INFO("reserve1 [{}] ", pExchangeMarginRateAdjust->reserve1);
		XLOG_INFO("InstrumentID [{}] ", pExchangeMarginRateAdjust->InstrumentID);
		XLOG_INFO("HedgeFlag [%c] ", pExchangeMarginRateAdjust->HedgeFlag);
		XLOG_INFO("LongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->LongMarginRatioByMoney);
		XLOG_INFO("LongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->LongMarginRatioByVolume);
		XLOG_INFO("ShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ShortMarginRatioByMoney);
		XLOG_INFO("ShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ShortMarginRatioByVolume);
		XLOG_INFO("ExchLongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ExchLongMarginRatioByMoney);
		XLOG_INFO("ExchLongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ExchLongMarginRatioByVolume);
		XLOG_INFO("ExchShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ExchShortMarginRatioByMoney);
		XLOG_INFO("ExchShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ExchShortMarginRatioByVolume);
		XLOG_INFO("NoLongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->NoLongMarginRatioByMoney);
		XLOG_INFO("NoLongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->NoLongMarginRatioByVolume);
		XLOG_INFO("NoShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->NoShortMarginRatioByMoney);
		XLOG_INFO("NoShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->NoShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryExchangeMarginRateAdjust>\n");
};

void CTraderSpi::OnRspQryExchangeRate(CThostFtdcExchangeRateField *pExchangeRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryExchangeRate> ");
	if (pExchangeRate)
	{
		XLOG_INFO("BrokerID [{}] ", pExchangeRate->BrokerID);
		XLOG_INFO("FromCurrencyID [{}] ", pExchangeRate->FromCurrencyID);
		XLOG_INFO("ToCurrencyID [{}] ", pExchangeRate->ToCurrencyID);
		XLOG_INFO("FromCurrencyUnit [%.8lf] ", pExchangeRate->FromCurrencyUnit);
		XLOG_INFO("ExchangeRate [%.8lf] ", pExchangeRate->ExchangeRate);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryExchangeRate>\n");
};

void CTraderSpi::OnRspQrySecAgentACIDMap(CThostFtdcSecAgentACIDMapField *pSecAgentACIDMap, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySecAgentACIDMap> ");
	if (pSecAgentACIDMap)
	{
		XLOG_INFO("BrokerID [{}] ", pSecAgentACIDMap->BrokerID);
		XLOG_INFO("UserID [{}] ", pSecAgentACIDMap->UserID);
		XLOG_INFO("AccountID [{}] ", pSecAgentACIDMap->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pSecAgentACIDMap->CurrencyID);
		XLOG_INFO("BrokerSecAgentID [{}] ", pSecAgentACIDMap->BrokerSecAgentID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySecAgentACIDMap>\n");
};

void CTraderSpi::OnRspQryProductExchRate(CThostFtdcProductExchRateField *pProductExchRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryProductExchRate> ");
	if (pProductExchRate)
	{
		XLOG_INFO("reserve1 [{}] ", pProductExchRate->reserve1);
		XLOG_INFO("QuoteCurrencyID [{}] ", pProductExchRate->QuoteCurrencyID);
		XLOG_INFO("ExchangeID [{}] ", pProductExchRate->ExchangeID);
		XLOG_INFO("ProductID [{}] ", pProductExchRate->ProductID);
		XLOG_INFO("ExchangeRate [%.8lf] ", pProductExchRate->ExchangeRate);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryProductExchRate>\n");
};

void CTraderSpi::OnRspQryProductGroup(CThostFtdcProductGroupField *pProductGroup, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryProductGroup> ");
	if (pProductGroup)
	{
		XLOG_INFO("reserve1 [{}] ", pProductGroup->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pProductGroup->ExchangeID);
		XLOG_INFO("reserve2 [{}] ", pProductGroup->reserve2);
		XLOG_INFO("ProductID [{}] ", pProductGroup->ProductID);
		XLOG_INFO("ProductGroupID [{}] ", pProductGroup->ProductGroupID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryProductGroup>\n");
};

void CTraderSpi::OnRspQryMMInstrumentCommissionRate(CThostFtdcMMInstrumentCommissionRateField *pMMInstrumentCommissionRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryMMInstrumentCommissionRate> ");
	if (pMMInstrumentCommissionRate)
	{
		XLOG_INFO("reserve1 [{}] ", pMMInstrumentCommissionRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pMMInstrumentCommissionRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pMMInstrumentCommissionRate->InvestorID);
		XLOG_INFO("InstrumentID [{}] ", pMMInstrumentCommissionRate->InstrumentID);
		XLOG_INFO("InvestorRange [%c] ", pMMInstrumentCommissionRate->InvestorRange);
		XLOG_INFO("OpenRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->OpenRatioByMoney);
		XLOG_INFO("OpenRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->OpenRatioByVolume);
		XLOG_INFO("CloseRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->CloseRatioByMoney);
		XLOG_INFO("CloseRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->CloseRatioByVolume);
		XLOG_INFO("CloseTodayRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->CloseTodayRatioByMoney);
		XLOG_INFO("CloseTodayRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->CloseTodayRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryMMInstrumentCommissionRate>\n");
};

void CTraderSpi::OnRspQryMMOptionInstrCommRate(CThostFtdcMMOptionInstrCommRateField *pMMOptionInstrCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryMMOptionInstrCommRate> ");
	if (pMMOptionInstrCommRate)
	{
		XLOG_INFO("reserve1 [{}] ", pMMOptionInstrCommRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pMMOptionInstrCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pMMOptionInstrCommRate->InvestorID);
		XLOG_INFO("InstrumentID [{}] ", pMMOptionInstrCommRate->InstrumentID);
		XLOG_INFO("InvestorRange [%c] ", pMMOptionInstrCommRate->InvestorRange);
		XLOG_INFO("OpenRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->OpenRatioByMoney);
		XLOG_INFO("OpenRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->OpenRatioByVolume);
		XLOG_INFO("CloseRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->CloseRatioByMoney);
		XLOG_INFO("CloseRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->CloseRatioByVolume);
		XLOG_INFO("CloseTodayRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->CloseTodayRatioByMoney);
		XLOG_INFO("CloseTodayRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->CloseTodayRatioByVolume);
		XLOG_INFO("StrikeRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->StrikeRatioByMoney);
		XLOG_INFO("StrikeRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->StrikeRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryMMOptionInstrCommRate>\n");
};

void CTraderSpi::OnRspQryInstrumentOrderCommRate(CThostFtdcInstrumentOrderCommRateField *pInstrumentOrderCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInstrumentOrderCommRate> ");
	if (pInstrumentOrderCommRate)
	{
		XLOG_INFO("reserve1 [{}] ", pInstrumentOrderCommRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pInstrumentOrderCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInstrumentOrderCommRate->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pInstrumentOrderCommRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInstrumentOrderCommRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInstrumentOrderCommRate->InstrumentID);
		XLOG_INFO("InvestorRange [%c] ", pInstrumentOrderCommRate->InvestorRange);
		XLOG_INFO("HedgeFlag [%c] ", pInstrumentOrderCommRate->HedgeFlag);
		XLOG_INFO("OrderCommByVolume [%.8lf] ", pInstrumentOrderCommRate->OrderCommByVolume);
		XLOG_INFO("OrderActionCommByVolume [%.8lf] ", pInstrumentOrderCommRate->OrderActionCommByVolume);
		XLOG_INFO("OrderCommByTrade [%.8lf] ", pInstrumentOrderCommRate->OrderCommByTrade);
		XLOG_INFO("OrderActionCommByTrade [%.8lf] ", pInstrumentOrderCommRate->OrderActionCommByTrade);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInstrumentOrderCommRate>\n");
};

void CTraderSpi::OnRspQrySecAgentTradingAccount(CThostFtdcTradingAccountField *pTradingAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySecAgentTradingAccount> ");
	if (pTradingAccount)
	{
		XLOG_INFO("BrokerID [{}] ", pTradingAccount->BrokerID);
		XLOG_INFO("AccountID [{}] ", pTradingAccount->AccountID);
		XLOG_INFO("TradingDay [{}] ", pTradingAccount->TradingDay);
		XLOG_INFO("CurrencyID [{}] ", pTradingAccount->CurrencyID);
		XLOG_INFO("SettlementID [{}] ", pTradingAccount->SettlementID);
		XLOG_INFO("BizType [%c] ", pTradingAccount->BizType);
		XLOG_INFO("PreMortgage [%.8lf] ", pTradingAccount->PreMortgage);
		XLOG_INFO("PreCredit [%.8lf] ", pTradingAccount->PreCredit);
		XLOG_INFO("PreDeposit [%.8lf] ", pTradingAccount->PreDeposit);
		XLOG_INFO("PreBalance [%.8lf] ", pTradingAccount->PreBalance);
		XLOG_INFO("PreMargin [%.8lf] ", pTradingAccount->PreMargin);
		XLOG_INFO("InterestBase [%.8lf] ", pTradingAccount->InterestBase);
		XLOG_INFO("Interest [%.8lf] ", pTradingAccount->Interest);
		XLOG_INFO("Deposit [%.8lf] ", pTradingAccount->Deposit);
		XLOG_INFO("Withdraw [%.8lf] ", pTradingAccount->Withdraw);
		XLOG_INFO("FrozenMargin [%.8lf] ", pTradingAccount->FrozenMargin);
		XLOG_INFO("FrozenCash [%.8lf] ", pTradingAccount->FrozenCash);
		XLOG_INFO("FrozenCommission [%.8lf] ", pTradingAccount->FrozenCommission);
		XLOG_INFO("CurrMargin [%.8lf] ", pTradingAccount->CurrMargin);
		XLOG_INFO("CashIn [%.8lf] ", pTradingAccount->CashIn);
		XLOG_INFO("Commission [%.8lf] ", pTradingAccount->Commission);
		XLOG_INFO("CloseProfit [%.8lf] ", pTradingAccount->CloseProfit);
		XLOG_INFO("PositionProfit [%.8lf] ", pTradingAccount->PositionProfit);
		XLOG_INFO("Balance [%.8lf] ", pTradingAccount->Balance);
		XLOG_INFO("Available [%.8lf] ", pTradingAccount->Available);
		XLOG_INFO("WithdrawQuota [%.8lf] ", pTradingAccount->WithdrawQuota);
		XLOG_INFO("Reserve [%.8lf] ", pTradingAccount->Reserve);
		XLOG_INFO("Credit [%.8lf] ", pTradingAccount->Credit);
		XLOG_INFO("Mortgage [%.8lf] ", pTradingAccount->Mortgage);
		XLOG_INFO("ExchangeMargin [%.8lf] ", pTradingAccount->ExchangeMargin);
		XLOG_INFO("DeliveryMargin [%.8lf] ", pTradingAccount->DeliveryMargin);
		XLOG_INFO("ExchangeDeliveryMargin [%.8lf] ", pTradingAccount->ExchangeDeliveryMargin);
		XLOG_INFO("ReserveBalance [%.8lf] ", pTradingAccount->ReserveBalance);
		XLOG_INFO("PreFundMortgageIn [%.8lf] ", pTradingAccount->PreFundMortgageIn);
		XLOG_INFO("PreFundMortgageOut [%.8lf] ", pTradingAccount->PreFundMortgageOut);
		XLOG_INFO("FundMortgageIn [%.8lf] ", pTradingAccount->FundMortgageIn);
		XLOG_INFO("FundMortgageOut [%.8lf] ", pTradingAccount->FundMortgageOut);
		XLOG_INFO("FundMortgageAvailable [%.8lf] ", pTradingAccount->FundMortgageAvailable);
		XLOG_INFO("MortgageableFund [%.8lf] ", pTradingAccount->MortgageableFund);
		XLOG_INFO("SpecProductMargin [%.8lf] ", pTradingAccount->SpecProductMargin);
		XLOG_INFO("SpecProductFrozenMargin [%.8lf] ", pTradingAccount->SpecProductFrozenMargin);
		XLOG_INFO("SpecProductCommission [%.8lf] ", pTradingAccount->SpecProductCommission);
		XLOG_INFO("SpecProductFrozenCommission [%.8lf] ", pTradingAccount->SpecProductFrozenCommission);
		XLOG_INFO("SpecProductPositionProfit [%.8lf] ", pTradingAccount->SpecProductPositionProfit);
		XLOG_INFO("SpecProductCloseProfit [%.8lf] ", pTradingAccount->SpecProductCloseProfit);
		XLOG_INFO("SpecProductPositionProfitByAlg [%.8lf] ", pTradingAccount->SpecProductPositionProfitByAlg);
		XLOG_INFO("SpecProductExchangeMargin [%.8lf] ", pTradingAccount->SpecProductExchangeMargin);
		XLOG_INFO("FrozenSwap [%.8lf] ", pTradingAccount->FrozenSwap);
		XLOG_INFO("RemainSwap [%.8lf] ", pTradingAccount->RemainSwap);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySecAgentTradingAccount>\n");
};

void CTraderSpi::OnRspQrySecAgentCheckMode(CThostFtdcSecAgentCheckModeField *pSecAgentCheckMode, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySecAgentCheckMode> ");
	if (pSecAgentCheckMode)
	{
		XLOG_INFO("InvestorID [{}] ", pSecAgentCheckMode->InvestorID);
		XLOG_INFO("BrokerID [{}] ", pSecAgentCheckMode->BrokerID);
		XLOG_INFO("CurrencyID [{}] ", pSecAgentCheckMode->CurrencyID);
		XLOG_INFO("BrokerSecAgentID [{}] ", pSecAgentCheckMode->BrokerSecAgentID);
		XLOG_INFO("CheckSelfAccount [{}] ", pSecAgentCheckMode->CheckSelfAccount);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySecAgentCheckMode>\n");
};

void CTraderSpi::OnRspQrySecAgentTradeInfo(CThostFtdcSecAgentTradeInfoField *pSecAgentTradeInfo, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQrySecAgentTradeInfo> ");
	if (pSecAgentTradeInfo)
	{
		XLOG_INFO("BrokerID [{}] ", pSecAgentTradeInfo->BrokerID);
		XLOG_INFO("BrokerSecAgentID [{}] ", pSecAgentTradeInfo->BrokerSecAgentID);
		XLOG_INFO("InvestorID [{}] ", pSecAgentTradeInfo->InvestorID);
		XLOG_INFO("LongCustomerName [{}] ", pSecAgentTradeInfo->LongCustomerName);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQrySecAgentTradeInfo>\n");
};

void CTraderSpi::OnRspQryOptionInstrTradeCost(CThostFtdcOptionInstrTradeCostField *pOptionInstrTradeCost, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryOptionInstrTradeCost> ");
	if (pOptionInstrTradeCost)
	{
		XLOG_INFO("BrokerID [{}] ", pOptionInstrTradeCost->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOptionInstrTradeCost->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pOptionInstrTradeCost->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pOptionInstrTradeCost->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pOptionInstrTradeCost->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pOptionInstrTradeCost->InstrumentID);
		XLOG_INFO("HedgeFlag [%c] ", pOptionInstrTradeCost->HedgeFlag);
		XLOG_INFO("FixedMargin [%.8lf] ", pOptionInstrTradeCost->FixedMargin);
		XLOG_INFO("MiniMargin [%.8lf] ", pOptionInstrTradeCost->MiniMargin);
		XLOG_INFO("Royalty [%.8lf] ", pOptionInstrTradeCost->Royalty);
		XLOG_INFO("ExchFixedMargin [%.8lf] ", pOptionInstrTradeCost->ExchFixedMargin);
		XLOG_INFO("ExchMiniMargin [%.8lf] ", pOptionInstrTradeCost->ExchMiniMargin);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryOptionInstrTradeCost>\n");
};

void CTraderSpi::OnRspQryOptionInstrCommRate(CThostFtdcOptionInstrCommRateField *pOptionInstrCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryOptionInstrCommRate> ");
	if (pOptionInstrCommRate)
	{
		XLOG_INFO("reserve1 [{}] ", pOptionInstrCommRate->reserve1);
		XLOG_INFO("BrokerID [{}] ", pOptionInstrCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOptionInstrCommRate->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pOptionInstrCommRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pOptionInstrCommRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pOptionInstrCommRate->InstrumentID);
		XLOG_INFO("InvestorRange [%c] ", pOptionInstrCommRate->InvestorRange);
		XLOG_INFO("OpenRatioByMoney [%.8lf] ", pOptionInstrCommRate->OpenRatioByMoney);
		XLOG_INFO("OpenRatioByVolume [%.8lf] ", pOptionInstrCommRate->OpenRatioByVolume);
		XLOG_INFO("CloseRatioByMoney [%.8lf] ", pOptionInstrCommRate->CloseRatioByMoney);
		XLOG_INFO("CloseRatioByVolume [%.8lf] ", pOptionInstrCommRate->CloseRatioByVolume);
		XLOG_INFO("CloseTodayRatioByMoney [%.8lf] ", pOptionInstrCommRate->CloseTodayRatioByMoney);
		XLOG_INFO("CloseTodayRatioByVolume [%.8lf] ", pOptionInstrCommRate->CloseTodayRatioByVolume);
		XLOG_INFO("StrikeRatioByMoney [%.8lf] ", pOptionInstrCommRate->StrikeRatioByMoney);
		XLOG_INFO("StrikeRatioByVolume [%.8lf] ", pOptionInstrCommRate->StrikeRatioByVolume);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryOptionInstrCommRate>\n");
};

void CTraderSpi::OnRspQryExecOrder(CThostFtdcExecOrderField *pExecOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryExecOrder> ");
	if (pExecOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pExecOrder->reserve1);
		XLOG_INFO("ExecOrderRef [{}] ", pExecOrder->ExecOrderRef);
		XLOG_INFO("UserID [{}] ", pExecOrder->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pExecOrder->BusinessUnit);
		XLOG_INFO("ExecOrderLocalID [{}] ", pExecOrder->ExecOrderLocalID);
		XLOG_INFO("ExchangeID [{}] ", pExecOrder->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pExecOrder->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pExecOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pExecOrder->reserve2);
		XLOG_INFO("TraderID [{}] ", pExecOrder->TraderID);
		XLOG_INFO("TradingDay [{}] ", pExecOrder->TradingDay);
		XLOG_INFO("ExecOrderSysID [{}] ", pExecOrder->ExecOrderSysID);
		XLOG_INFO("InsertDate [{}] ", pExecOrder->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pExecOrder->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pExecOrder->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pExecOrder->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pExecOrder->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pExecOrder->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pExecOrder->ActiveUserID);
		XLOG_INFO("BranchID [{}] ", pExecOrder->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pExecOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pExecOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pExecOrder->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pExecOrder->reserve3);
		XLOG_INFO("MacAddress [{}] ", pExecOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pExecOrder->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pExecOrder->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pExecOrder->IPAddress);
		XLOG_INFO("Volume [{}] ", pExecOrder->Volume);
		XLOG_INFO("RequestID [{}] ", pExecOrder->RequestID);
		XLOG_INFO("InstallID [{}] ", pExecOrder->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pExecOrder->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pExecOrder->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pExecOrder->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pExecOrder->FrontID);
		XLOG_INFO("SessionID [{}] ", pExecOrder->SessionID);
		XLOG_INFO("BrokerExecOrderSeq [{}] ", pExecOrder->BrokerExecOrderSeq);
		XLOG_INFO("OffsetFlag [%c] ", pExecOrder->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pExecOrder->HedgeFlag);
		XLOG_INFO("ActionType [%c] ", pExecOrder->ActionType);
		XLOG_INFO("PosiDirection [%c] ", pExecOrder->PosiDirection);
		XLOG_INFO("ReservePositionFlag [%c] ", pExecOrder->ReservePositionFlag);
		XLOG_INFO("CloseFlag [%c] ", pExecOrder->CloseFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pExecOrder->OrderSubmitStatus);
		XLOG_INFO("ExecResult [%c] ", pExecOrder->ExecResult);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryExecOrder>\n");
};

void CTraderSpi::OnRspQryForQuote(CThostFtdcForQuoteField *pForQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryForQuote> ");
	if (pForQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pForQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pForQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pForQuote->reserve1);
		XLOG_INFO("ForQuoteRef [{}] ", pForQuote->ForQuoteRef);
		XLOG_INFO("UserID [{}] ", pForQuote->UserID);
		XLOG_INFO("ForQuoteLocalID [{}] ", pForQuote->ForQuoteLocalID);
		XLOG_INFO("ExchangeID [{}] ", pForQuote->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pForQuote->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pForQuote->ClientID);
		XLOG_INFO("reserve2 [{}] ", pForQuote->reserve2);
		XLOG_INFO("TraderID [{}] ", pForQuote->TraderID);
		XLOG_INFO("InsertDate [{}] ", pForQuote->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pForQuote->InsertTime);
		XLOG_INFO("StatusMsg [{}] ", pForQuote->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pForQuote->ActiveUserID);
		XLOG_INFO("InvestUnitID [{}] ", pForQuote->InvestUnitID);
		XLOG_INFO("reserve3 [{}] ", pForQuote->reserve3);
		XLOG_INFO("MacAddress [{}] ", pForQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pForQuote->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pForQuote->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pForQuote->IPAddress);
		XLOG_INFO("InstallID [{}] ", pForQuote->InstallID);
		XLOG_INFO("FrontID [{}] ", pForQuote->FrontID);
		XLOG_INFO("SessionID [{}] ", pForQuote->SessionID);
		XLOG_INFO("BrokerForQutoSeq [{}] ", pForQuote->BrokerForQutoSeq);
		XLOG_INFO("ForQuoteStatus [%c] ", pForQuote->ForQuoteStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryForQuote>\n");
};

void CTraderSpi::OnRspQryQuote(CThostFtdcQuoteField *pQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryQuote> ");
	if (pQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pQuote->reserve1);
		XLOG_INFO("QuoteRef [{}] ", pQuote->QuoteRef);
		XLOG_INFO("UserID [{}] ", pQuote->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pQuote->BusinessUnit);
		XLOG_INFO("QuoteLocalID [{}] ", pQuote->QuoteLocalID);
		XLOG_INFO("ExchangeID [{}] ", pQuote->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pQuote->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pQuote->ClientID);
		XLOG_INFO("reserve2 [{}] ", pQuote->reserve2);
		XLOG_INFO("TraderID [{}] ", pQuote->TraderID);
		XLOG_INFO("TradingDay [{}] ", pQuote->TradingDay);
		XLOG_INFO("QuoteSysID [{}] ", pQuote->QuoteSysID);
		XLOG_INFO("InsertDate [{}] ", pQuote->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pQuote->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pQuote->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pQuote->ClearingPartID);
		XLOG_INFO("AskOrderSysID [{}] ", pQuote->AskOrderSysID);
		XLOG_INFO("BidOrderSysID [{}] ", pQuote->BidOrderSysID);
		XLOG_INFO("UserProductInfo [{}] ", pQuote->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pQuote->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pQuote->ActiveUserID);
		XLOG_INFO("AskOrderRef [{}] ", pQuote->AskOrderRef);
		XLOG_INFO("BidOrderRef [{}] ", pQuote->BidOrderRef);
		XLOG_INFO("ForQuoteSysID [{}] ", pQuote->ForQuoteSysID);
		XLOG_INFO("BranchID [{}] ", pQuote->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pQuote->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pQuote->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pQuote->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pQuote->reserve3);
		XLOG_INFO("MacAddress [{}] ", pQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pQuote->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pQuote->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pQuote->IPAddress);
		XLOG_INFO("ReplaceSysID [{}] ", pQuote->ReplaceSysID);
		XLOG_INFO("AskVolume [{}] ", pQuote->AskVolume);
		XLOG_INFO("BidVolume [{}] ", pQuote->BidVolume);
		XLOG_INFO("RequestID [{}] ", pQuote->RequestID);
		XLOG_INFO("InstallID [{}] ", pQuote->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pQuote->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pQuote->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pQuote->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pQuote->FrontID);
		XLOG_INFO("SessionID [{}] ", pQuote->SessionID);
		XLOG_INFO("BrokerQuoteSeq [{}] ", pQuote->BrokerQuoteSeq);
		XLOG_INFO("AskOffsetFlag [%c] ", pQuote->AskOffsetFlag);
		XLOG_INFO("BidOffsetFlag [%c] ", pQuote->BidOffsetFlag);
		XLOG_INFO("AskHedgeFlag [%c] ", pQuote->AskHedgeFlag);
		XLOG_INFO("BidHedgeFlag [%c] ", pQuote->BidHedgeFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pQuote->OrderSubmitStatus);
		XLOG_INFO("QuoteStatus [%c] ", pQuote->QuoteStatus);
		XLOG_INFO("AskPrice [%.8lf] ", pQuote->AskPrice);
		XLOG_INFO("BidPrice [%.8lf] ", pQuote->BidPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryQuote>\n");
};

void CTraderSpi::OnRspQryOptionSelfClose(CThostFtdcOptionSelfCloseField *pOptionSelfClose, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryOptionSelfClose> ");
	if (pOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}] ", pOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pOptionSelfClose->reserve1);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pOptionSelfClose->OptionSelfCloseRef);
		XLOG_INFO("UserID [{}] ", pOptionSelfClose->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pOptionSelfClose->BusinessUnit);
		XLOG_INFO("OptionSelfCloseLocalID [{}] ", pOptionSelfClose->OptionSelfCloseLocalID);
		XLOG_INFO("ExchangeID [{}] ", pOptionSelfClose->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pOptionSelfClose->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOptionSelfClose->ClientID);
		XLOG_INFO("reserve2 [{}] ", pOptionSelfClose->reserve2);
		XLOG_INFO("TraderID [{}] ", pOptionSelfClose->TraderID);
		XLOG_INFO("TradingDay [{}] ", pOptionSelfClose->TradingDay);
		XLOG_INFO("OptionSelfCloseSysID [{}] ", pOptionSelfClose->OptionSelfCloseSysID);
		XLOG_INFO("InsertDate [{}] ", pOptionSelfClose->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pOptionSelfClose->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pOptionSelfClose->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pOptionSelfClose->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pOptionSelfClose->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pOptionSelfClose->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pOptionSelfClose->ActiveUserID);
		XLOG_INFO("BranchID [{}] ", pOptionSelfClose->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOptionSelfClose->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pOptionSelfClose->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pOptionSelfClose->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pOptionSelfClose->reserve3);
		XLOG_INFO("MacAddress [{}] ", pOptionSelfClose->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOptionSelfClose->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pOptionSelfClose->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pOptionSelfClose->IPAddress);
		XLOG_INFO("Volume [{}] ", pOptionSelfClose->Volume);
		XLOG_INFO("RequestID [{}] ", pOptionSelfClose->RequestID);
		XLOG_INFO("InstallID [{}] ", pOptionSelfClose->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pOptionSelfClose->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pOptionSelfClose->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pOptionSelfClose->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pOptionSelfClose->FrontID);
		XLOG_INFO("SessionID [{}] ", pOptionSelfClose->SessionID);
		XLOG_INFO("BrokerOptionSelfCloseSeq [{}] ", pOptionSelfClose->BrokerOptionSelfCloseSeq);
		XLOG_INFO("HedgeFlag [%c] ", pOptionSelfClose->HedgeFlag);
		XLOG_INFO("OptSelfCloseFlag [%c] ", pOptionSelfClose->OptSelfCloseFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pOptionSelfClose->OrderSubmitStatus);
		XLOG_INFO("ExecResult [%c] ", pOptionSelfClose->ExecResult);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryOptionSelfClose>\n");
};

void CTraderSpi::OnRspQryInvestUnit(CThostFtdcInvestUnitField *pInvestUnit, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryInvestUnit> ");
	if (pInvestUnit)
	{
		XLOG_INFO("BrokerID [{}] ", pInvestUnit->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInvestUnit->InvestorID);
		XLOG_INFO("InvestUnitID [{}] ", pInvestUnit->InvestUnitID);
		XLOG_INFO("InvestorUnitName [{}] ", pInvestUnit->InvestorUnitName);
		XLOG_INFO("InvestorGroupID [{}] ", pInvestUnit->InvestorGroupID);
		XLOG_INFO("CommModelID [{}] ", pInvestUnit->CommModelID);
		XLOG_INFO("MarginModelID [{}] ", pInvestUnit->MarginModelID);
		XLOG_INFO("AccountID [{}] ", pInvestUnit->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInvestUnit->CurrencyID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryInvestUnit>\n");
};

void CTraderSpi::OnRspQryCombInstrumentGuard(CThostFtdcCombInstrumentGuardField *pCombInstrumentGuard, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryCombInstrumentGuard> ");
	if (pCombInstrumentGuard)
	{
		XLOG_INFO("BrokerID [{}] ", pCombInstrumentGuard->BrokerID);
		XLOG_INFO("reserve1 [{}] ", pCombInstrumentGuard->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pCombInstrumentGuard->ExchangeID);
		XLOG_INFO("InstrumentID [{}] ", pCombInstrumentGuard->InstrumentID);
		XLOG_INFO("GuarantRatio [%.8lf] ", pCombInstrumentGuard->GuarantRatio);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryCombInstrumentGuard>\n");
};

void CTraderSpi::OnRspQryCombAction(CThostFtdcCombActionField *pCombAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryCombAction> ");
	if (pCombAction)
	{
		XLOG_INFO("BrokerID [{}] ", pCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pCombAction->reserve1);
		XLOG_INFO("CombActionRef [{}] ", pCombAction->CombActionRef);
		XLOG_INFO("UserID [{}] ", pCombAction->UserID);
		XLOG_INFO("ActionLocalID [{}] ", pCombAction->ActionLocalID);
		XLOG_INFO("ExchangeID [{}] ", pCombAction->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pCombAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pCombAction->ClientID);
		XLOG_INFO("reserve2 [{}] ", pCombAction->reserve2);
		XLOG_INFO("TraderID [{}] ", pCombAction->TraderID);
		XLOG_INFO("TradingDay [{}] ", pCombAction->TradingDay);
		XLOG_INFO("UserProductInfo [{}] ", pCombAction->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pCombAction->StatusMsg);
		XLOG_INFO("reserve3 [{}] ", pCombAction->reserve3);
		XLOG_INFO("MacAddress [{}] ", pCombAction->MacAddress);
		XLOG_INFO("ComTradeID [{}] ", pCombAction->ComTradeID);
		XLOG_INFO("BranchID [{}] ", pCombAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pCombAction->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pCombAction->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pCombAction->IPAddress);
		XLOG_INFO("Volume [{}] ", pCombAction->Volume);
		XLOG_INFO("InstallID [{}] ", pCombAction->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pCombAction->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pCombAction->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pCombAction->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pCombAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pCombAction->SessionID);
		XLOG_INFO("Direction [%c] ", pCombAction->Direction);
		XLOG_INFO("CombDirection [%c] ", pCombAction->CombDirection);
		XLOG_INFO("HedgeFlag [%c] ", pCombAction->HedgeFlag);
		XLOG_INFO("ActionStatus [%c] ", pCombAction->ActionStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryCombAction>\n");
};

void CTraderSpi::OnRspQryTransferSerial(CThostFtdcTransferSerialField *pTransferSerial, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTransferSerial> ");
	if (pTransferSerial)
	{
		XLOG_INFO("TradeDate [{}] ", pTransferSerial->TradeDate);
		XLOG_INFO("TradingDay [{}] ", pTransferSerial->TradingDay);
		XLOG_INFO("TradeTime [{}] ", pTransferSerial->TradeTime);
		XLOG_INFO("TradeCode [{}] ", pTransferSerial->TradeCode);
		XLOG_INFO("BankID [{}] ", pTransferSerial->BankID);
		XLOG_INFO("BankBranchID [{}] ", pTransferSerial->BankBranchID);
		XLOG_INFO("BankAccount [{}] ", pTransferSerial->BankAccount);
		XLOG_INFO("BankSerial [{}] ", pTransferSerial->BankSerial);
		XLOG_INFO("BrokerID [{}] ", pTransferSerial->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pTransferSerial->BrokerBranchID);
		XLOG_INFO("AccountID [{}] ", pTransferSerial->AccountID);
		XLOG_INFO("InvestorID [{}] ", pTransferSerial->InvestorID);
		XLOG_INFO("IdentifiedCardNo [{}] ", pTransferSerial->IdentifiedCardNo);
		XLOG_INFO("CurrencyID [{}] ", pTransferSerial->CurrencyID);
		XLOG_INFO("OperatorCode [{}] ", pTransferSerial->OperatorCode);
		XLOG_INFO("BankNewAccount [{}] ", pTransferSerial->BankNewAccount);
		XLOG_INFO("ErrorMsg [{}] ", pTransferSerial->ErrorMsg);
		XLOG_INFO("PlateSerial [{}] ", pTransferSerial->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pTransferSerial->SessionID);
		XLOG_INFO("FutureSerial [{}] ", pTransferSerial->FutureSerial);
		XLOG_INFO("ErrorID [{}] ", pTransferSerial->ErrorID);
		XLOG_INFO("BankAccType [%c] ", pTransferSerial->BankAccType);
		XLOG_INFO("FutureAccType [%c] ", pTransferSerial->FutureAccType);
		XLOG_INFO("IdCardType [%c] ", pTransferSerial->IdCardType);
		XLOG_INFO("AvailabilityFlag [%c] ", pTransferSerial->AvailabilityFlag);
		XLOG_INFO("TradeAmount [%.8lf] ", pTransferSerial->TradeAmount);
		XLOG_INFO("CustFee [%.8lf] ", pTransferSerial->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pTransferSerial->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTransferSerial>\n");
};

void CTraderSpi::OnRspQryAccountregister(CThostFtdcAccountregisterField *pAccountregister, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryAccountregister> ");
	if (pAccountregister)
	{
		XLOG_INFO("TradeDay [{}] ", pAccountregister->TradeDay);
		XLOG_INFO("BankID [{}] ", pAccountregister->BankID);
		XLOG_INFO("BankBranchID [{}] ", pAccountregister->BankBranchID);
		XLOG_INFO("BankAccount [{}] ", pAccountregister->BankAccount);
		XLOG_INFO("BrokerID [{}] ", pAccountregister->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pAccountregister->BrokerBranchID);
		XLOG_INFO("AccountID [{}] ", pAccountregister->AccountID);
		XLOG_INFO("IdentifiedCardNo [{}] ", pAccountregister->IdentifiedCardNo);
		XLOG_INFO("CustomerName [{}] ", pAccountregister->CustomerName);
		XLOG_INFO("CurrencyID [{}] ", pAccountregister->CurrencyID);
		XLOG_INFO("RegDate [{}] ", pAccountregister->RegDate);
		XLOG_INFO("OutDate [{}] ", pAccountregister->OutDate);
		XLOG_INFO("LongCustomerName [{}] ", pAccountregister->LongCustomerName);
		XLOG_INFO("TID [{}] ", pAccountregister->TID);
		XLOG_INFO("IdCardType [%c] ", pAccountregister->IdCardType);
		XLOG_INFO("OpenOrDestroy [%c] ", pAccountregister->OpenOrDestroy);
		XLOG_INFO("CustType [%c] ", pAccountregister->CustType);
		XLOG_INFO("BankAccType [%c] ", pAccountregister->BankAccType);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryAccountregister>\n");
};

void CTraderSpi::OnRspError(CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspError> ");
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspError>\n");
};
void CTraderSpi::OnRtnOrder(CThostFtdcOrderField *pOrder)
{
	XLOG_INFO("[{}] <OnRtnOrder> ", time_str);
	if (pOrder)
	{
		XLOG_INFO("RequestID [{}] ", pOrder->RequestID);
		XLOG_INFO("BrokerID [{}] ", pOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pOrder->BusinessUnit);
		XLOG_INFO("OrderLocalID [{}] ", pOrder->OrderLocalID);
		XLOG_INFO("ExchangeID [{}] ", pOrder->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pOrder->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pOrder->reserve2);
		XLOG_INFO("TraderID [{}] ", pOrder->TraderID);
		XLOG_INFO("TradingDay [{}] ", pOrder->TradingDay);
		XLOG_INFO("OrderSysID [{}] ", pOrder->OrderSysID);
		XLOG_INFO("InsertDate [{}] ", pOrder->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pOrder->InsertTime);
		XLOG_INFO("ActiveTime [{}] ", pOrder->ActiveTime);
		XLOG_INFO("SuspendTime [{}] ", pOrder->SuspendTime);
		XLOG_INFO("UpdateTime [{}] ", pOrder->UpdateTime);
		XLOG_INFO("CancelTime [{}] ", pOrder->CancelTime);
		XLOG_INFO("ActiveTraderID [{}] ", pOrder->ActiveTraderID);
		XLOG_INFO("ClearingPartID [{}] ", pOrder->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pOrder->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pOrder->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pOrder->ActiveUserID);
		XLOG_INFO("RelativeOrderSysID [{}] ", pOrder->RelativeOrderSysID);
		XLOG_INFO("BranchID [{}] ", pOrder->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pOrder->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pOrder->reserve3);
		XLOG_INFO("MacAddress [{}] ", pOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOrder->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pOrder->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pOrder->IsAutoSuspend);
		XLOG_INFO("InstallID [{}] ", pOrder->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pOrder->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pOrder->SettlementID);
		XLOG_INFO("VolumeTraded [{}] ", pOrder->VolumeTraded);
		XLOG_INFO("VolumeTotal [{}] ", pOrder->VolumeTotal);
		XLOG_INFO("SequenceNo [{}] ", pOrder->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pOrder->FrontID);
		XLOG_INFO("SessionID [{}] ", pOrder->SessionID);
		XLOG_INFO("UserForceClose [{}] ", pOrder->UserForceClose);
		XLOG_INFO("BrokerOrderSeq [{}] ", pOrder->BrokerOrderSeq);
		XLOG_INFO("ZCETotalTradedVolume [{}] ", pOrder->ZCETotalTradedVolume);
		XLOG_INFO("IsSwapOrder [{}] ", pOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pOrder->ForceCloseReason);
		XLOG_INFO("OrderSubmitStatus [%c] ", pOrder->OrderSubmitStatus);
		XLOG_INFO("OrderSource [%c] ", pOrder->OrderSource);
		XLOG_INFO("OrderStatus [%c] ", pOrder->OrderStatus);
		XLOG_INFO("OrderType [%c] ", pOrder->OrderType);
		XLOG_INFO("LimitPrice [%.8lf] ", pOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pOrder->StopPrice);
	}
	XLOG_INFO("</OnRtnOrder>\n");

	if (pOrder->OrderStatus == THOST_FTDC_OST_NoTradeQueueing || pOrder->OrderStatus == THOST_FTDC_OST_AllTraded)
	{
		auto it = strategys.find(pOrder->RequestID);
		if (it != strategys.end())
		{
			Strategy strategy = it->second;
			auto strategy_id = atoi(pOrder->OrderSysID);
			strcpy(strategy.orderSysID, pOrder->OrderSysID);
			strategys.erase(pOrder->RequestID);
			strategys.insert(std::make_pair(strategy_id, strategy));
		}
	}
};

void CTraderSpi::OnRtnTrade(CThostFtdcTradeField *pTrade)
{
	XLOG_INFO("[{}] <OnRtnTrade> ", time_str);
	if (pTrade)
	{
		XLOG_INFO("OnRtnTrade, BrokerID [{}] ", pTrade->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pTrade->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pTrade->reserve1);
		XLOG_INFO("OrderRef [{}] ", pTrade->OrderRef);
		XLOG_INFO("UserID [{}] ", pTrade->UserID);
		XLOG_INFO("ExchangeID [{}] ", pTrade->ExchangeID);
		XLOG_INFO("TradeID [{}] ", pTrade->TradeID);
		XLOG_INFO("OrderSysID [{}] ", pTrade->OrderSysID);
		XLOG_INFO("ParticipantID [{}] ", pTrade->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pTrade->ClientID);
		XLOG_INFO("reserve2 [{}] ", pTrade->reserve2);
		XLOG_INFO("TradeDate [{}] ", pTrade->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pTrade->TradeTime);
		XLOG_INFO("TraderID [{}] ", pTrade->TraderID);
		XLOG_INFO("OrderLocalID [{}] ", pTrade->OrderLocalID);
		XLOG_INFO("ClearingPartID [{}] ", pTrade->ClearingPartID);
		XLOG_INFO("BusinessUnit [{}] ", pTrade->BusinessUnit);
		XLOG_INFO("TradingDay [{}] ", pTrade->TradingDay);
		XLOG_INFO("InvestUnitID [{}] ", pTrade->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pTrade->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pTrade->ExchangeInstID);
		XLOG_INFO("Volume [{}] ", pTrade->Volume);
		XLOG_INFO("SequenceNo [{}] ", pTrade->SequenceNo);
		XLOG_INFO("SettlementID [{}] ", pTrade->SettlementID);
		XLOG_INFO("BrokerOrderSeq [{}] ", pTrade->BrokerOrderSeq);
		XLOG_INFO("Direction [%c] ", pTrade->Direction);
		XLOG_INFO("TradingRole [%c] ", pTrade->TradingRole);
		XLOG_INFO("OffsetFlag [%c] ", pTrade->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pTrade->HedgeFlag);
		XLOG_INFO("TradeType [%c] ", pTrade->TradeType);
		XLOG_INFO("PriceSource [%c] ", pTrade->PriceSource);
		XLOG_INFO("TradeSource [%c] ", pTrade->TradeSource);
		XLOG_INFO("Price [%.8lf] ", pTrade->Price);
	}
	XLOG_INFO("</OnRtnTrade>\n");
	auto strategy_id = atoi(pTrade->OrderSysID);
	auto it = strategys.find(strategy_id);
	if (it != strategys.end())
	{
		cout << "success trade " << endl;
		Strategy strategy = it->second;
		auto new_strategy_id = nRequestID++;
		if (strategy.isSell)
		{
			strategy.price = strategy.price - strategy.step;
			cout << "new price" << strategy.price << endl;
			cout << "new step" << strategy.step << endl;
			strategy.isSell = false;
			this->ReqOrderInsert_Ordinary(THOST_FTDC_D_Buy, THOST_FTDC_OF_Open, strategy.price, new_strategy_id);
		}
		else
		{
			strategy.price = strategy.price + strategy.step;
			cout << "new price" << strategy.price << endl;
			cout << "new step" << strategy.step << endl;			
			strategy.isSell = true;
			this->ReqOrderInsert_Ordinary(THOST_FTDC_D_Sell, THOST_FTDC_OF_CloseToday, strategy.price, new_strategy_id);
		}
		strategys.erase(strategy_id);
		strategys.insert(std::make_pair(new_strategy_id, strategy));
	}
};
void CTraderSpi::OnErrRtnOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("[{}] <OnErrRtnOrderInsert> ", time_str);
	if (pInputOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pInputOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pInputOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pInputOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pInputOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pInputOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pInputOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pInputOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pInputOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pInputOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pInputOrder->RequestID);
		XLOG_INFO("UserForceClose [{}] ", pInputOrder->UserForceClose);
		XLOG_INFO("IsSwapOrder [{}] ", pInputOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pInputOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pInputOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pInputOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pInputOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pInputOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pInputOrder->ForceCloseReason);
		XLOG_INFO("LimitPrice [%.8lf] ", pInputOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pInputOrder->StopPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnOrderInsert>\n");
};
void CTraderSpi::OnErrRtnOrderAction(CThostFtdcOrderActionField *pOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("[{}] <OnErrRtnOrderAction> ", time_str);
	if (pOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}] ", pOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}] ", pOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}] ", pOrderAction->OrderSysID);
		XLOG_INFO("ActionDate [{}] ", pOrderAction->ActionDate);
		XLOG_INFO("ActionTime [{}] ", pOrderAction->ActionTime);
		XLOG_INFO("TraderID [{}] ", pOrderAction->TraderID);
		XLOG_INFO("OrderLocalID [{}] ", pOrderAction->OrderLocalID);
		XLOG_INFO("ActionLocalID [{}] ", pOrderAction->ActionLocalID);
		XLOG_INFO("ParticipantID [{}] ", pOrderAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOrderAction->ClientID);
		XLOG_INFO("BusinessUnit [{}] ", pOrderAction->BusinessUnit);
		XLOG_INFO("UserID [{}] ", pOrderAction->UserID);
		XLOG_INFO("StatusMsg [{}] ", pOrderAction->StatusMsg);
		XLOG_INFO("reserve1 [{}] ", pOrderAction->reserve1);
		XLOG_INFO("BranchID [{}] ", pOrderAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}] ", pOrderAction->VolumeChange);
		XLOG_INFO("InstallID [{}] ", pOrderAction->InstallID);
		XLOG_INFO("ActionFlag [%c] ", pOrderAction->ActionFlag);
		XLOG_INFO("OrderActionStatus [%c] ", pOrderAction->OrderActionStatus);
		XLOG_INFO("LimitPrice [%.8lf] ", pOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnOrderAction>\n");
};
void CTraderSpi::OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField *pInstrumentStatus)
{
	XLOG_INFO("[{}] <OnRtnInstrumentStatus> ", time_str);
	if (pInstrumentStatus)
	{
		XLOG_INFO("ExchangeID [{}] ", pInstrumentStatus->ExchangeID);
		XLOG_INFO("reserve1 [{}] ", pInstrumentStatus->reserve1);
		XLOG_INFO("SettlementGroupID [{}] ", pInstrumentStatus->SettlementGroupID);
		XLOG_INFO("reserve2 [{}] ", pInstrumentStatus->reserve2);
		XLOG_INFO("EnterTime [{}] ", pInstrumentStatus->EnterTime);
		XLOG_INFO("ExchangeInstID [{}] ", pInstrumentStatus->ExchangeInstID);
		XLOG_INFO("InstrumentID [{}] ", pInstrumentStatus->InstrumentID);
		XLOG_INFO("TradingSegmentSN [{}] ", pInstrumentStatus->TradingSegmentSN);
		XLOG_INFO("InstrumentStatus [%c] ", pInstrumentStatus->InstrumentStatus);
		XLOG_INFO("EnterReason [%c] ", pInstrumentStatus->EnterReason);
	}
	XLOG_INFO("</OnRtnInstrumentStatus>\n");
};
void CTraderSpi::OnRtnBulletin(CThostFtdcBulletinField *pBulletin)
{
	XLOG_INFO("<OnRtnBulletin> ");
	if (pBulletin)
	{
		XLOG_INFO("ExchangeID [{}] ", pBulletin->ExchangeID);
		XLOG_INFO("TradingDay [{}] ", pBulletin->TradingDay);
		XLOG_INFO("NewsType [{}] ", pBulletin->NewsType);
		XLOG_INFO("SendTime [{}] ", pBulletin->SendTime);
		XLOG_INFO("Abstract [{}] ", pBulletin->Abstract);
		XLOG_INFO("ComeFrom [{}] ", pBulletin->ComeFrom);
		XLOG_INFO("Content [{}] ", pBulletin->Content);
		XLOG_INFO("URLLink [{}] ", pBulletin->URLLink);
		XLOG_INFO("MarketID [{}] ", pBulletin->MarketID);
		XLOG_INFO("BulletinID [{}] ", pBulletin->BulletinID);
		XLOG_INFO("SequenceNo [{}] ", pBulletin->SequenceNo);
		XLOG_INFO("NewsUrgency [%c] ", pBulletin->NewsUrgency);
	}
	XLOG_INFO("</OnRtnBulletin>\n");
};
void CTraderSpi::OnRtnTradingNotice(CThostFtdcTradingNoticeInfoField *pTradingNoticeInfo)
{
	XLOG_INFO("<OnRtnTradingNotice> ");
	if (pTradingNoticeInfo)
	{
		XLOG_INFO("BrokerID [{}] ", pTradingNoticeInfo->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pTradingNoticeInfo->InvestorID);
		XLOG_INFO("SendTime [{}] ", pTradingNoticeInfo->SendTime);
		XLOG_INFO("FieldContent [{}] ", pTradingNoticeInfo->FieldContent);
		XLOG_INFO("InvestUnitID [{}] ", pTradingNoticeInfo->InvestUnitID);
		XLOG_INFO("SequenceNo [{}] ", pTradingNoticeInfo->SequenceNo);
		XLOG_INFO("SequenceSeries [{}] ", pTradingNoticeInfo->SequenceSeries);
	}
	XLOG_INFO("</OnRtnTradingNotice>\n");
};
void CTraderSpi::OnRtnErrorConditionalOrder(CThostFtdcErrorConditionalOrderField *pErrorConditionalOrder)
{
	XLOG_INFO("<OnRtnErrorConditionalOrder> ");
	if (pErrorConditionalOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pErrorConditionalOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pErrorConditionalOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pErrorConditionalOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pErrorConditionalOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pErrorConditionalOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pErrorConditionalOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pErrorConditionalOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pErrorConditionalOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pErrorConditionalOrder->BusinessUnit);
		XLOG_INFO("OrderLocalID [{}] ", pErrorConditionalOrder->OrderLocalID);
		XLOG_INFO("ExchangeID [{}] ", pErrorConditionalOrder->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pErrorConditionalOrder->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pErrorConditionalOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pErrorConditionalOrder->reserve2);
		XLOG_INFO("TraderID [{}] ", pErrorConditionalOrder->TraderID);
		XLOG_INFO("TradingDay [{}] ", pErrorConditionalOrder->TradingDay);
		XLOG_INFO("OrderSysID [{}] ", pErrorConditionalOrder->OrderSysID);
		XLOG_INFO("InsertDate [{}] ", pErrorConditionalOrder->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pErrorConditionalOrder->InsertTime);
		XLOG_INFO("ActiveTime [{}] ", pErrorConditionalOrder->ActiveTime);
		XLOG_INFO("SuspendTime [{}] ", pErrorConditionalOrder->SuspendTime);
		XLOG_INFO("UpdateTime [{}] ", pErrorConditionalOrder->UpdateTime);
		XLOG_INFO("CancelTime [{}] ", pErrorConditionalOrder->CancelTime);
		XLOG_INFO("ActiveTraderID [{}] ", pErrorConditionalOrder->ActiveTraderID);
		XLOG_INFO("ClearingPartID [{}] ", pErrorConditionalOrder->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pErrorConditionalOrder->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pErrorConditionalOrder->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pErrorConditionalOrder->ActiveUserID);
		XLOG_INFO("RelativeOrderSysID [{}] ", pErrorConditionalOrder->RelativeOrderSysID);
		XLOG_INFO("ErrorMsg [{}] ", pErrorConditionalOrder->ErrorMsg);
		XLOG_INFO("BranchID [{}] ", pErrorConditionalOrder->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pErrorConditionalOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pErrorConditionalOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pErrorConditionalOrder->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pErrorConditionalOrder->reserve3);
		XLOG_INFO("MacAddress [{}] ", pErrorConditionalOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pErrorConditionalOrder->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pErrorConditionalOrder->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pErrorConditionalOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pErrorConditionalOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pErrorConditionalOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pErrorConditionalOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pErrorConditionalOrder->RequestID);
		XLOG_INFO("InstallID [{}] ", pErrorConditionalOrder->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pErrorConditionalOrder->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pErrorConditionalOrder->SettlementID);
		XLOG_INFO("VolumeTraded [{}] ", pErrorConditionalOrder->VolumeTraded);
		XLOG_INFO("VolumeTotal [{}] ", pErrorConditionalOrder->VolumeTotal);
		XLOG_INFO("SequenceNo [{}] ", pErrorConditionalOrder->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pErrorConditionalOrder->FrontID);
		XLOG_INFO("SessionID [{}] ", pErrorConditionalOrder->SessionID);
		XLOG_INFO("UserForceClose [{}] ", pErrorConditionalOrder->UserForceClose);
		XLOG_INFO("BrokerOrderSeq [{}] ", pErrorConditionalOrder->BrokerOrderSeq);
		XLOG_INFO("ZCETotalTradedVolume [{}] ", pErrorConditionalOrder->ZCETotalTradedVolume);
		XLOG_INFO("ErrorID [{}] ", pErrorConditionalOrder->ErrorID);
		XLOG_INFO("IsSwapOrder [{}] ", pErrorConditionalOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pErrorConditionalOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pErrorConditionalOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pErrorConditionalOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pErrorConditionalOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pErrorConditionalOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pErrorConditionalOrder->ForceCloseReason);
		XLOG_INFO("OrderSubmitStatus [%c] ", pErrorConditionalOrder->OrderSubmitStatus);
		XLOG_INFO("OrderSource [%c] ", pErrorConditionalOrder->OrderSource);
		XLOG_INFO("OrderStatus [%c] ", pErrorConditionalOrder->OrderStatus);
		XLOG_INFO("OrderType [%c] ", pErrorConditionalOrder->OrderType);
		XLOG_INFO("LimitPrice [%.8lf] ", pErrorConditionalOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pErrorConditionalOrder->StopPrice);
	}
	XLOG_INFO("</OnRtnErrorConditionalOrder>\n");
};
void CTraderSpi::OnRtnExecOrder(CThostFtdcExecOrderField *pExecOrder)
{
	XLOG_INFO("<OnRtnExecOrder> ");
	if (pExecOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pExecOrder->reserve1);
		XLOG_INFO("ExecOrderRef [{}] ", pExecOrder->ExecOrderRef);
		XLOG_INFO("UserID [{}] ", pExecOrder->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pExecOrder->BusinessUnit);
		XLOG_INFO("ExecOrderLocalID [{}] ", pExecOrder->ExecOrderLocalID);
		XLOG_INFO("ExchangeID [{}] ", pExecOrder->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pExecOrder->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pExecOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pExecOrder->reserve2);
		XLOG_INFO("TraderID [{}] ", pExecOrder->TraderID);
		XLOG_INFO("TradingDay [{}] ", pExecOrder->TradingDay);
		XLOG_INFO("ExecOrderSysID [{}] ", pExecOrder->ExecOrderSysID);
		XLOG_INFO("InsertDate [{}] ", pExecOrder->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pExecOrder->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pExecOrder->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pExecOrder->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pExecOrder->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pExecOrder->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pExecOrder->ActiveUserID);
		XLOG_INFO("BranchID [{}] ", pExecOrder->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pExecOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pExecOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pExecOrder->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pExecOrder->reserve3);
		XLOG_INFO("MacAddress [{}] ", pExecOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pExecOrder->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pExecOrder->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pExecOrder->IPAddress);
		XLOG_INFO("Volume [{}] ", pExecOrder->Volume);
		XLOG_INFO("RequestID [{}] ", pExecOrder->RequestID);
		XLOG_INFO("InstallID [{}] ", pExecOrder->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pExecOrder->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pExecOrder->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pExecOrder->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pExecOrder->FrontID);
		XLOG_INFO("SessionID [{}] ", pExecOrder->SessionID);
		XLOG_INFO("BrokerExecOrderSeq [{}] ", pExecOrder->BrokerExecOrderSeq);
		XLOG_INFO("OffsetFlag [%c] ", pExecOrder->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pExecOrder->HedgeFlag);
		XLOG_INFO("ActionType [%c] ", pExecOrder->ActionType);
		XLOG_INFO("PosiDirection [%c] ", pExecOrder->PosiDirection);
		XLOG_INFO("ReservePositionFlag [%c] ", pExecOrder->ReservePositionFlag);
		XLOG_INFO("CloseFlag [%c] ", pExecOrder->CloseFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pExecOrder->OrderSubmitStatus);
		XLOG_INFO("ExecResult [%c] ", pExecOrder->ExecResult);
	}
	XLOG_INFO("</OnRtnExecOrder>\n");
};
void CTraderSpi::OnErrRtnExecOrderInsert(CThostFtdcInputExecOrderField *pInputExecOrder, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnExecOrderInsert> ");
	if (pInputExecOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pInputExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputExecOrder->reserve1);
		XLOG_INFO("ExecOrderRef [{}] ", pInputExecOrder->ExecOrderRef);
		XLOG_INFO("UserID [{}] ", pInputExecOrder->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputExecOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputExecOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputExecOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputExecOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputExecOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputExecOrder->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputExecOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputExecOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputExecOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputExecOrder->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputExecOrder->Volume);
		XLOG_INFO("RequestID [{}] ", pInputExecOrder->RequestID);
		XLOG_INFO("OffsetFlag [%c] ", pInputExecOrder->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c] ", pInputExecOrder->HedgeFlag);
		XLOG_INFO("ActionType [%c] ", pInputExecOrder->ActionType);
		XLOG_INFO("PosiDirection [%c] ", pInputExecOrder->PosiDirection);
		XLOG_INFO("ReservePositionFlag [%c] ", pInputExecOrder->ReservePositionFlag);
		XLOG_INFO("CloseFlag [%c] ", pInputExecOrder->CloseFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnExecOrderInsert>\n");
};
void CTraderSpi::OnErrRtnExecOrderAction(CThostFtdcExecOrderActionField *pExecOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnExecOrderAction> ");
	if (pExecOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pExecOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pExecOrderAction->InvestorID);
		XLOG_INFO("ExecOrderRef [{}] ", pExecOrderAction->ExecOrderRef);
		XLOG_INFO("ExchangeID [{}] ", pExecOrderAction->ExchangeID);
		XLOG_INFO("ExecOrderSysID [{}] ", pExecOrderAction->ExecOrderSysID);
		XLOG_INFO("ActionDate [{}] ", pExecOrderAction->ActionDate);
		XLOG_INFO("ActionTime [{}] ", pExecOrderAction->ActionTime);
		XLOG_INFO("TraderID [{}] ", pExecOrderAction->TraderID);
		XLOG_INFO("ExecOrderLocalID [{}] ", pExecOrderAction->ExecOrderLocalID);
		XLOG_INFO("ActionLocalID [{}] ", pExecOrderAction->ActionLocalID);
		XLOG_INFO("ParticipantID [{}] ", pExecOrderAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pExecOrderAction->ClientID);
		XLOG_INFO("BusinessUnit [{}] ", pExecOrderAction->BusinessUnit);
		XLOG_INFO("UserID [{}] ", pExecOrderAction->UserID);
		XLOG_INFO("StatusMsg [{}] ", pExecOrderAction->StatusMsg);
		XLOG_INFO("reserve1 [{}] ", pExecOrderAction->reserve1);
		XLOG_INFO("BranchID [{}] ", pExecOrderAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pExecOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pExecOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pExecOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pExecOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pExecOrderAction->IPAddress);
		XLOG_INFO("ExecOrderActionRef [{}] ", pExecOrderAction->ExecOrderActionRef);
		XLOG_INFO("RequestID [{}] ", pExecOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pExecOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pExecOrderAction->SessionID);
		XLOG_INFO("InstallID [{}] ", pExecOrderAction->InstallID);
		XLOG_INFO("ActionFlag [%c] ", pExecOrderAction->ActionFlag);
		XLOG_INFO("OrderActionStatus [%c] ", pExecOrderAction->OrderActionStatus);
		XLOG_INFO("ActionType [%c] ", pExecOrderAction->ActionType);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnExecOrderAction>\n");
};
void CTraderSpi::OnErrRtnForQuoteInsert(CThostFtdcInputForQuoteField *pInputForQuote, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnForQuoteInsert> ");
	if (pInputForQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pInputForQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputForQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputForQuote->reserve1);
		XLOG_INFO("ForQuoteRef [{}] ", pInputForQuote->ForQuoteRef);
		XLOG_INFO("UserID [{}] ", pInputForQuote->UserID);
		XLOG_INFO("ExchangeID [{}] ", pInputForQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputForQuote->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pInputForQuote->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputForQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputForQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputForQuote->IPAddress);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnForQuoteInsert>\n");
};
void CTraderSpi::OnRtnQuote(CThostFtdcQuoteField *pQuote)
{
	XLOG_INFO("<OnRtnQuote> ");
	if (pQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pQuote->reserve1);
		XLOG_INFO("QuoteRef [{}] ", pQuote->QuoteRef);
		XLOG_INFO("UserID [{}] ", pQuote->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pQuote->BusinessUnit);
		XLOG_INFO("QuoteLocalID [{}] ", pQuote->QuoteLocalID);
		XLOG_INFO("ExchangeID [{}] ", pQuote->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pQuote->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pQuote->ClientID);
		XLOG_INFO("reserve2 [{}] ", pQuote->reserve2);
		XLOG_INFO("TraderID [{}] ", pQuote->TraderID);
		XLOG_INFO("TradingDay [{}] ", pQuote->TradingDay);
		XLOG_INFO("QuoteSysID [{}] ", pQuote->QuoteSysID);
		XLOG_INFO("InsertDate [{}] ", pQuote->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pQuote->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pQuote->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pQuote->ClearingPartID);
		XLOG_INFO("AskOrderSysID [{}] ", pQuote->AskOrderSysID);
		XLOG_INFO("BidOrderSysID [{}] ", pQuote->BidOrderSysID);
		XLOG_INFO("UserProductInfo [{}] ", pQuote->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pQuote->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pQuote->ActiveUserID);
		XLOG_INFO("AskOrderRef [{}] ", pQuote->AskOrderRef);
		XLOG_INFO("BidOrderRef [{}] ", pQuote->BidOrderRef);
		XLOG_INFO("ForQuoteSysID [{}] ", pQuote->ForQuoteSysID);
		XLOG_INFO("BranchID [{}] ", pQuote->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pQuote->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pQuote->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pQuote->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pQuote->reserve3);
		XLOG_INFO("MacAddress [{}] ", pQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pQuote->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pQuote->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pQuote->IPAddress);
		XLOG_INFO("ReplaceSysID [{}] ", pQuote->ReplaceSysID);
		XLOG_INFO("AskVolume [{}] ", pQuote->AskVolume);
		XLOG_INFO("BidVolume [{}] ", pQuote->BidVolume);
		XLOG_INFO("RequestID [{}] ", pQuote->RequestID);
		XLOG_INFO("InstallID [{}] ", pQuote->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pQuote->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pQuote->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pQuote->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pQuote->FrontID);
		XLOG_INFO("SessionID [{}] ", pQuote->SessionID);
		XLOG_INFO("BrokerQuoteSeq [{}] ", pQuote->BrokerQuoteSeq);
		XLOG_INFO("AskOffsetFlag [%c] ", pQuote->AskOffsetFlag);
		XLOG_INFO("BidOffsetFlag [%c] ", pQuote->BidOffsetFlag);
		XLOG_INFO("AskHedgeFlag [%c] ", pQuote->AskHedgeFlag);
		XLOG_INFO("BidHedgeFlag [%c] ", pQuote->BidHedgeFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pQuote->OrderSubmitStatus);
		XLOG_INFO("QuoteStatus [%c] ", pQuote->QuoteStatus);
		XLOG_INFO("AskPrice [%.8lf] ", pQuote->AskPrice);
		XLOG_INFO("BidPrice [%.8lf] ", pQuote->BidPrice);
	}
	XLOG_INFO("</OnRtnQuote>\n");
};
void CTraderSpi::OnErrRtnQuoteInsert(CThostFtdcInputQuoteField *pInputQuote, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnQuoteInsert> ");
	if (pInputQuote)
	{
		XLOG_INFO("BrokerID [{}] ", pInputQuote->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputQuote->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputQuote->reserve1);
		XLOG_INFO("QuoteRef [{}] ", pInputQuote->QuoteRef);
		XLOG_INFO("UserID [{}] ", pInputQuote->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputQuote->BusinessUnit);
		XLOG_INFO("AskOrderRef [{}] ", pInputQuote->AskOrderRef);
		XLOG_INFO("BidOrderRef [{}] ", pInputQuote->BidOrderRef);
		XLOG_INFO("ForQuoteSysID [{}] ", pInputQuote->ForQuoteSysID);
		XLOG_INFO("ExchangeID [{}] ", pInputQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputQuote->InvestUnitID);
		XLOG_INFO("ClientID [{}] ", pInputQuote->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputQuote->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputQuote->IPAddress);
		XLOG_INFO("ReplaceSysID [{}] ", pInputQuote->ReplaceSysID);
		XLOG_INFO("AskVolume [{}] ", pInputQuote->AskVolume);
		XLOG_INFO("BidVolume [{}] ", pInputQuote->BidVolume);
		XLOG_INFO("RequestID [{}] ", pInputQuote->RequestID);
		XLOG_INFO("AskOffsetFlag [%c] ", pInputQuote->AskOffsetFlag);
		XLOG_INFO("BidOffsetFlag [%c] ", pInputQuote->BidOffsetFlag);
		XLOG_INFO("AskHedgeFlag [%c] ", pInputQuote->AskHedgeFlag);
		XLOG_INFO("BidHedgeFlag [%c] ", pInputQuote->BidHedgeFlag);
		XLOG_INFO("AskPrice [%.8lf] ", pInputQuote->AskPrice);
		XLOG_INFO("BidPrice [%.8lf] ", pInputQuote->BidPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnQuoteInsert>\n");
};
void CTraderSpi::OnErrRtnQuoteAction(CThostFtdcQuoteActionField *pQuoteAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnQuoteAction> ");
	if (pQuoteAction)
	{
		XLOG_INFO("BrokerID [{}] ", pQuoteAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pQuoteAction->InvestorID);
		XLOG_INFO("QuoteRef [{}] ", pQuoteAction->QuoteRef);
		XLOG_INFO("ExchangeID [{}] ", pQuoteAction->ExchangeID);
		XLOG_INFO("QuoteSysID [{}] ", pQuoteAction->QuoteSysID);
		XLOG_INFO("ActionDate [{}] ", pQuoteAction->ActionDate);
		XLOG_INFO("ActionTime [{}] ", pQuoteAction->ActionTime);
		XLOG_INFO("TraderID [{}] ", pQuoteAction->TraderID);
		XLOG_INFO("QuoteLocalID [{}] ", pQuoteAction->QuoteLocalID);
		XLOG_INFO("ActionLocalID [{}] ", pQuoteAction->ActionLocalID);
		XLOG_INFO("ParticipantID [{}] ", pQuoteAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pQuoteAction->ClientID);
		XLOG_INFO("BusinessUnit [{}] ", pQuoteAction->BusinessUnit);
		XLOG_INFO("UserID [{}] ", pQuoteAction->UserID);
		XLOG_INFO("StatusMsg [{}] ", pQuoteAction->StatusMsg);
		XLOG_INFO("reserve1 [{}] ", pQuoteAction->reserve1);
		XLOG_INFO("BranchID [{}] ", pQuoteAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pQuoteAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pQuoteAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pQuoteAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pQuoteAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pQuoteAction->IPAddress);
		XLOG_INFO("QuoteActionRef [{}] ", pQuoteAction->QuoteActionRef);
		XLOG_INFO("RequestID [{}] ", pQuoteAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pQuoteAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pQuoteAction->SessionID);
		XLOG_INFO("InstallID [{}] ", pQuoteAction->InstallID);
		XLOG_INFO("ActionFlag [%c] ", pQuoteAction->ActionFlag);
		XLOG_INFO("OrderActionStatus [%c] ", pQuoteAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnQuoteAction>\n");
};
void CTraderSpi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField *pForQuoteRsp)
{
	XLOG_INFO("<OnRtnForQuoteRsp> ");
	if (pForQuoteRsp)
	{
		XLOG_INFO("TradingDay [{}] ", pForQuoteRsp->TradingDay);
		XLOG_INFO("reserve1 [{}] ", pForQuoteRsp->reserve1);
		XLOG_INFO("ForQuoteSysID [{}] ", pForQuoteRsp->ForQuoteSysID);
		XLOG_INFO("ForQuoteTime [{}] ", pForQuoteRsp->ForQuoteTime);
		XLOG_INFO("ActionDay [{}] ", pForQuoteRsp->ActionDay);
		XLOG_INFO("ExchangeID [{}] ", pForQuoteRsp->ExchangeID);
		XLOG_INFO("InstrumentID [{}] ", pForQuoteRsp->InstrumentID);
	}
	XLOG_INFO("</OnRtnForQuoteRsp>\n");
};
void CTraderSpi::OnRtnCFMMCTradingAccountToken(CThostFtdcCFMMCTradingAccountTokenField *pCFMMCTradingAccountToken)
{
	XLOG_INFO("<OnRtnCFMMCTradingAccountToken> ");
	if (pCFMMCTradingAccountToken)
	{
		XLOG_INFO("BrokerID [{}] ", pCFMMCTradingAccountToken->BrokerID);
		XLOG_INFO("ParticipantID [{}] ", pCFMMCTradingAccountToken->ParticipantID);
		XLOG_INFO("AccountID [{}] ", pCFMMCTradingAccountToken->AccountID);
		XLOG_INFO("Token [{}] ", pCFMMCTradingAccountToken->Token);
		XLOG_INFO("KeyID [{}] ", pCFMMCTradingAccountToken->KeyID);
	}
	XLOG_INFO("</OnRtnCFMMCTradingAccountToken>\n");
};
void CTraderSpi::OnErrRtnBatchOrderAction(CThostFtdcBatchOrderActionField *pBatchOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnBatchOrderAction> ");
	if (pBatchOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pBatchOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pBatchOrderAction->InvestorID);
		XLOG_INFO("ExchangeID [{}] ", pBatchOrderAction->ExchangeID);
		XLOG_INFO("ActionDate [{}] ", pBatchOrderAction->ActionDate);
		XLOG_INFO("ActionTime [{}] ", pBatchOrderAction->ActionTime);
		XLOG_INFO("TraderID [{}] ", pBatchOrderAction->TraderID);
		XLOG_INFO("ActionLocalID [{}] ", pBatchOrderAction->ActionLocalID);
		XLOG_INFO("ParticipantID [{}] ", pBatchOrderAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pBatchOrderAction->ClientID);
		XLOG_INFO("BusinessUnit [{}] ", pBatchOrderAction->BusinessUnit);
		XLOG_INFO("UserID [{}] ", pBatchOrderAction->UserID);
		XLOG_INFO("StatusMsg [{}] ", pBatchOrderAction->StatusMsg);
		XLOG_INFO("InvestUnitID [{}] ", pBatchOrderAction->InvestUnitID);
		XLOG_INFO("reserve1 [{}] ", pBatchOrderAction->reserve1);
		XLOG_INFO("MacAddress [{}] ", pBatchOrderAction->MacAddress);
		XLOG_INFO("IPAddress [{}] ", pBatchOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pBatchOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pBatchOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pBatchOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pBatchOrderAction->SessionID);
		XLOG_INFO("InstallID [{}] ", pBatchOrderAction->InstallID);
		XLOG_INFO("OrderActionStatus [%c] ", pBatchOrderAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnBatchOrderAction>\n");
};
void CTraderSpi::OnRtnOptionSelfClose(CThostFtdcOptionSelfCloseField *pOptionSelfClose)
{
	XLOG_INFO("<OnRtnOptionSelfClose> ");
	if (pOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}] ", pOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pOptionSelfClose->reserve1);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pOptionSelfClose->OptionSelfCloseRef);
		XLOG_INFO("UserID [{}] ", pOptionSelfClose->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pOptionSelfClose->BusinessUnit);
		XLOG_INFO("OptionSelfCloseLocalID [{}] ", pOptionSelfClose->OptionSelfCloseLocalID);
		XLOG_INFO("ExchangeID [{}] ", pOptionSelfClose->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pOptionSelfClose->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOptionSelfClose->ClientID);
		XLOG_INFO("reserve2 [{}] ", pOptionSelfClose->reserve2);
		XLOG_INFO("TraderID [{}] ", pOptionSelfClose->TraderID);
		XLOG_INFO("TradingDay [{}] ", pOptionSelfClose->TradingDay);
		XLOG_INFO("OptionSelfCloseSysID [{}] ", pOptionSelfClose->OptionSelfCloseSysID);
		XLOG_INFO("InsertDate [{}] ", pOptionSelfClose->InsertDate);
		XLOG_INFO("InsertTime [{}] ", pOptionSelfClose->InsertTime);
		XLOG_INFO("CancelTime [{}] ", pOptionSelfClose->CancelTime);
		XLOG_INFO("ClearingPartID [{}] ", pOptionSelfClose->ClearingPartID);
		XLOG_INFO("UserProductInfo [{}] ", pOptionSelfClose->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pOptionSelfClose->StatusMsg);
		XLOG_INFO("ActiveUserID [{}] ", pOptionSelfClose->ActiveUserID);
		XLOG_INFO("BranchID [{}] ", pOptionSelfClose->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOptionSelfClose->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pOptionSelfClose->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pOptionSelfClose->CurrencyID);
		XLOG_INFO("reserve3 [{}] ", pOptionSelfClose->reserve3);
		XLOG_INFO("MacAddress [{}] ", pOptionSelfClose->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOptionSelfClose->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pOptionSelfClose->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pOptionSelfClose->IPAddress);
		XLOG_INFO("Volume [{}] ", pOptionSelfClose->Volume);
		XLOG_INFO("RequestID [{}] ", pOptionSelfClose->RequestID);
		XLOG_INFO("InstallID [{}] ", pOptionSelfClose->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pOptionSelfClose->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pOptionSelfClose->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pOptionSelfClose->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pOptionSelfClose->FrontID);
		XLOG_INFO("SessionID [{}] ", pOptionSelfClose->SessionID);
		XLOG_INFO("BrokerOptionSelfCloseSeq [{}] ", pOptionSelfClose->BrokerOptionSelfCloseSeq);
		XLOG_INFO("HedgeFlag [%c] ", pOptionSelfClose->HedgeFlag);
		XLOG_INFO("OptSelfCloseFlag [%c] ", pOptionSelfClose->OptSelfCloseFlag);
		XLOG_INFO("OrderSubmitStatus [%c] ", pOptionSelfClose->OrderSubmitStatus);
		XLOG_INFO("ExecResult [%c] ", pOptionSelfClose->ExecResult);
	}
	XLOG_INFO("</OnRtnOptionSelfClose>\n");
};
void CTraderSpi::OnErrRtnOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField *pInputOptionSelfClose, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnOptionSelfCloseInsert> ");
	if (pInputOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}] ", pInputOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputOptionSelfClose->reserve1);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pInputOptionSelfClose->OptionSelfCloseRef);
		XLOG_INFO("UserID [{}] ", pInputOptionSelfClose->UserID);
		XLOG_INFO("BusinessUnit [{}] ", pInputOptionSelfClose->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pInputOptionSelfClose->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pInputOptionSelfClose->InvestUnitID);
		XLOG_INFO("AccountID [{}] ", pInputOptionSelfClose->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pInputOptionSelfClose->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pInputOptionSelfClose->ClientID);
		XLOG_INFO("reserve2 [{}] ", pInputOptionSelfClose->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputOptionSelfClose->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pInputOptionSelfClose->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputOptionSelfClose->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputOptionSelfClose->Volume);
		XLOG_INFO("RequestID [{}] ", pInputOptionSelfClose->RequestID);
		XLOG_INFO("HedgeFlag [%c] ", pInputOptionSelfClose->HedgeFlag);
		XLOG_INFO("OptSelfCloseFlag [%c] ", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnOptionSelfCloseInsert>\n");
};
void CTraderSpi::OnErrRtnOptionSelfCloseAction(CThostFtdcOptionSelfCloseActionField *pOptionSelfCloseAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnOptionSelfCloseAction> ");
	if (pOptionSelfCloseAction)
	{
		XLOG_INFO("BrokerID [{}] ", pOptionSelfCloseAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pOptionSelfCloseAction->InvestorID);
		XLOG_INFO("OptionSelfCloseRef [{}] ", pOptionSelfCloseAction->OptionSelfCloseRef);
		XLOG_INFO("ExchangeID [{}] ", pOptionSelfCloseAction->ExchangeID);
		XLOG_INFO("OptionSelfCloseSysID [{}] ", pOptionSelfCloseAction->OptionSelfCloseSysID);
		XLOG_INFO("ActionDate [{}] ", pOptionSelfCloseAction->ActionDate);
		XLOG_INFO("ActionTime [{}] ", pOptionSelfCloseAction->ActionTime);
		XLOG_INFO("TraderID [{}] ", pOptionSelfCloseAction->TraderID);
		XLOG_INFO("OptionSelfCloseLocalID [{}] ", pOptionSelfCloseAction->OptionSelfCloseLocalID);
		XLOG_INFO("ActionLocalID [{}] ", pOptionSelfCloseAction->ActionLocalID);
		XLOG_INFO("ParticipantID [{}] ", pOptionSelfCloseAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pOptionSelfCloseAction->ClientID);
		XLOG_INFO("BusinessUnit [{}] ", pOptionSelfCloseAction->BusinessUnit);
		XLOG_INFO("UserID [{}] ", pOptionSelfCloseAction->UserID);
		XLOG_INFO("StatusMsg [{}] ", pOptionSelfCloseAction->StatusMsg);
		XLOG_INFO("reserve1 [{}] ", pOptionSelfCloseAction->reserve1);
		XLOG_INFO("BranchID [{}] ", pOptionSelfCloseAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pOptionSelfCloseAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pOptionSelfCloseAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pOptionSelfCloseAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pOptionSelfCloseAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pOptionSelfCloseAction->IPAddress);
		XLOG_INFO("OptionSelfCloseActionRef [{}] ", pOptionSelfCloseAction->OptionSelfCloseActionRef);
		XLOG_INFO("RequestID [{}] ", pOptionSelfCloseAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pOptionSelfCloseAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pOptionSelfCloseAction->SessionID);
		XLOG_INFO("InstallID [{}] ", pOptionSelfCloseAction->InstallID);
		XLOG_INFO("ActionFlag [%c] ", pOptionSelfCloseAction->ActionFlag);
		XLOG_INFO("OrderActionStatus [%c] ", pOptionSelfCloseAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnOptionSelfCloseAction>\n");
};
void CTraderSpi::OnRtnCombAction(CThostFtdcCombActionField *pCombAction)
{
	XLOG_INFO("<OnRtnCombAction> ");
	if (pCombAction)
	{
		XLOG_INFO("BrokerID [{}] ", pCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pCombAction->reserve1);
		XLOG_INFO("CombActionRef [{}] ", pCombAction->CombActionRef);
		XLOG_INFO("UserID [{}] ", pCombAction->UserID);
		XLOG_INFO("ActionLocalID [{}] ", pCombAction->ActionLocalID);
		XLOG_INFO("ExchangeID [{}] ", pCombAction->ExchangeID);
		XLOG_INFO("ParticipantID [{}] ", pCombAction->ParticipantID);
		XLOG_INFO("ClientID [{}] ", pCombAction->ClientID);
		XLOG_INFO("reserve2 [{}] ", pCombAction->reserve2);
		XLOG_INFO("TraderID [{}] ", pCombAction->TraderID);
		XLOG_INFO("TradingDay [{}] ", pCombAction->TradingDay);
		XLOG_INFO("UserProductInfo [{}] ", pCombAction->UserProductInfo);
		XLOG_INFO("StatusMsg [{}] ", pCombAction->StatusMsg);
		XLOG_INFO("reserve3 [{}] ", pCombAction->reserve3);
		XLOG_INFO("MacAddress [{}] ", pCombAction->MacAddress);
		XLOG_INFO("ComTradeID [{}] ", pCombAction->ComTradeID);
		XLOG_INFO("BranchID [{}] ", pCombAction->BranchID);
		XLOG_INFO("InvestUnitID [{}] ", pCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pCombAction->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pCombAction->ExchangeInstID);
		XLOG_INFO("IPAddress [{}] ", pCombAction->IPAddress);
		XLOG_INFO("Volume [{}] ", pCombAction->Volume);
		XLOG_INFO("InstallID [{}] ", pCombAction->InstallID);
		XLOG_INFO("NotifySequence [{}] ", pCombAction->NotifySequence);
		XLOG_INFO("SettlementID [{}] ", pCombAction->SettlementID);
		XLOG_INFO("SequenceNo [{}] ", pCombAction->SequenceNo);
		XLOG_INFO("FrontID [{}] ", pCombAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pCombAction->SessionID);
		XLOG_INFO("Direction [%c] ", pCombAction->Direction);
		XLOG_INFO("CombDirection [%c] ", pCombAction->CombDirection);
		XLOG_INFO("HedgeFlag [%c] ", pCombAction->HedgeFlag);
		XLOG_INFO("ActionStatus [%c] ", pCombAction->ActionStatus);
	}
	XLOG_INFO("</OnRtnCombAction>\n");
};
void CTraderSpi::OnErrRtnCombActionInsert(CThostFtdcInputCombActionField *pInputCombAction, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnCombActionInsert> ");
	if (pInputCombAction)
	{
		XLOG_INFO("BrokerID [{}] ", pInputCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pInputCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pInputCombAction->reserve1);
		XLOG_INFO("CombActionRef [{}] ", pInputCombAction->CombActionRef);
		XLOG_INFO("UserID [{}] ", pInputCombAction->UserID);
		XLOG_INFO("ExchangeID [{}] ", pInputCombAction->ExchangeID);
		XLOG_INFO("reserve2 [{}] ", pInputCombAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pInputCombAction->MacAddress);
		XLOG_INFO("InvestUnitID [{}] ", pInputCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}] ", pInputCombAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pInputCombAction->IPAddress);
		XLOG_INFO("Volume [{}] ", pInputCombAction->Volume);
		XLOG_INFO("FrontID [{}] ", pInputCombAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pInputCombAction->SessionID);
		XLOG_INFO("Direction [%c] ", pInputCombAction->Direction);
		XLOG_INFO("CombDirection [%c] ", pInputCombAction->CombDirection);
		XLOG_INFO("HedgeFlag [%c] ", pInputCombAction->HedgeFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnCombActionInsert>\n");
};
void CTraderSpi::OnRspQryContractBank(CThostFtdcContractBankField *pContractBank, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryContractBank> ");
	if (pContractBank)
	{
		XLOG_INFO("BrokerID [{}] ", pContractBank->BrokerID);
		XLOG_INFO("BankID [{}] ", pContractBank->BankID);
		XLOG_INFO("BankBrchID [{}] ", pContractBank->BankBrchID);
		XLOG_INFO("BankName [{}] ", pContractBank->BankName);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryContractBank>\n");
};

void CTraderSpi::OnRspQryParkedOrder(CThostFtdcParkedOrderField *pParkedOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryParkedOrder> ");
	if (pParkedOrder)
	{
		XLOG_INFO("BrokerID [{}] ", pParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pParkedOrder->InvestorID);
		XLOG_INFO("reserve1 [{}] ", pParkedOrder->reserve1);
		XLOG_INFO("OrderRef [{}] ", pParkedOrder->OrderRef);
		XLOG_INFO("UserID [{}] ", pParkedOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}] ", pParkedOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}] ", pParkedOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}] ", pParkedOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}] ", pParkedOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}] ", pParkedOrder->ExchangeID);
		XLOG_INFO("ParkedOrderID [{}] ", pParkedOrder->ParkedOrderID);
		XLOG_INFO("ErrorMsg [{}] ", pParkedOrder->ErrorMsg);
		XLOG_INFO("AccountID [{}] ", pParkedOrder->AccountID);
		XLOG_INFO("CurrencyID [{}] ", pParkedOrder->CurrencyID);
		XLOG_INFO("ClientID [{}] ", pParkedOrder->ClientID);
		XLOG_INFO("InvestUnitID [{}] ", pParkedOrder->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pParkedOrder->reserve2);
		XLOG_INFO("MacAddress [{}] ", pParkedOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pParkedOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pParkedOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}] ", pParkedOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}] ", pParkedOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}] ", pParkedOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}] ", pParkedOrder->RequestID);
		XLOG_INFO("UserForceClose [{}] ", pParkedOrder->UserForceClose);
		XLOG_INFO("ErrorID [{}] ", pParkedOrder->ErrorID);
		XLOG_INFO("IsSwapOrder [{}] ", pParkedOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c] ", pParkedOrder->OrderPriceType);
		XLOG_INFO("Direction [%c] ", pParkedOrder->Direction);
		XLOG_INFO("TimeCondition [%c] ", pParkedOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c] ", pParkedOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c] ", pParkedOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c] ", pParkedOrder->ForceCloseReason);
		XLOG_INFO("UserType [%c] ", pParkedOrder->UserType);
		XLOG_INFO("Status [%c] ", pParkedOrder->Status);
		XLOG_INFO("LimitPrice [%.8lf] ", pParkedOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf] ", pParkedOrder->StopPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryParkedOrder>\n");
};

void CTraderSpi::OnRspQryParkedOrderAction(CThostFtdcParkedOrderActionField *pParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryParkedOrderAction> ");
	if (pParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}] ", pParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pParkedOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}] ", pParkedOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}] ", pParkedOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}] ", pParkedOrderAction->OrderSysID);
		XLOG_INFO("UserID [{}] ", pParkedOrderAction->UserID);
		XLOG_INFO("reserve1 [{}] ", pParkedOrderAction->reserve1);
		XLOG_INFO("ParkedOrderActionID [{}] ", pParkedOrderAction->ParkedOrderActionID);
		XLOG_INFO("ErrorMsg [{}] ", pParkedOrderAction->ErrorMsg);
		XLOG_INFO("InvestUnitID [{}] ", pParkedOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}] ", pParkedOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}] ", pParkedOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}] ", pParkedOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}] ", pParkedOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}] ", pParkedOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}] ", pParkedOrderAction->RequestID);
		XLOG_INFO("FrontID [{}] ", pParkedOrderAction->FrontID);
		XLOG_INFO("SessionID [{}] ", pParkedOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}] ", pParkedOrderAction->VolumeChange);
		XLOG_INFO("ErrorID [{}] ", pParkedOrderAction->ErrorID);
		XLOG_INFO("ActionFlag [%c] ", pParkedOrderAction->ActionFlag);
		XLOG_INFO("UserType [%c] ", pParkedOrderAction->UserType);
		XLOG_INFO("Status [%c] ", pParkedOrderAction->Status);
		XLOG_INFO("LimitPrice [%.8lf] ", pParkedOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryParkedOrderAction>\n");
};

void CTraderSpi::OnRspQryTradingNotice(CThostFtdcTradingNoticeField *pTradingNotice, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryTradingNotice> ");
	if (pTradingNotice)
	{
		XLOG_INFO("BrokerID [{}] ", pTradingNotice->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pTradingNotice->InvestorID);
		XLOG_INFO("UserID [{}] ", pTradingNotice->UserID);
		XLOG_INFO("SendTime [{}] ", pTradingNotice->SendTime);
		XLOG_INFO("FieldContent [{}] ", pTradingNotice->FieldContent);
		XLOG_INFO("InvestUnitID [{}] ", pTradingNotice->InvestUnitID);
		XLOG_INFO("SequenceNo [{}] ", pTradingNotice->SequenceNo);
		XLOG_INFO("InvestorRange [%c] ", pTradingNotice->InvestorRange);
		XLOG_INFO("SequenceSeries [{}] ", pTradingNotice->SequenceSeries);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryTradingNotice>\n");
};

void CTraderSpi::OnRspQryBrokerTradingParams(CThostFtdcBrokerTradingParamsField *pBrokerTradingParams, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryBrokerTradingParams> ");
	if (pBrokerTradingParams)
	{
		XLOG_INFO("BrokerID [{}] ", pBrokerTradingParams->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pBrokerTradingParams->InvestorID);
		XLOG_INFO("CurrencyID [{}] ", pBrokerTradingParams->CurrencyID);
		XLOG_INFO("AccountID [{}] ", pBrokerTradingParams->AccountID);
		XLOG_INFO("MarginPriceType [%c] ", pBrokerTradingParams->MarginPriceType);
		XLOG_INFO("Algorithm [%c] ", pBrokerTradingParams->Algorithm);
		XLOG_INFO("AvailIncludeCloseProfit [%c] ", pBrokerTradingParams->AvailIncludeCloseProfit);
		XLOG_INFO("OptionRoyaltyPriceType [%c] ", pBrokerTradingParams->OptionRoyaltyPriceType);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryBrokerTradingParams>\n");
};

void CTraderSpi::OnRspQryBrokerTradingAlgos(CThostFtdcBrokerTradingAlgosField *pBrokerTradingAlgos, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryBrokerTradingAlgos> ");
	if (pBrokerTradingAlgos)
	{
		XLOG_INFO("BrokerID [{}] ", pBrokerTradingAlgos->BrokerID);
		XLOG_INFO("ExchangeID [{}] ", pBrokerTradingAlgos->ExchangeID);
		XLOG_INFO("reserve1 [{}] ", pBrokerTradingAlgos->reserve1);
		XLOG_INFO("InstrumentID [{}] ", pBrokerTradingAlgos->InstrumentID);
		XLOG_INFO("HandlePositionAlgoID [%c] ", pBrokerTradingAlgos->HandlePositionAlgoID);
		XLOG_INFO("FindMarginRateAlgoID [%c] ", pBrokerTradingAlgos->FindMarginRateAlgoID);
		XLOG_INFO("HandleTradingAccountAlgoID [%c] ", pBrokerTradingAlgos->HandleTradingAccountAlgoID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryBrokerTradingAlgos>\n");
};

void CTraderSpi::OnRspQueryCFMMCTradingAccountToken(CThostFtdcQueryCFMMCTradingAccountTokenField *pQueryCFMMCTradingAccountToken, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQueryCFMMCTradingAccountToken> ");
	if (pQueryCFMMCTradingAccountToken)
	{
		XLOG_INFO("BrokerID [{}] ", pQueryCFMMCTradingAccountToken->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pQueryCFMMCTradingAccountToken->InvestorID);
		XLOG_INFO("InvestUnitID [{}] ", pQueryCFMMCTradingAccountToken->InvestUnitID);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQueryCFMMCTradingAccountToken>\n");
};

void CTraderSpi::OnRtnFromBankToFutureByBank(CThostFtdcRspTransferField *pRspTransfer)
{
	XLOG_INFO("<OnRtnFromBankToFutureByBank> ");
	if (pRspTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pRspTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pRspTransfer->Password);
		XLOG_INFO("UserID [{}] ", pRspTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspTransfer->Message);
		XLOG_INFO("Digest [{}] ", pRspTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspTransfer->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspTransfer->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pRspTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pRspTransfer->TID);
		XLOG_INFO("ErrorID [{}] ", pRspTransfer->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pRspTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	XLOG_INFO("</OnRtnFromBankToFutureByBank>\n");
};
void CTraderSpi::OnRtnFromFutureToBankByBank(CThostFtdcRspTransferField *pRspTransfer)
{
	XLOG_INFO("<OnRtnFromFutureToBankByBank> ");
	if (pRspTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pRspTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pRspTransfer->Password);
		XLOG_INFO("UserID [{}] ", pRspTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspTransfer->Message);
		XLOG_INFO("Digest [{}] ", pRspTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspTransfer->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspTransfer->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pRspTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pRspTransfer->TID);
		XLOG_INFO("ErrorID [{}] ", pRspTransfer->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pRspTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	XLOG_INFO("</OnRtnFromFutureToBankByBank>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByBank(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromBankToFutureByBank> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromBankToFutureByBank>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByBank(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromFutureToBankByBank> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromFutureToBankByBank>\n");
};
void CTraderSpi::OnRtnFromBankToFutureByFuture(CThostFtdcRspTransferField *pRspTransfer)
{
	XLOG_INFO("<OnRtnFromBankToFutureByFuture> ");
	if (pRspTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pRspTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pRspTransfer->Password);
		XLOG_INFO("UserID [{}] ", pRspTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspTransfer->Message);
		XLOG_INFO("Digest [{}] ", pRspTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspTransfer->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspTransfer->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pRspTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pRspTransfer->TID);
		XLOG_INFO("ErrorID [{}] ", pRspTransfer->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pRspTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	XLOG_INFO("</OnRtnFromBankToFutureByFuture>\n");
};
void CTraderSpi::OnRtnFromFutureToBankByFuture(CThostFtdcRspTransferField *pRspTransfer)
{
	XLOG_INFO("<OnRtnFromFutureToBankByFuture> ");
	if (pRspTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pRspTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pRspTransfer->Password);
		XLOG_INFO("UserID [{}] ", pRspTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspTransfer->Message);
		XLOG_INFO("Digest [{}] ", pRspTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspTransfer->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspTransfer->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pRspTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pRspTransfer->TID);
		XLOG_INFO("ErrorID [{}] ", pRspTransfer->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pRspTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	XLOG_INFO("</OnRtnFromFutureToBankByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByFutureManual(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromBankToFutureByFutureManual> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromBankToFutureByFutureManual>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByFutureManual(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromFutureToBankByFutureManual> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromFutureToBankByFutureManual>\n");
};
void CTraderSpi::OnRtnQueryBankBalanceByFuture(CThostFtdcNotifyQueryAccountField *pNotifyQueryAccount)
{
	XLOG_INFO("<OnRtnQueryBankBalanceByFuture> ");
	if (pNotifyQueryAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pNotifyQueryAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pNotifyQueryAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pNotifyQueryAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pNotifyQueryAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pNotifyQueryAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pNotifyQueryAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pNotifyQueryAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pNotifyQueryAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pNotifyQueryAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pNotifyQueryAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pNotifyQueryAccount->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pNotifyQueryAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pNotifyQueryAccount->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pNotifyQueryAccount->AccountID);
		XLOG_INFO("Password [{}] ", pNotifyQueryAccount->Password);
		XLOG_INFO("UserID [{}] ", pNotifyQueryAccount->UserID);
		XLOG_INFO("CurrencyID [{}] ", pNotifyQueryAccount->CurrencyID);
		XLOG_INFO("Digest [{}] ", pNotifyQueryAccount->Digest);
		XLOG_INFO("DeviceID [{}] ", pNotifyQueryAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pNotifyQueryAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pNotifyQueryAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pNotifyQueryAccount->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pNotifyQueryAccount->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pNotifyQueryAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pNotifyQueryAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pNotifyQueryAccount->SessionID);
		XLOG_INFO("FutureSerial [{}] ", pNotifyQueryAccount->FutureSerial);
		XLOG_INFO("InstallID [{}] ", pNotifyQueryAccount->InstallID);
		XLOG_INFO("RequestID [{}] ", pNotifyQueryAccount->RequestID);
		XLOG_INFO("TID [{}] ", pNotifyQueryAccount->TID);
		XLOG_INFO("ErrorID [{}] ", pNotifyQueryAccount->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pNotifyQueryAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pNotifyQueryAccount->IdCardType);
		XLOG_INFO("CustType [%c] ", pNotifyQueryAccount->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pNotifyQueryAccount->VerifyCertNoFlag);
		XLOG_INFO("BankAccType [%c] ", pNotifyQueryAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pNotifyQueryAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pNotifyQueryAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pNotifyQueryAccount->SecuPwdFlag);
		XLOG_INFO("BankUseAmount [%.8lf] ", pNotifyQueryAccount->BankUseAmount);
		XLOG_INFO("BankFetchAmount [%.8lf] ", pNotifyQueryAccount->BankFetchAmount);
	}
	XLOG_INFO("</OnRtnQueryBankBalanceByFuture>\n");
};
void CTraderSpi::OnErrRtnBankToFutureByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnBankToFutureByFuture> ");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pReqTransfer->Password);
		XLOG_INFO("UserID [{}] ", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqTransfer->Message);
		XLOG_INFO("Digest [{}] ", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c] ", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnBankToFutureByFuture>\n");
};
void CTraderSpi::OnErrRtnFutureToBankByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnFutureToBankByFuture> ");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pReqTransfer->Password);
		XLOG_INFO("UserID [{}] ", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqTransfer->Message);
		XLOG_INFO("Digest [{}] ", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c] ", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnFutureToBankByFuture>\n");
};
void CTraderSpi::OnErrRtnRepealBankToFutureByFutureManual(CThostFtdcReqRepealField *pReqRepeal, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnRepealBankToFutureByFutureManual> ");
	if (pReqRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pReqRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pReqRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pReqRepeal->Password);
		XLOG_INFO("UserID [{}] ", pReqRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqRepeal->Message);
		XLOG_INFO("Digest [{}] ", pReqRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqRepeal->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pReqRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pReqRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pReqRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pReqRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pReqRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pReqRepeal->TID);
		XLOG_INFO("BankRepealFlag [%c] ", pReqRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pReqRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pReqRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqRepeal->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnRepealBankToFutureByFutureManual>\n");
};
void CTraderSpi::OnErrRtnRepealFutureToBankByFutureManual(CThostFtdcReqRepealField *pReqRepeal, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnRepealFutureToBankByFutureManual> ");
	if (pReqRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pReqRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pReqRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pReqRepeal->Password);
		XLOG_INFO("UserID [{}] ", pReqRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqRepeal->Message);
		XLOG_INFO("Digest [{}] ", pReqRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqRepeal->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pReqRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pReqRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pReqRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pReqRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pReqRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pReqRepeal->TID);
		XLOG_INFO("BankRepealFlag [%c] ", pReqRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pReqRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pReqRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqRepeal->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnRepealFutureToBankByFutureManual>\n");
};
void CTraderSpi::OnErrRtnQueryBankBalanceByFuture(CThostFtdcReqQueryAccountField *pReqQueryAccount, CThostFtdcRspInfoField *pRspInfo)
{
	XLOG_INFO("<OnErrRtnQueryBankBalanceByFuture> ");
	if (pReqQueryAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pReqQueryAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqQueryAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqQueryAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqQueryAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqQueryAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqQueryAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqQueryAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqQueryAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqQueryAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqQueryAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqQueryAccount->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqQueryAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqQueryAccount->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqQueryAccount->AccountID);
		XLOG_INFO("Password [{}] ", pReqQueryAccount->Password);
		XLOG_INFO("UserID [{}] ", pReqQueryAccount->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqQueryAccount->CurrencyID);
		XLOG_INFO("Digest [{}] ", pReqQueryAccount->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqQueryAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqQueryAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqQueryAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqQueryAccount->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqQueryAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqQueryAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqQueryAccount->SessionID);
		XLOG_INFO("FutureSerial [{}] ", pReqQueryAccount->FutureSerial);
		XLOG_INFO("InstallID [{}] ", pReqQueryAccount->InstallID);
		XLOG_INFO("RequestID [{}] ", pReqQueryAccount->RequestID);
		XLOG_INFO("TID [{}] ", pReqQueryAccount->TID);
		XLOG_INFO("LastFragment [%c] ", pReqQueryAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqQueryAccount->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqQueryAccount->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqQueryAccount->VerifyCertNoFlag);
		XLOG_INFO("BankAccType [%c] ", pReqQueryAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqQueryAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqQueryAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqQueryAccount->SecuPwdFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("</OnErrRtnQueryBankBalanceByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByFuture(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromBankToFutureByFuture> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromBankToFutureByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByFuture(CThostFtdcRspRepealField *pRspRepeal)
{
	XLOG_INFO("<OnRtnRepealFromFutureToBankByFuture> ");
	if (pRspRepeal)
	{
		XLOG_INFO("BankRepealSerial [{}] ", pRspRepeal->BankRepealSerial);
		XLOG_INFO("TradeCode [{}] ", pRspRepeal->TradeCode);
		XLOG_INFO("BankID [{}] ", pRspRepeal->BankID);
		XLOG_INFO("BankBranchID [{}] ", pRspRepeal->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pRspRepeal->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pRspRepeal->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pRspRepeal->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pRspRepeal->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pRspRepeal->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pRspRepeal->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pRspRepeal->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pRspRepeal->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pRspRepeal->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pRspRepeal->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pRspRepeal->AccountID);
		XLOG_INFO("Password [{}] ", pRspRepeal->Password);
		XLOG_INFO("UserID [{}] ", pRspRepeal->UserID);
		XLOG_INFO("CurrencyID [{}] ", pRspRepeal->CurrencyID);
		XLOG_INFO("Message [{}] ", pRspRepeal->Message);
		XLOG_INFO("Digest [{}] ", pRspRepeal->Digest);
		XLOG_INFO("DeviceID [{}] ", pRspRepeal->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pRspRepeal->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pRspRepeal->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pRspRepeal->OperNo);
		XLOG_INFO("ErrorMsg [{}] ", pRspRepeal->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pRspRepeal->LongCustomerName);
		XLOG_INFO("RepealTimeInterval [{}] ", pRspRepeal->RepealTimeInterval);
		XLOG_INFO("RepealedTimes [{}] ", pRspRepeal->RepealedTimes);
		XLOG_INFO("PlateRepealSerial [{}] ", pRspRepeal->PlateRepealSerial);
		XLOG_INFO("FutureRepealSerial [{}] ", pRspRepeal->FutureRepealSerial);
		XLOG_INFO("PlateSerial [{}] ", pRspRepeal->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pRspRepeal->SessionID);
		XLOG_INFO("InstallID [{}] ", pRspRepeal->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pRspRepeal->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pRspRepeal->RequestID);
		XLOG_INFO("TID [{}] ", pRspRepeal->TID);
		XLOG_INFO("ErrorID [{}] ", pRspRepeal->ErrorID);
		XLOG_INFO("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		XLOG_INFO("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		XLOG_INFO("LastFragment [%c] ", pRspRepeal->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pRspRepeal->IdCardType);
		XLOG_INFO("CustType [%c] ", pRspRepeal->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pRspRepeal->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pRspRepeal->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	XLOG_INFO("</OnRtnRepealFromFutureToBankByFuture>\n");
};
void CTraderSpi::OnRspFromBankToFutureByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspFromBankToFutureByFuture> ");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pReqTransfer->Password);
		XLOG_INFO("UserID [{}] ", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqTransfer->Message);
		XLOG_INFO("Digest [{}] ", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c] ", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspFromBankToFutureByFuture>\n");
};

void CTraderSpi::OnRspFromFutureToBankByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspFromFutureToBankByFuture> ");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}] ", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}] ", pReqTransfer->Password);
		XLOG_INFO("UserID [{}] ", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}] ", pReqTransfer->Message);
		XLOG_INFO("Digest [{}] ", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}] ", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}] ", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}] ", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}] ", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c] ", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c] ", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf] ", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspFromFutureToBankByFuture>\n");
};

void CTraderSpi::OnRspQueryBankAccountMoneyByFuture(CThostFtdcReqQueryAccountField *pReqQueryAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQueryBankAccountMoneyByFuture> ");
	if (pReqQueryAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pReqQueryAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pReqQueryAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pReqQueryAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pReqQueryAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pReqQueryAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pReqQueryAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pReqQueryAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pReqQueryAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pReqQueryAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pReqQueryAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pReqQueryAccount->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}] ", pReqQueryAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pReqQueryAccount->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pReqQueryAccount->AccountID);
		XLOG_INFO("Password [{}] ", pReqQueryAccount->Password);
		XLOG_INFO("UserID [{}] ", pReqQueryAccount->UserID);
		XLOG_INFO("CurrencyID [{}] ", pReqQueryAccount->CurrencyID);
		XLOG_INFO("Digest [{}] ", pReqQueryAccount->Digest);
		XLOG_INFO("DeviceID [{}] ", pReqQueryAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pReqQueryAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pReqQueryAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pReqQueryAccount->OperNo);
		XLOG_INFO("LongCustomerName [{}] ", pReqQueryAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pReqQueryAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pReqQueryAccount->SessionID);
		XLOG_INFO("FutureSerial [{}] ", pReqQueryAccount->FutureSerial);
		XLOG_INFO("InstallID [{}] ", pReqQueryAccount->InstallID);
		XLOG_INFO("RequestID [{}] ", pReqQueryAccount->RequestID);
		XLOG_INFO("TID [{}] ", pReqQueryAccount->TID);
		XLOG_INFO("LastFragment [%c] ", pReqQueryAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pReqQueryAccount->IdCardType);
		XLOG_INFO("CustType [%c] ", pReqQueryAccount->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pReqQueryAccount->VerifyCertNoFlag);
		XLOG_INFO("BankAccType [%c] ", pReqQueryAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pReqQueryAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pReqQueryAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pReqQueryAccount->SecuPwdFlag);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQueryBankAccountMoneyByFuture>\n");
};

void CTraderSpi::OnRtnOpenAccountByBank(CThostFtdcOpenAccountField *pOpenAccount)
{
	XLOG_INFO("<OnRtnOpenAccountByBank> ");
	if (pOpenAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pOpenAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pOpenAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pOpenAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pOpenAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pOpenAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pOpenAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pOpenAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pOpenAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pOpenAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pOpenAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pOpenAccount->IdentifiedCardNo);
		XLOG_INFO("CountryCode [{}] ", pOpenAccount->CountryCode);
		XLOG_INFO("Address [{}] ", pOpenAccount->Address);
		XLOG_INFO("ZipCode [{}] ", pOpenAccount->ZipCode);
		XLOG_INFO("Telephone [{}] ", pOpenAccount->Telephone);
		XLOG_INFO("MobilePhone [{}] ", pOpenAccount->MobilePhone);
		XLOG_INFO("Fax [{}] ", pOpenAccount->Fax);
		XLOG_INFO("EMail [{}] ", pOpenAccount->EMail);
		XLOG_INFO("BankAccount [{}] ", pOpenAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pOpenAccount->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pOpenAccount->AccountID);
		XLOG_INFO("Password [{}] ", pOpenAccount->Password);
		XLOG_INFO("CurrencyID [{}] ", pOpenAccount->CurrencyID);
		XLOG_INFO("Digest [{}] ", pOpenAccount->Digest);
		XLOG_INFO("DeviceID [{}] ", pOpenAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pOpenAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pOpenAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pOpenAccount->OperNo);
		XLOG_INFO("UserID [{}] ", pOpenAccount->UserID);
		XLOG_INFO("ErrorMsg [{}] ", pOpenAccount->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pOpenAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pOpenAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pOpenAccount->SessionID);
		XLOG_INFO("InstallID [{}] ", pOpenAccount->InstallID);
		XLOG_INFO("TID [{}] ", pOpenAccount->TID);
		XLOG_INFO("ErrorID [{}] ", pOpenAccount->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pOpenAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pOpenAccount->IdCardType);
		XLOG_INFO("Gender [%c] ", pOpenAccount->Gender);
		XLOG_INFO("CustType [%c] ", pOpenAccount->CustType);
		XLOG_INFO("MoneyAccountStatus [%c] ", pOpenAccount->MoneyAccountStatus);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pOpenAccount->VerifyCertNoFlag);
		XLOG_INFO("CashExchangeCode [%c] ", pOpenAccount->CashExchangeCode);
		XLOG_INFO("BankAccType [%c] ", pOpenAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pOpenAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pOpenAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pOpenAccount->SecuPwdFlag);
	}
	XLOG_INFO("</OnRtnOpenAccountByBank>\n");
};
void CTraderSpi::OnRtnCancelAccountByBank(CThostFtdcCancelAccountField *pCancelAccount)
{
	XLOG_INFO("<OnRtnCancelAccountByBank> ");
	if (pCancelAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pCancelAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pCancelAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pCancelAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pCancelAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pCancelAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pCancelAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pCancelAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pCancelAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pCancelAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pCancelAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pCancelAccount->IdentifiedCardNo);
		XLOG_INFO("CountryCode [{}] ", pCancelAccount->CountryCode);
		XLOG_INFO("Address [{}] ", pCancelAccount->Address);
		XLOG_INFO("ZipCode [{}] ", pCancelAccount->ZipCode);
		XLOG_INFO("Telephone [{}] ", pCancelAccount->Telephone);
		XLOG_INFO("MobilePhone [{}] ", pCancelAccount->MobilePhone);
		XLOG_INFO("Fax [{}] ", pCancelAccount->Fax);
		XLOG_INFO("EMail [{}] ", pCancelAccount->EMail);
		XLOG_INFO("BankAccount [{}] ", pCancelAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pCancelAccount->BankPassWord);
		XLOG_INFO("AccountID [{}] ", pCancelAccount->AccountID);
		XLOG_INFO("Password [{}] ", pCancelAccount->Password);
		XLOG_INFO("CurrencyID [{}] ", pCancelAccount->CurrencyID);
		XLOG_INFO("Digest [{}] ", pCancelAccount->Digest);
		XLOG_INFO("DeviceID [{}] ", pCancelAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}] ", pCancelAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}] ", pCancelAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}] ", pCancelAccount->OperNo);
		XLOG_INFO("UserID [{}] ", pCancelAccount->UserID);
		XLOG_INFO("ErrorMsg [{}] ", pCancelAccount->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pCancelAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pCancelAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pCancelAccount->SessionID);
		XLOG_INFO("InstallID [{}] ", pCancelAccount->InstallID);
		XLOG_INFO("TID [{}] ", pCancelAccount->TID);
		XLOG_INFO("ErrorID [{}] ", pCancelAccount->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pCancelAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pCancelAccount->IdCardType);
		XLOG_INFO("Gender [%c] ", pCancelAccount->Gender);
		XLOG_INFO("CustType [%c] ", pCancelAccount->CustType);
		XLOG_INFO("MoneyAccountStatus [%c] ", pCancelAccount->MoneyAccountStatus);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pCancelAccount->VerifyCertNoFlag);
		XLOG_INFO("CashExchangeCode [%c] ", pCancelAccount->CashExchangeCode);
		XLOG_INFO("BankAccType [%c] ", pCancelAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c] ", pCancelAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c] ", pCancelAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pCancelAccount->SecuPwdFlag);
	}
	XLOG_INFO("</OnRtnCancelAccountByBank>\n");
};
void CTraderSpi::OnRtnChangeAccountByBank(CThostFtdcChangeAccountField *pChangeAccount)
{
	XLOG_INFO("<OnRtnChangeAccountByBank> ");
	if (pChangeAccount)
	{
		XLOG_INFO("TradeCode [{}] ", pChangeAccount->TradeCode);
		XLOG_INFO("BankID [{}] ", pChangeAccount->BankID);
		XLOG_INFO("BankBranchID [{}] ", pChangeAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}] ", pChangeAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}] ", pChangeAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}] ", pChangeAccount->TradeDate);
		XLOG_INFO("TradeTime [{}] ", pChangeAccount->TradeTime);
		XLOG_INFO("BankSerial [{}] ", pChangeAccount->BankSerial);
		XLOG_INFO("TradingDay [{}] ", pChangeAccount->TradingDay);
		XLOG_INFO("CustomerName [{}] ", pChangeAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}] ", pChangeAccount->IdentifiedCardNo);
		XLOG_INFO("CountryCode [{}] ", pChangeAccount->CountryCode);
		XLOG_INFO("Address [{}] ", pChangeAccount->Address);
		XLOG_INFO("ZipCode [{}] ", pChangeAccount->ZipCode);
		XLOG_INFO("Telephone [{}] ", pChangeAccount->Telephone);
		XLOG_INFO("MobilePhone [{}] ", pChangeAccount->MobilePhone);
		XLOG_INFO("Fax [{}] ", pChangeAccount->Fax);
		XLOG_INFO("EMail [{}] ", pChangeAccount->EMail);
		XLOG_INFO("BankAccount [{}] ", pChangeAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}] ", pChangeAccount->BankPassWord);
		XLOG_INFO("NewBankAccount [{}] ", pChangeAccount->NewBankAccount);
		XLOG_INFO("NewBankPassWord [{}] ", pChangeAccount->NewBankPassWord);
		XLOG_INFO("AccountID [{}] ", pChangeAccount->AccountID);
		XLOG_INFO("Password [{}] ", pChangeAccount->Password);
		XLOG_INFO("CurrencyID [{}] ", pChangeAccount->CurrencyID);
		XLOG_INFO("BrokerIDByBank [{}] ", pChangeAccount->BrokerIDByBank);
		XLOG_INFO("Digest [{}] ", pChangeAccount->Digest);
		XLOG_INFO("ErrorMsg [{}] ", pChangeAccount->ErrorMsg);
		XLOG_INFO("LongCustomerName [{}] ", pChangeAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}] ", pChangeAccount->PlateSerial);
		XLOG_INFO("SessionID [{}] ", pChangeAccount->SessionID);
		XLOG_INFO("InstallID [{}] ", pChangeAccount->InstallID);
		XLOG_INFO("TID [{}] ", pChangeAccount->TID);
		XLOG_INFO("ErrorID [{}] ", pChangeAccount->ErrorID);
		XLOG_INFO("LastFragment [%c] ", pChangeAccount->LastFragment);
		XLOG_INFO("IdCardType [%c] ", pChangeAccount->IdCardType);
		XLOG_INFO("Gender [%c] ", pChangeAccount->Gender);
		XLOG_INFO("CustType [%c] ", pChangeAccount->CustType);
		XLOG_INFO("MoneyAccountStatus [%c] ", pChangeAccount->MoneyAccountStatus);
		XLOG_INFO("BankAccType [%c] ", pChangeAccount->BankAccType);
		XLOG_INFO("VerifyCertNoFlag [%c] ", pChangeAccount->VerifyCertNoFlag);
		XLOG_INFO("BankPwdFlag [%c] ", pChangeAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c] ", pChangeAccount->SecuPwdFlag);
	}
	XLOG_INFO("</OnRtnChangeAccountByBank>\n");
};
void CTraderSpi::OnRspQryClassifiedInstrument(CThostFtdcInstrumentField *pInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryClassifiedInstrument> ");
	if (pInstrument)
	{
		XLOG_INFO("reserve1 [{}] ", pInstrument->reserve1);
		XLOG_INFO("ExchangeID [{}] ", pInstrument->ExchangeID);
		XLOG_INFO("InstrumentName [{}] ", pInstrument->InstrumentName);
		XLOG_INFO("reserve2 [{}] ", pInstrument->reserve2);
		XLOG_INFO("reserve3 [{}] ", pInstrument->reserve3);
		XLOG_INFO("CreateDate [{}] ", pInstrument->CreateDate);
		XLOG_INFO("OpenDate [{}] ", pInstrument->OpenDate);
		XLOG_INFO("ExpireDate [{}] ", pInstrument->ExpireDate);
		XLOG_INFO("StartDelivDate [{}] ", pInstrument->StartDelivDate);
		XLOG_INFO("EndDelivDate [{}] ", pInstrument->EndDelivDate);
		XLOG_INFO("reserve4 [{}] ", pInstrument->reserve4);
		XLOG_INFO("InstrumentID [{}] ", pInstrument->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}] ", pInstrument->ExchangeInstID);
		XLOG_INFO("ProductID [{}] ", pInstrument->ProductID);
		XLOG_INFO("UnderlyingInstrID [{}] ", pInstrument->UnderlyingInstrID);
		XLOG_INFO("DeliveryYear [{}] ", pInstrument->DeliveryYear);
		XLOG_INFO("DeliveryMonth [{}] ", pInstrument->DeliveryMonth);
		XLOG_INFO("MaxMarketOrderVolume [{}] ", pInstrument->MaxMarketOrderVolume);
		XLOG_INFO("MinMarketOrderVolume [{}] ", pInstrument->MinMarketOrderVolume);
		XLOG_INFO("MaxLimitOrderVolume [{}] ", pInstrument->MaxLimitOrderVolume);
		XLOG_INFO("MinLimitOrderVolume [{}] ", pInstrument->MinLimitOrderVolume);
		XLOG_INFO("VolumeMultiple [{}] ", pInstrument->VolumeMultiple);
		XLOG_INFO("IsTrading [{}] ", pInstrument->IsTrading);
		XLOG_INFO("ProductClass [%c] ", pInstrument->ProductClass);
		XLOG_INFO("InstLifePhase [%c] ", pInstrument->InstLifePhase);
		XLOG_INFO("PositionType [%c] ", pInstrument->PositionType);
		XLOG_INFO("PositionDateType [%c] ", pInstrument->PositionDateType);
		XLOG_INFO("MaxMarginSideAlgorithm [%c] ", pInstrument->MaxMarginSideAlgorithm);
		XLOG_INFO("OptionsType [%c] ", pInstrument->OptionsType);
		XLOG_INFO("CombinationType [%c] ", pInstrument->CombinationType);
		XLOG_INFO("PriceTick [%.8lf] ", pInstrument->PriceTick);
		XLOG_INFO("LongMarginRatio [%.8lf] ", pInstrument->LongMarginRatio);
		XLOG_INFO("ShortMarginRatio [%.8lf] ", pInstrument->ShortMarginRatio);
		XLOG_INFO("StrikePrice [%.8lf] ", pInstrument->StrikePrice);
		XLOG_INFO("UnderlyingMultiple [%.8lf] ", pInstrument->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryClassifiedInstrument>\n");
};

void CTraderSpi::OnRspQryCombPromotionParam(CThostFtdcCombPromotionParamField *pCombPromotionParam, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryCombPromotionParam> ");
	if (pCombPromotionParam)
	{
		XLOG_INFO("ExchangeID [{}] ", pCombPromotionParam->ExchangeID);
		XLOG_INFO("InstrumentID [{}] ", pCombPromotionParam->InstrumentID);
		XLOG_INFO("CombHedgeFlag [{}] ", pCombPromotionParam->CombHedgeFlag);
		XLOG_INFO("Xparameter [%.8lf] ", pCombPromotionParam->Xparameter);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryCombPromotionParam>\n");
};

void CTraderSpi::OnRspQryRiskSettleInvstPosition(CThostFtdcRiskSettleInvstPositionField *pRiskSettleInvstPosition, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryRiskSettleInvstPosition> ");
	if (pRiskSettleInvstPosition)
	{
		XLOG_INFO("InstrumentID [{}] ", pRiskSettleInvstPosition->InstrumentID);
		XLOG_INFO("BrokerID [{}] ", pRiskSettleInvstPosition->BrokerID);
		XLOG_INFO("InvestorID [{}] ", pRiskSettleInvstPosition->InvestorID);
		XLOG_INFO("TradingDay [{}] ", pRiskSettleInvstPosition->TradingDay);
		XLOG_INFO("ExchangeID [{}] ", pRiskSettleInvstPosition->ExchangeID);
		XLOG_INFO("InvestUnitID [{}] ", pRiskSettleInvstPosition->InvestUnitID);
		XLOG_INFO("YdPosition [{}] ", pRiskSettleInvstPosition->YdPosition);
		XLOG_INFO("Position [{}] ", pRiskSettleInvstPosition->Position);
		XLOG_INFO("LongFrozen [{}] ", pRiskSettleInvstPosition->LongFrozen);
		XLOG_INFO("ShortFrozen [{}] ", pRiskSettleInvstPosition->ShortFrozen);
		XLOG_INFO("OpenVolume [{}] ", pRiskSettleInvstPosition->OpenVolume);
		XLOG_INFO("CloseVolume [{}] ", pRiskSettleInvstPosition->CloseVolume);
		XLOG_INFO("SettlementID [{}] ", pRiskSettleInvstPosition->SettlementID);
		XLOG_INFO("CombPosition [{}] ", pRiskSettleInvstPosition->CombPosition);
		XLOG_INFO("CombLongFrozen [{}] ", pRiskSettleInvstPosition->CombLongFrozen);
		XLOG_INFO("CombShortFrozen [{}] ", pRiskSettleInvstPosition->CombShortFrozen);
		XLOG_INFO("TodayPosition [{}] ", pRiskSettleInvstPosition->TodayPosition);
		XLOG_INFO("StrikeFrozen [{}] ", pRiskSettleInvstPosition->StrikeFrozen);
		XLOG_INFO("AbandonFrozen [{}] ", pRiskSettleInvstPosition->AbandonFrozen);
		XLOG_INFO("YdStrikeFrozen [{}] ", pRiskSettleInvstPosition->YdStrikeFrozen);
		XLOG_INFO("TasPosition [{}] ", pRiskSettleInvstPosition->TasPosition);
		XLOG_INFO("PosiDirection [%c] ", pRiskSettleInvstPosition->PosiDirection);
		XLOG_INFO("HedgeFlag [%c] ", pRiskSettleInvstPosition->HedgeFlag);
		XLOG_INFO("PositionDate [%c] ", pRiskSettleInvstPosition->PositionDate);
		XLOG_INFO("LongFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->LongFrozenAmount);
		XLOG_INFO("ShortFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->ShortFrozenAmount);
		XLOG_INFO("OpenAmount [%.8lf] ", pRiskSettleInvstPosition->OpenAmount);
		XLOG_INFO("CloseAmount [%.8lf] ", pRiskSettleInvstPosition->CloseAmount);
		XLOG_INFO("PositionCost [%.8lf] ", pRiskSettleInvstPosition->PositionCost);
		XLOG_INFO("PreMargin [%.8lf] ", pRiskSettleInvstPosition->PreMargin);
		XLOG_INFO("UseMargin [%.8lf] ", pRiskSettleInvstPosition->UseMargin);
		XLOG_INFO("FrozenMargin [%.8lf] ", pRiskSettleInvstPosition->FrozenMargin);
		XLOG_INFO("FrozenCash [%.8lf] ", pRiskSettleInvstPosition->FrozenCash);
		XLOG_INFO("FrozenCommission [%.8lf] ", pRiskSettleInvstPosition->FrozenCommission);
		XLOG_INFO("CashIn [%.8lf] ", pRiskSettleInvstPosition->CashIn);
		XLOG_INFO("Commission [%.8lf] ", pRiskSettleInvstPosition->Commission);
		XLOG_INFO("CloseProfit [%.8lf] ", pRiskSettleInvstPosition->CloseProfit);
		XLOG_INFO("PositionProfit [%.8lf] ", pRiskSettleInvstPosition->PositionProfit);
		XLOG_INFO("PreSettlementPrice [%.8lf] ", pRiskSettleInvstPosition->PreSettlementPrice);
		XLOG_INFO("SettlementPrice [%.8lf] ", pRiskSettleInvstPosition->SettlementPrice);
		XLOG_INFO("OpenCost [%.8lf] ", pRiskSettleInvstPosition->OpenCost);
		XLOG_INFO("ExchangeMargin [%.8lf] ", pRiskSettleInvstPosition->ExchangeMargin);
		XLOG_INFO("CloseProfitByDate [%.8lf] ", pRiskSettleInvstPosition->CloseProfitByDate);
		XLOG_INFO("CloseProfitByTrade [%.8lf] ", pRiskSettleInvstPosition->CloseProfitByTrade);
		XLOG_INFO("MarginRateByMoney [%.8lf] ", pRiskSettleInvstPosition->MarginRateByMoney);
		XLOG_INFO("MarginRateByVolume [%.8lf] ", pRiskSettleInvstPosition->MarginRateByVolume);
		XLOG_INFO("StrikeFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->StrikeFrozenAmount);
		XLOG_INFO("PositionCostOffset [%.8lf] ", pRiskSettleInvstPosition->PositionCostOffset);
		XLOG_INFO("TasPositionCost [%.8lf] ", pRiskSettleInvstPosition->TasPositionCost);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryRiskSettleInvstPosition>\n");
};

void CTraderSpi::OnRspQryRiskSettleProductStatus(CThostFtdcRiskSettleProductStatusField *pRiskSettleProductStatus, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	XLOG_INFO("<OnRspQryRiskSettleProductStatus> ");
	if (pRiskSettleProductStatus)
	{
		XLOG_INFO("ExchangeID [{}] ", pRiskSettleProductStatus->ExchangeID);
		XLOG_INFO("ProductID [{}] ", pRiskSettleProductStatus->ProductID);
		XLOG_INFO("ProductStatus [%c] ", pRiskSettleProductStatus->ProductStatus);
	}
	if (pRspInfo)
	{
		XLOG_INFO("ErrorMsg [{}] ", pRspInfo->ErrorMsg);
		XLOG_INFO("ErrorID [{}] ", pRspInfo->ErrorID);
	}
	XLOG_INFO("nRequestID [{}] ", nRequestID);
	XLOG_INFO("bIsLast [{}] ", bIsLast);
	XLOG_INFO("</OnRspQryRiskSettleProductStatus>\n");
};
