#include "stdafx.h"
#include "traderSpi.h"
#include <stdio.h>
#include <cstring>

void CTraderSpi::OnFrontConnected()
{
	LOG("[%s] <OnFrontConnected>\n", time_str);
	this->ReqAuthenticate();
};

void CTraderSpi::OnFrontDisconnected(int nReason)
{
	LOG("<OnFrontDisconnected> nReason [%d] \n", nReason);
}

void CTraderSpi::OnHeartBeatWarning(int nTimeLapse)
{
	LOG("<OnHeartBeatWarning> ");
	LOG("nTimeLapse [%d] ", nTimeLapse);
	LOG("</OnHeartBeatWarning> \n");
}

void CTraderSpi::OnRspAuthenticate(CThostFtdcRspAuthenticateField *pRspAuthenticateField, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("[%s] <OnRspAuthenticate> ", time_str);
	if (pRspAuthenticateField)
	{
		LOG("BrokerID [%s] ", pRspAuthenticateField->BrokerID);
		LOG("UserID [%s] ", pRspAuthenticateField->UserID);
		LOG("UserProductInfo [%s] ", pRspAuthenticateField->UserProductInfo);
		LOG("AppID [%s] ", pRspAuthenticateField->AppID);
		LOG("AppType [%c] ", pRspAuthenticateField->AppType);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspAuthenticate>\n");
	this->ReqUserLogin();
};

void CTraderSpi::OnRspUserLogin(CThostFtdcRspUserLoginField *pRspUserLogin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("[%s] <OnRspUserLogin> ", time_str);
	if (pRspUserLogin)
	{
		LOG("TradingDay [%s] ", pRspUserLogin->TradingDay);
		LOG("LoginTime [%s] ", pRspUserLogin->LoginTime);
		LOG("BrokerID [%s] ", pRspUserLogin->BrokerID);
		LOG("UserID [%s] ", pRspUserLogin->UserID);
		LOG("SystemName [%s] ", pRspUserLogin->SystemName);
		LOG("MaxOrderRef [%s] ", pRspUserLogin->MaxOrderRef);
		LOG("SHFETime [%s] ", pRspUserLogin->SHFETime);
		LOG("DCETime [%s] ", pRspUserLogin->DCETime);
		LOG("CZCETime [%s] ", pRspUserLogin->CZCETime);
		LOG("FFEXTime [%s] ", pRspUserLogin->FFEXTime);
		LOG("INETime [%s] ", pRspUserLogin->INETime);
		LOG("SysVersion [%s] ", pRspUserLogin->SysVersion);
		LOG("GFEXTime [%s] ", pRspUserLogin->GFEXTime);
		LOG("FrontID [%d] ", pRspUserLogin->FrontID);
		LOG("SessionID [%d] ", pRspUserLogin->SessionID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspUserLogin>\n");
	this->ReqSettlementInfoConfirm();
};

void CTraderSpi::OnRspUserLogout(CThostFtdcUserLogoutField *pUserLogout, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspUserLogout> ");
	if (pUserLogout)
	{
		LOG("BrokerID [%s] ", pUserLogout->BrokerID);
		LOG("UserID [%s] ", pUserLogout->UserID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspUserLogout>\n");
};

void CTraderSpi::OnRspUserPasswordUpdate(CThostFtdcUserPasswordUpdateField *pUserPasswordUpdate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspUserPasswordUpdate> ");
	if (pUserPasswordUpdate)
	{
		LOG("BrokerID [%s] ", pUserPasswordUpdate->BrokerID);
		LOG("UserID [%s] ", pUserPasswordUpdate->UserID);
		LOG("OldPassword [%s] ", pUserPasswordUpdate->OldPassword);
		LOG("NewPassword [%s] ", pUserPasswordUpdate->NewPassword);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspUserPasswordUpdate>\n");
};

void CTraderSpi::OnRspTradingAccountPasswordUpdate(CThostFtdcTradingAccountPasswordUpdateField *pTradingAccountPasswordUpdate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspTradingAccountPasswordUpdate> ");
	if (pTradingAccountPasswordUpdate)
	{
		LOG("BrokerID [%s] ", pTradingAccountPasswordUpdate->BrokerID);
		LOG("AccountID [%s] ", pTradingAccountPasswordUpdate->AccountID);
		LOG("OldPassword [%s] ", pTradingAccountPasswordUpdate->OldPassword);
		LOG("NewPassword [%s] ", pTradingAccountPasswordUpdate->NewPassword);
		LOG("CurrencyID [%s] ", pTradingAccountPasswordUpdate->CurrencyID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspTradingAccountPasswordUpdate>\n");
};

void CTraderSpi::OnRspUserAuthMethod(CThostFtdcRspUserAuthMethodField *pRspUserAuthMethod, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspUserAuthMethod> ");
	if (pRspUserAuthMethod)
	{
		LOG("UsableAuthMethod [%d] ", pRspUserAuthMethod->UsableAuthMethod);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspUserAuthMethod>\n");
};

void CTraderSpi::OnRspGenUserCaptcha(CThostFtdcRspGenUserCaptchaField *pRspGenUserCaptcha, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspGenUserCaptcha> ");
	if (pRspGenUserCaptcha)
	{
		LOG("BrokerID [%s] ", pRspGenUserCaptcha->BrokerID);
		LOG("UserID [%s] ", pRspGenUserCaptcha->UserID);
		LOG("CaptchaInfo [%s] ", pRspGenUserCaptcha->CaptchaInfo);
		LOG("CaptchaInfoLen [%d] ", pRspGenUserCaptcha->CaptchaInfoLen);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspGenUserCaptcha>\n");
};

void CTraderSpi::OnRspGenUserText(CThostFtdcRspGenUserTextField *pRspGenUserText, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspGenUserText> ");
	if (pRspGenUserText)
	{
		LOG("UserTextSeq [%d] ", pRspGenUserText->UserTextSeq);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspGenUserText>\n");
};

void CTraderSpi::OnRspOrderInsert(CThostFtdcInputOrderField *pInputOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("[%s] <OnRspOrderInsert> ", time_str);
	if (pInputOrder)
	{
		LOG("BrokerID [%s] ", pInputOrder->BrokerID);
		LOG("InvestorID [%s] ", pInputOrder->InvestorID);
		LOG("reserve1 [%s] ", pInputOrder->reserve1);
		LOG("OrderRef [%s] ", pInputOrder->OrderRef);
		LOG("UserID [%s] ", pInputOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pInputOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pInputOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pInputOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pInputOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputOrder->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputOrder->InvestUnitID);
		LOG("AccountID [%s] ", pInputOrder->AccountID);
		LOG("CurrencyID [%s] ", pInputOrder->CurrencyID);
		LOG("ClientID [%s] ", pInputOrder->ClientID);
		LOG("reserve2 [%s] ", pInputOrder->reserve2);
		LOG("MacAddress [%s] ", pInputOrder->MacAddress);
		LOG("InstrumentID [%s] ", pInputOrder->InstrumentID);
		LOG("IPAddress [%s] ", pInputOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pInputOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pInputOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pInputOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pInputOrder->RequestID);
		LOG("UserForceClose [%d] ", pInputOrder->UserForceClose);
		LOG("IsSwapOrder [%d] ", pInputOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pInputOrder->OrderPriceType);
		LOG("Direction [%c] ", pInputOrder->Direction);
		LOG("TimeCondition [%c] ", pInputOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pInputOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pInputOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pInputOrder->ForceCloseReason);
		LOG("LimitPrice [%.8lf] ", pInputOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pInputOrder->StopPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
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
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspOrderInsert>\n");
};

void CTraderSpi::OnRspParkedOrderInsert(CThostFtdcParkedOrderField *pParkedOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspParkedOrderInsert> ");
	if (pParkedOrder)
	{
		LOG("BrokerID [%s] ", pParkedOrder->BrokerID);
		LOG("InvestorID [%s] ", pParkedOrder->InvestorID);
		LOG("reserve1 [%s] ", pParkedOrder->reserve1);
		LOG("OrderRef [%s] ", pParkedOrder->OrderRef);
		LOG("UserID [%s] ", pParkedOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pParkedOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pParkedOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pParkedOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pParkedOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pParkedOrder->ExchangeID);
		LOG("ParkedOrderID [%s] ", pParkedOrder->ParkedOrderID);
		LOG("ErrorMsg [%s] ", pParkedOrder->ErrorMsg);
		LOG("AccountID [%s] ", pParkedOrder->AccountID);
		LOG("CurrencyID [%s] ", pParkedOrder->CurrencyID);
		LOG("ClientID [%s] ", pParkedOrder->ClientID);
		LOG("InvestUnitID [%s] ", pParkedOrder->InvestUnitID);
		LOG("reserve2 [%s] ", pParkedOrder->reserve2);
		LOG("MacAddress [%s] ", pParkedOrder->MacAddress);
		LOG("InstrumentID [%s] ", pParkedOrder->InstrumentID);
		LOG("IPAddress [%s] ", pParkedOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pParkedOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pParkedOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pParkedOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pParkedOrder->RequestID);
		LOG("UserForceClose [%d] ", pParkedOrder->UserForceClose);
		LOG("ErrorID [%d] ", pParkedOrder->ErrorID);
		LOG("IsSwapOrder [%d] ", pParkedOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pParkedOrder->OrderPriceType);
		LOG("Direction [%c] ", pParkedOrder->Direction);
		LOG("TimeCondition [%c] ", pParkedOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pParkedOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pParkedOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pParkedOrder->ForceCloseReason);
		LOG("UserType [%c] ", pParkedOrder->UserType);
		LOG("Status [%c] ", pParkedOrder->Status);
		LOG("LimitPrice [%.8lf] ", pParkedOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pParkedOrder->StopPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspParkedOrderInsert>\n");
};

void CTraderSpi::OnRspParkedOrderAction(CThostFtdcParkedOrderActionField *pParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspParkedOrderAction> ");
	if (pParkedOrderAction)
	{
		LOG("BrokerID [%s] ", pParkedOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pParkedOrderAction->InvestorID);
		LOG("OrderRef [%s] ", pParkedOrderAction->OrderRef);
		LOG("ExchangeID [%s] ", pParkedOrderAction->ExchangeID);
		LOG("OrderSysID [%s] ", pParkedOrderAction->OrderSysID);
		LOG("UserID [%s] ", pParkedOrderAction->UserID);
		LOG("reserve1 [%s] ", pParkedOrderAction->reserve1);
		LOG("ParkedOrderActionID [%s] ", pParkedOrderAction->ParkedOrderActionID);
		LOG("ErrorMsg [%s] ", pParkedOrderAction->ErrorMsg);
		LOG("InvestUnitID [%s] ", pParkedOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pParkedOrderAction->reserve2);
		LOG("MacAddress [%s] ", pParkedOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pParkedOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pParkedOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pParkedOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pParkedOrderAction->RequestID);
		LOG("FrontID [%d] ", pParkedOrderAction->FrontID);
		LOG("SessionID [%d] ", pParkedOrderAction->SessionID);
		LOG("VolumeChange [%d] ", pParkedOrderAction->VolumeChange);
		LOG("ErrorID [%d] ", pParkedOrderAction->ErrorID);
		LOG("ActionFlag [%c] ", pParkedOrderAction->ActionFlag);
		LOG("UserType [%c] ", pParkedOrderAction->UserType);
		LOG("Status [%c] ", pParkedOrderAction->Status);
		LOG("LimitPrice [%.8lf] ", pParkedOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspParkedOrderAction>\n");
};

void CTraderSpi::OnRspOrderAction(CThostFtdcInputOrderActionField *pInputOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspOrderAction> ");
	if (pInputOrderAction)
	{
		LOG("BrokerID [%s] ", pInputOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pInputOrderAction->InvestorID);
		LOG("OrderRef [%s] ", pInputOrderAction->OrderRef);
		LOG("ExchangeID [%s] ", pInputOrderAction->ExchangeID);
		LOG("OrderSysID [%s] ", pInputOrderAction->OrderSysID);
		LOG("UserID [%s] ", pInputOrderAction->UserID);
		LOG("reserve1 [%s] ", pInputOrderAction->reserve1);
		LOG("InvestUnitID [%s] ", pInputOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pInputOrderAction->reserve2);
		LOG("MacAddress [%s] ", pInputOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pInputOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pInputOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pInputOrderAction->RequestID);
		LOG("FrontID [%d] ", pInputOrderAction->FrontID);
		LOG("SessionID [%d] ", pInputOrderAction->SessionID);
		LOG("VolumeChange [%d] ", pInputOrderAction->VolumeChange);
		LOG("ActionFlag [%c] ", pInputOrderAction->ActionFlag);
		LOG("LimitPrice [%.8lf] ", pInputOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspOrderAction>\n");
};

void CTraderSpi::OnRspQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField *pQryMaxOrderVolume, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryMaxOrderVolume> ");
	if (pQryMaxOrderVolume)
	{
		LOG("BrokerID [%s] ", pQryMaxOrderVolume->BrokerID);
		LOG("InvestorID [%s] ", pQryMaxOrderVolume->InvestorID);
		LOG("reserve1 [%s] ", pQryMaxOrderVolume->reserve1);
		LOG("ExchangeID [%s] ", pQryMaxOrderVolume->ExchangeID);
		LOG("InvestUnitID [%s] ", pQryMaxOrderVolume->InvestUnitID);
		LOG("InstrumentID [%s] ", pQryMaxOrderVolume->InstrumentID);
		LOG("MaxVolume [%d] ", pQryMaxOrderVolume->MaxVolume);
		LOG("Direction [%c] ", pQryMaxOrderVolume->Direction);
		LOG("OffsetFlag [%c] ", pQryMaxOrderVolume->OffsetFlag);
		LOG("HedgeFlag [%c] ", pQryMaxOrderVolume->HedgeFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryMaxOrderVolume>\n");
};

void CTraderSpi::OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("[%s] <OnRspSettlementInfoConfirm> ", time_str);
	if (pSettlementInfoConfirm)
	{
		LOG("BrokerID [%s] ", pSettlementInfoConfirm->BrokerID);
		LOG("InvestorID [%s] ", pSettlementInfoConfirm->InvestorID);
		LOG("ConfirmDate [%s] ", pSettlementInfoConfirm->ConfirmDate);
		LOG("ConfirmTime [%s] ", pSettlementInfoConfirm->ConfirmTime);
		LOG("AccountID [%s] ", pSettlementInfoConfirm->AccountID);
		LOG("CurrencyID [%s] ", pSettlementInfoConfirm->CurrencyID);
		LOG("SettlementID [%d] ", pSettlementInfoConfirm->SettlementID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspSettlementInfoConfirm>\n");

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
	LOG("<OnRspRemoveParkedOrder> ");
	if (pRemoveParkedOrder)
	{
		LOG("BrokerID [%s] ", pRemoveParkedOrder->BrokerID);
		LOG("InvestorID [%s] ", pRemoveParkedOrder->InvestorID);
		LOG("ParkedOrderID [%s] ", pRemoveParkedOrder->ParkedOrderID);
		LOG("InvestUnitID [%s] ", pRemoveParkedOrder->InvestUnitID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspRemoveParkedOrder>\n");
};

void CTraderSpi::OnRspRemoveParkedOrderAction(CThostFtdcRemoveParkedOrderActionField *pRemoveParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspRemoveParkedOrderAction> ");
	if (pRemoveParkedOrderAction)
	{
		LOG("BrokerID [%s] ", pRemoveParkedOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pRemoveParkedOrderAction->InvestorID);
		LOG("ParkedOrderActionID [%s] ", pRemoveParkedOrderAction->ParkedOrderActionID);
		LOG("InvestUnitID [%s] ", pRemoveParkedOrderAction->InvestUnitID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspRemoveParkedOrderAction>\n");
};

void CTraderSpi::OnRspExecOrderInsert(CThostFtdcInputExecOrderField *pInputExecOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspExecOrderInsert> ");
	if (pInputExecOrder)
	{
		LOG("BrokerID [%s] ", pInputExecOrder->BrokerID);
		LOG("InvestorID [%s] ", pInputExecOrder->InvestorID);
		LOG("reserve1 [%s] ", pInputExecOrder->reserve1);
		LOG("ExecOrderRef [%s] ", pInputExecOrder->ExecOrderRef);
		LOG("UserID [%s] ", pInputExecOrder->UserID);
		LOG("BusinessUnit [%s] ", pInputExecOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputExecOrder->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputExecOrder->InvestUnitID);
		LOG("AccountID [%s] ", pInputExecOrder->AccountID);
		LOG("CurrencyID [%s] ", pInputExecOrder->CurrencyID);
		LOG("ClientID [%s] ", pInputExecOrder->ClientID);
		LOG("reserve2 [%s] ", pInputExecOrder->reserve2);
		LOG("MacAddress [%s] ", pInputExecOrder->MacAddress);
		LOG("InstrumentID [%s] ", pInputExecOrder->InstrumentID);
		LOG("IPAddress [%s] ", pInputExecOrder->IPAddress);
		LOG("Volume [%d] ", pInputExecOrder->Volume);
		LOG("RequestID [%d] ", pInputExecOrder->RequestID);
		LOG("OffsetFlag [%c] ", pInputExecOrder->OffsetFlag);
		LOG("HedgeFlag [%c] ", pInputExecOrder->HedgeFlag);
		LOG("ActionType [%c] ", pInputExecOrder->ActionType);
		LOG("PosiDirection [%c] ", pInputExecOrder->PosiDirection);
		LOG("ReservePositionFlag [%c] ", pInputExecOrder->ReservePositionFlag);
		LOG("CloseFlag [%c] ", pInputExecOrder->CloseFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspExecOrderInsert>\n");
};

void CTraderSpi::OnRspExecOrderAction(CThostFtdcInputExecOrderActionField *pInputExecOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspExecOrderAction> ");
	if (pInputExecOrderAction)
	{
		LOG("BrokerID [%s] ", pInputExecOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pInputExecOrderAction->InvestorID);
		LOG("ExecOrderRef [%s] ", pInputExecOrderAction->ExecOrderRef);
		LOG("ExchangeID [%s] ", pInputExecOrderAction->ExchangeID);
		LOG("ExecOrderSysID [%s] ", pInputExecOrderAction->ExecOrderSysID);
		LOG("UserID [%s] ", pInputExecOrderAction->UserID);
		LOG("reserve1 [%s] ", pInputExecOrderAction->reserve1);
		LOG("InvestUnitID [%s] ", pInputExecOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pInputExecOrderAction->reserve2);
		LOG("MacAddress [%s] ", pInputExecOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pInputExecOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputExecOrderAction->IPAddress);
		LOG("ExecOrderActionRef [%d] ", pInputExecOrderAction->ExecOrderActionRef);
		LOG("RequestID [%d] ", pInputExecOrderAction->RequestID);
		LOG("FrontID [%d] ", pInputExecOrderAction->FrontID);
		LOG("SessionID [%d] ", pInputExecOrderAction->SessionID);
		LOG("ActionFlag [%c] ", pInputExecOrderAction->ActionFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspExecOrderAction>\n");
};

void CTraderSpi::OnRspForQuoteInsert(CThostFtdcInputForQuoteField *pInputForQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspForQuoteInsert> ");
	if (pInputForQuote)
	{
		LOG("BrokerID [%s] ", pInputForQuote->BrokerID);
		LOG("InvestorID [%s] ", pInputForQuote->InvestorID);
		LOG("reserve1 [%s] ", pInputForQuote->reserve1);
		LOG("ForQuoteRef [%s] ", pInputForQuote->ForQuoteRef);
		LOG("UserID [%s] ", pInputForQuote->UserID);
		LOG("ExchangeID [%s] ", pInputForQuote->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputForQuote->InvestUnitID);
		LOG("reserve2 [%s] ", pInputForQuote->reserve2);
		LOG("MacAddress [%s] ", pInputForQuote->MacAddress);
		LOG("InstrumentID [%s] ", pInputForQuote->InstrumentID);
		LOG("IPAddress [%s] ", pInputForQuote->IPAddress);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspForQuoteInsert>\n");
};

void CTraderSpi::OnRspQuoteInsert(CThostFtdcInputQuoteField *pInputQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQuoteInsert> ");
	if (pInputQuote)
	{
		LOG("BrokerID [%s] ", pInputQuote->BrokerID);
		LOG("InvestorID [%s] ", pInputQuote->InvestorID);
		LOG("reserve1 [%s] ", pInputQuote->reserve1);
		LOG("QuoteRef [%s] ", pInputQuote->QuoteRef);
		LOG("UserID [%s] ", pInputQuote->UserID);
		LOG("BusinessUnit [%s] ", pInputQuote->BusinessUnit);
		LOG("AskOrderRef [%s] ", pInputQuote->AskOrderRef);
		LOG("BidOrderRef [%s] ", pInputQuote->BidOrderRef);
		LOG("ForQuoteSysID [%s] ", pInputQuote->ForQuoteSysID);
		LOG("ExchangeID [%s] ", pInputQuote->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputQuote->InvestUnitID);
		LOG("ClientID [%s] ", pInputQuote->ClientID);
		LOG("reserve2 [%s] ", pInputQuote->reserve2);
		LOG("MacAddress [%s] ", pInputQuote->MacAddress);
		LOG("InstrumentID [%s] ", pInputQuote->InstrumentID);
		LOG("IPAddress [%s] ", pInputQuote->IPAddress);
		LOG("ReplaceSysID [%s] ", pInputQuote->ReplaceSysID);
		LOG("AskVolume [%d] ", pInputQuote->AskVolume);
		LOG("BidVolume [%d] ", pInputQuote->BidVolume);
		LOG("RequestID [%d] ", pInputQuote->RequestID);
		LOG("AskOffsetFlag [%c] ", pInputQuote->AskOffsetFlag);
		LOG("BidOffsetFlag [%c] ", pInputQuote->BidOffsetFlag);
		LOG("AskHedgeFlag [%c] ", pInputQuote->AskHedgeFlag);
		LOG("BidHedgeFlag [%c] ", pInputQuote->BidHedgeFlag);
		LOG("AskPrice [%.8lf] ", pInputQuote->AskPrice);
		LOG("BidPrice [%.8lf] ", pInputQuote->BidPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQuoteInsert>\n");
};

void CTraderSpi::OnRspQuoteAction(CThostFtdcInputQuoteActionField *pInputQuoteAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQuoteAction> ");
	if (pInputQuoteAction)
	{
		LOG("BrokerID [%s] ", pInputQuoteAction->BrokerID);
		LOG("InvestorID [%s] ", pInputQuoteAction->InvestorID);
		LOG("QuoteRef [%s] ", pInputQuoteAction->QuoteRef);
		LOG("ExchangeID [%s] ", pInputQuoteAction->ExchangeID);
		LOG("QuoteSysID [%s] ", pInputQuoteAction->QuoteSysID);
		LOG("UserID [%s] ", pInputQuoteAction->UserID);
		LOG("reserve1 [%s] ", pInputQuoteAction->reserve1);
		LOG("InvestUnitID [%s] ", pInputQuoteAction->InvestUnitID);
		LOG("ClientID [%s] ", pInputQuoteAction->ClientID);
		LOG("reserve2 [%s] ", pInputQuoteAction->reserve2);
		LOG("MacAddress [%s] ", pInputQuoteAction->MacAddress);
		LOG("InstrumentID [%s] ", pInputQuoteAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputQuoteAction->IPAddress);
		LOG("QuoteActionRef [%d] ", pInputQuoteAction->QuoteActionRef);
		LOG("RequestID [%d] ", pInputQuoteAction->RequestID);
		LOG("FrontID [%d] ", pInputQuoteAction->FrontID);
		LOG("SessionID [%d] ", pInputQuoteAction->SessionID);
		LOG("ActionFlag [%c] ", pInputQuoteAction->ActionFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQuoteAction>\n");
};

void CTraderSpi::OnRspBatchOrderAction(CThostFtdcInputBatchOrderActionField *pInputBatchOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspBatchOrderAction> ");
	if (pInputBatchOrderAction)
	{
		LOG("BrokerID [%s] ", pInputBatchOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pInputBatchOrderAction->InvestorID);
		LOG("ExchangeID [%s] ", pInputBatchOrderAction->ExchangeID);
		LOG("UserID [%s] ", pInputBatchOrderAction->UserID);
		LOG("InvestUnitID [%s] ", pInputBatchOrderAction->InvestUnitID);
		LOG("reserve1 [%s] ", pInputBatchOrderAction->reserve1);
		LOG("MacAddress [%s] ", pInputBatchOrderAction->MacAddress);
		LOG("IPAddress [%s] ", pInputBatchOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pInputBatchOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pInputBatchOrderAction->RequestID);
		LOG("FrontID [%d] ", pInputBatchOrderAction->FrontID);
		LOG("SessionID [%d] ", pInputBatchOrderAction->SessionID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspBatchOrderAction>\n");
};

void CTraderSpi::OnRspOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField *pInputOptionSelfClose, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspOptionSelfCloseInsert> ");
	if (pInputOptionSelfClose)
	{
		LOG("BrokerID [%s] ", pInputOptionSelfClose->BrokerID);
		LOG("InvestorID [%s] ", pInputOptionSelfClose->InvestorID);
		LOG("reserve1 [%s] ", pInputOptionSelfClose->reserve1);
		LOG("OptionSelfCloseRef [%s] ", pInputOptionSelfClose->OptionSelfCloseRef);
		LOG("UserID [%s] ", pInputOptionSelfClose->UserID);
		LOG("BusinessUnit [%s] ", pInputOptionSelfClose->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputOptionSelfClose->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputOptionSelfClose->InvestUnitID);
		LOG("AccountID [%s] ", pInputOptionSelfClose->AccountID);
		LOG("CurrencyID [%s] ", pInputOptionSelfClose->CurrencyID);
		LOG("ClientID [%s] ", pInputOptionSelfClose->ClientID);
		LOG("reserve2 [%s] ", pInputOptionSelfClose->reserve2);
		LOG("MacAddress [%s] ", pInputOptionSelfClose->MacAddress);
		LOG("InstrumentID [%s] ", pInputOptionSelfClose->InstrumentID);
		LOG("IPAddress [%s] ", pInputOptionSelfClose->IPAddress);
		LOG("Volume [%d] ", pInputOptionSelfClose->Volume);
		LOG("RequestID [%d] ", pInputOptionSelfClose->RequestID);
		LOG("HedgeFlag [%c] ", pInputOptionSelfClose->HedgeFlag);
		LOG("OptSelfCloseFlag [%c] ", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspOptionSelfCloseInsert>\n");
};

void CTraderSpi::OnRspOptionSelfCloseAction(CThostFtdcInputOptionSelfCloseActionField *pInputOptionSelfCloseAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspOptionSelfCloseAction> ");
	if (pInputOptionSelfCloseAction)
	{
		LOG("BrokerID [%s] ", pInputOptionSelfCloseAction->BrokerID);
		LOG("InvestorID [%s] ", pInputOptionSelfCloseAction->InvestorID);
		LOG("OptionSelfCloseRef [%s] ", pInputOptionSelfCloseAction->OptionSelfCloseRef);
		LOG("ExchangeID [%s] ", pInputOptionSelfCloseAction->ExchangeID);
		LOG("OptionSelfCloseSysID [%s] ", pInputOptionSelfCloseAction->OptionSelfCloseSysID);
		LOG("UserID [%s] ", pInputOptionSelfCloseAction->UserID);
		LOG("reserve1 [%s] ", pInputOptionSelfCloseAction->reserve1);
		LOG("InvestUnitID [%s] ", pInputOptionSelfCloseAction->InvestUnitID);
		LOG("reserve2 [%s] ", pInputOptionSelfCloseAction->reserve2);
		LOG("MacAddress [%s] ", pInputOptionSelfCloseAction->MacAddress);
		LOG("InstrumentID [%s] ", pInputOptionSelfCloseAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputOptionSelfCloseAction->IPAddress);
		LOG("OptionSelfCloseActionRef [%d] ", pInputOptionSelfCloseAction->OptionSelfCloseActionRef);
		LOG("RequestID [%d] ", pInputOptionSelfCloseAction->RequestID);
		LOG("FrontID [%d] ", pInputOptionSelfCloseAction->FrontID);
		LOG("SessionID [%d] ", pInputOptionSelfCloseAction->SessionID);
		LOG("ActionFlag [%c] ", pInputOptionSelfCloseAction->ActionFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspOptionSelfCloseAction>\n");
};

void CTraderSpi::OnRspCombActionInsert(CThostFtdcInputCombActionField *pInputCombAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspCombActionInsert> ");
	if (pInputCombAction)
	{
		LOG("BrokerID [%s] ", pInputCombAction->BrokerID);
		LOG("InvestorID [%s] ", pInputCombAction->InvestorID);
		LOG("reserve1 [%s] ", pInputCombAction->reserve1);
		LOG("CombActionRef [%s] ", pInputCombAction->CombActionRef);
		LOG("UserID [%s] ", pInputCombAction->UserID);
		LOG("ExchangeID [%s] ", pInputCombAction->ExchangeID);
		LOG("reserve2 [%s] ", pInputCombAction->reserve2);
		LOG("MacAddress [%s] ", pInputCombAction->MacAddress);
		LOG("InvestUnitID [%s] ", pInputCombAction->InvestUnitID);
		LOG("InstrumentID [%s] ", pInputCombAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputCombAction->IPAddress);
		LOG("Volume [%d] ", pInputCombAction->Volume);
		LOG("FrontID [%d] ", pInputCombAction->FrontID);
		LOG("SessionID [%d] ", pInputCombAction->SessionID);
		LOG("Direction [%c] ", pInputCombAction->Direction);
		LOG("CombDirection [%c] ", pInputCombAction->CombDirection);
		LOG("HedgeFlag [%c] ", pInputCombAction->HedgeFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspCombActionInsert>\n");
};

void CTraderSpi::OnRspQryOrder(CThostFtdcOrderField *pOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryOrder> ");
	if (pOrder)
	{
		LOG("BrokerID [%s] ", pOrder->BrokerID);
		LOG("InvestorID [%s] ", pOrder->InvestorID);
		LOG("reserve1 [%s] ", pOrder->reserve1);
		LOG("OrderRef [%s] ", pOrder->OrderRef);
		LOG("UserID [%s] ", pOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pOrder->BusinessUnit);
		LOG("OrderLocalID [%s] ", pOrder->OrderLocalID);
		LOG("ExchangeID [%s] ", pOrder->ExchangeID);
		LOG("ParticipantID [%s] ", pOrder->ParticipantID);
		LOG("ClientID [%s] ", pOrder->ClientID);
		LOG("reserve2 [%s] ", pOrder->reserve2);
		LOG("TraderID [%s] ", pOrder->TraderID);
		LOG("TradingDay [%s] ", pOrder->TradingDay);
		LOG("OrderSysID [%s] ", pOrder->OrderSysID);
		LOG("InsertDate [%s] ", pOrder->InsertDate);
		LOG("InsertTime [%s] ", pOrder->InsertTime);
		LOG("ActiveTime [%s] ", pOrder->ActiveTime);
		LOG("SuspendTime [%s] ", pOrder->SuspendTime);
		LOG("UpdateTime [%s] ", pOrder->UpdateTime);
		LOG("CancelTime [%s] ", pOrder->CancelTime);
		LOG("ActiveTraderID [%s] ", pOrder->ActiveTraderID);
		LOG("ClearingPartID [%s] ", pOrder->ClearingPartID);
		LOG("UserProductInfo [%s] ", pOrder->UserProductInfo);
		LOG("StatusMsg [%s] ", pOrder->StatusMsg);
		LOG("ActiveUserID [%s] ", pOrder->ActiveUserID);
		LOG("RelativeOrderSysID [%s] ", pOrder->RelativeOrderSysID);
		LOG("BranchID [%s] ", pOrder->BranchID);
		LOG("InvestUnitID [%s] ", pOrder->InvestUnitID);
		LOG("AccountID [%s] ", pOrder->AccountID);
		LOG("CurrencyID [%s] ", pOrder->CurrencyID);
		LOG("reserve3 [%s] ", pOrder->reserve3);
		LOG("MacAddress [%s] ", pOrder->MacAddress);
		LOG("InstrumentID [%s] ", pOrder->InstrumentID);
		LOG("ExchangeInstID [%s] ", pOrder->ExchangeInstID);
		LOG("IPAddress [%s] ", pOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pOrder->RequestID);
		LOG("InstallID [%d] ", pOrder->InstallID);
		LOG("NotifySequence [%d] ", pOrder->NotifySequence);
		LOG("SettlementID [%d] ", pOrder->SettlementID);
		LOG("VolumeTraded [%d] ", pOrder->VolumeTraded);
		LOG("VolumeTotal [%d] ", pOrder->VolumeTotal);
		LOG("SequenceNo [%d] ", pOrder->SequenceNo);
		LOG("FrontID [%d] ", pOrder->FrontID);
		LOG("SessionID [%d] ", pOrder->SessionID);
		LOG("UserForceClose [%d] ", pOrder->UserForceClose);
		LOG("BrokerOrderSeq [%d] ", pOrder->BrokerOrderSeq);
		LOG("ZCETotalTradedVolume [%d] ", pOrder->ZCETotalTradedVolume);
		LOG("IsSwapOrder [%d] ", pOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pOrder->OrderPriceType);
		LOG("Direction [%c] ", pOrder->Direction);
		LOG("TimeCondition [%c] ", pOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pOrder->ForceCloseReason);
		LOG("OrderSubmitStatus [%c] ", pOrder->OrderSubmitStatus);
		LOG("OrderSource [%c] ", pOrder->OrderSource);
		LOG("OrderStatus [%c] ", pOrder->OrderStatus);
		LOG("OrderType [%c] ", pOrder->OrderType);
		LOG("LimitPrice [%.8lf] ", pOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pOrder->StopPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryOrder>\n");
};

void CTraderSpi::OnRspQryTrade(CThostFtdcTradeField *pTrade, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTrade> ");
	if (pTrade)
	{
		LOG("BrokerID [%s] ", pTrade->BrokerID);
		LOG("InvestorID [%s] ", pTrade->InvestorID);
		LOG("reserve1 [%s] ", pTrade->reserve1);
		LOG("OrderRef [%s] ", pTrade->OrderRef);
		LOG("UserID [%s] ", pTrade->UserID);
		LOG("ExchangeID [%s] ", pTrade->ExchangeID);
		LOG("TradeID [%s] ", pTrade->TradeID);
		LOG("OrderSysID [%s] ", pTrade->OrderSysID);
		LOG("ParticipantID [%s] ", pTrade->ParticipantID);
		LOG("ClientID [%s] ", pTrade->ClientID);
		LOG("reserve2 [%s] ", pTrade->reserve2);
		LOG("TradeDate [%s] ", pTrade->TradeDate);
		LOG("TradeTime [%s] ", pTrade->TradeTime);
		LOG("TraderID [%s] ", pTrade->TraderID);
		LOG("OrderLocalID [%s] ", pTrade->OrderLocalID);
		LOG("ClearingPartID [%s] ", pTrade->ClearingPartID);
		LOG("BusinessUnit [%s] ", pTrade->BusinessUnit);
		LOG("TradingDay [%s] ", pTrade->TradingDay);
		LOG("InvestUnitID [%s] ", pTrade->InvestUnitID);
		LOG("InstrumentID [%s] ", pTrade->InstrumentID);
		LOG("ExchangeInstID [%s] ", pTrade->ExchangeInstID);
		LOG("Volume [%d] ", pTrade->Volume);
		LOG("SequenceNo [%d] ", pTrade->SequenceNo);
		LOG("SettlementID [%d] ", pTrade->SettlementID);
		LOG("BrokerOrderSeq [%d] ", pTrade->BrokerOrderSeq);
		LOG("Direction [%c] ", pTrade->Direction);
		LOG("TradingRole [%c] ", pTrade->TradingRole);
		LOG("OffsetFlag [%c] ", pTrade->OffsetFlag);
		LOG("HedgeFlag [%c] ", pTrade->HedgeFlag);
		LOG("TradeType [%c] ", pTrade->TradeType);
		LOG("PriceSource [%c] ", pTrade->PriceSource);
		LOG("TradeSource [%c] ", pTrade->TradeSource);
		LOG("Price [%.8lf] ", pTrade->Price);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTrade>\n");
};

void CTraderSpi::OnRspQryInvestorPosition(CThostFtdcInvestorPositionField *pInvestorPosition, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestorPosition> ");
	if (pInvestorPosition)
	{
		LOG("reserve1 [%s] ", pInvestorPosition->reserve1);
		LOG("BrokerID [%s] ", pInvestorPosition->BrokerID);
		LOG("InvestorID [%s] ", pInvestorPosition->InvestorID);
		LOG("TradingDay [%s] ", pInvestorPosition->TradingDay);
		LOG("ExchangeID [%s] ", pInvestorPosition->ExchangeID);
		LOG("InvestUnitID [%s] ", pInvestorPosition->InvestUnitID);
		LOG("InstrumentID [%s] ", pInvestorPosition->InstrumentID);
		LOG("YdPosition [%d] ", pInvestorPosition->YdPosition);
		LOG("Position [%d] ", pInvestorPosition->Position);
		LOG("LongFrozen [%d] ", pInvestorPosition->LongFrozen);
		LOG("ShortFrozen [%d] ", pInvestorPosition->ShortFrozen);
		LOG("OpenVolume [%d] ", pInvestorPosition->OpenVolume);
		LOG("CloseVolume [%d] ", pInvestorPosition->CloseVolume);
		LOG("SettlementID [%d] ", pInvestorPosition->SettlementID);
		LOG("CombPosition [%d] ", pInvestorPosition->CombPosition);
		LOG("CombLongFrozen [%d] ", pInvestorPosition->CombLongFrozen);
		LOG("CombShortFrozen [%d] ", pInvestorPosition->CombShortFrozen);
		LOG("TodayPosition [%d] ", pInvestorPosition->TodayPosition);
		LOG("StrikeFrozen [%d] ", pInvestorPosition->StrikeFrozen);
		LOG("AbandonFrozen [%d] ", pInvestorPosition->AbandonFrozen);
		LOG("YdStrikeFrozen [%d] ", pInvestorPosition->YdStrikeFrozen);
		LOG("TasPosition [%d] ", pInvestorPosition->TasPosition);
		LOG("PosiDirection [%c] ", pInvestorPosition->PosiDirection);
		LOG("HedgeFlag [%c] ", pInvestorPosition->HedgeFlag);
		LOG("PositionDate [%c] ", pInvestorPosition->PositionDate);
		LOG("LongFrozenAmount [%.8lf] ", pInvestorPosition->LongFrozenAmount);
		LOG("ShortFrozenAmount [%.8lf] ", pInvestorPosition->ShortFrozenAmount);
		LOG("OpenAmount [%.8lf] ", pInvestorPosition->OpenAmount);
		LOG("CloseAmount [%.8lf] ", pInvestorPosition->CloseAmount);
		LOG("PositionCost [%.8lf] ", pInvestorPosition->PositionCost);
		LOG("PreMargin [%.8lf] ", pInvestorPosition->PreMargin);
		LOG("UseMargin [%.8lf] ", pInvestorPosition->UseMargin);
		LOG("FrozenMargin [%.8lf] ", pInvestorPosition->FrozenMargin);
		LOG("FrozenCash [%.8lf] ", pInvestorPosition->FrozenCash);
		LOG("FrozenCommission [%.8lf] ", pInvestorPosition->FrozenCommission);
		LOG("CashIn [%.8lf] ", pInvestorPosition->CashIn);
		LOG("Commission [%.8lf] ", pInvestorPosition->Commission);
		LOG("CloseProfit [%.8lf] ", pInvestorPosition->CloseProfit);
		LOG("PositionProfit [%.8lf] ", pInvestorPosition->PositionProfit);
		LOG("PreSettlementPrice [%.8lf] ", pInvestorPosition->PreSettlementPrice);
		LOG("SettlementPrice [%.8lf] ", pInvestorPosition->SettlementPrice);
		LOG("OpenCost [%.8lf] ", pInvestorPosition->OpenCost);
		LOG("ExchangeMargin [%.8lf] ", pInvestorPosition->ExchangeMargin);
		LOG("CloseProfitByDate [%.8lf] ", pInvestorPosition->CloseProfitByDate);
		LOG("CloseProfitByTrade [%.8lf] ", pInvestorPosition->CloseProfitByTrade);
		LOG("MarginRateByMoney [%.8lf] ", pInvestorPosition->MarginRateByMoney);
		LOG("MarginRateByVolume [%.8lf] ", pInvestorPosition->MarginRateByVolume);
		LOG("StrikeFrozenAmount [%.8lf] ", pInvestorPosition->StrikeFrozenAmount);
		LOG("PositionCostOffset [%.8lf] ", pInvestorPosition->PositionCostOffset);
		LOG("TasPositionCost [%.8lf] ", pInvestorPosition->TasPositionCost);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestorPosition>\n");
};

void CTraderSpi::OnRspQryTradingAccount(CThostFtdcTradingAccountField *pTradingAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTradingAccount> ");
	if (pTradingAccount)
	{
		LOG("BrokerID [%s] ", pTradingAccount->BrokerID);
		LOG("AccountID [%s] ", pTradingAccount->AccountID);
		LOG("TradingDay [%s] ", pTradingAccount->TradingDay);
		LOG("CurrencyID [%s] ", pTradingAccount->CurrencyID);
		LOG("SettlementID [%d] ", pTradingAccount->SettlementID);
		LOG("BizType [%c] ", pTradingAccount->BizType);
		LOG("PreMortgage [%.8lf] ", pTradingAccount->PreMortgage);
		LOG("PreCredit [%.8lf] ", pTradingAccount->PreCredit);
		LOG("PreDeposit [%.8lf] ", pTradingAccount->PreDeposit);
		LOG("PreBalance [%.8lf] ", pTradingAccount->PreBalance);
		LOG("PreMargin [%.8lf] ", pTradingAccount->PreMargin);
		LOG("InterestBase [%.8lf] ", pTradingAccount->InterestBase);
		LOG("Interest [%.8lf] ", pTradingAccount->Interest);
		LOG("Deposit [%.8lf] ", pTradingAccount->Deposit);
		LOG("Withdraw [%.8lf] ", pTradingAccount->Withdraw);
		LOG("FrozenMargin [%.8lf] ", pTradingAccount->FrozenMargin);
		LOG("FrozenCash [%.8lf] ", pTradingAccount->FrozenCash);
		LOG("FrozenCommission [%.8lf] ", pTradingAccount->FrozenCommission);
		LOG("CurrMargin [%.8lf] ", pTradingAccount->CurrMargin);
		LOG("CashIn [%.8lf] ", pTradingAccount->CashIn);
		LOG("Commission [%.8lf] ", pTradingAccount->Commission);
		LOG("CloseProfit [%.8lf] ", pTradingAccount->CloseProfit);
		LOG("PositionProfit [%.8lf] ", pTradingAccount->PositionProfit);
		LOG("Balance [%.8lf] ", pTradingAccount->Balance);
		LOG("Available [%.8lf] ", pTradingAccount->Available);
		LOG("WithdrawQuota [%.8lf] ", pTradingAccount->WithdrawQuota);
		LOG("Reserve [%.8lf] ", pTradingAccount->Reserve);
		LOG("Credit [%.8lf] ", pTradingAccount->Credit);
		LOG("Mortgage [%.8lf] ", pTradingAccount->Mortgage);
		LOG("ExchangeMargin [%.8lf] ", pTradingAccount->ExchangeMargin);
		LOG("DeliveryMargin [%.8lf] ", pTradingAccount->DeliveryMargin);
		LOG("ExchangeDeliveryMargin [%.8lf] ", pTradingAccount->ExchangeDeliveryMargin);
		LOG("ReserveBalance [%.8lf] ", pTradingAccount->ReserveBalance);
		LOG("PreFundMortgageIn [%.8lf] ", pTradingAccount->PreFundMortgageIn);
		LOG("PreFundMortgageOut [%.8lf] ", pTradingAccount->PreFundMortgageOut);
		LOG("FundMortgageIn [%.8lf] ", pTradingAccount->FundMortgageIn);
		LOG("FundMortgageOut [%.8lf] ", pTradingAccount->FundMortgageOut);
		LOG("FundMortgageAvailable [%.8lf] ", pTradingAccount->FundMortgageAvailable);
		LOG("MortgageableFund [%.8lf] ", pTradingAccount->MortgageableFund);
		LOG("SpecProductMargin [%.8lf] ", pTradingAccount->SpecProductMargin);
		LOG("SpecProductFrozenMargin [%.8lf] ", pTradingAccount->SpecProductFrozenMargin);
		LOG("SpecProductCommission [%.8lf] ", pTradingAccount->SpecProductCommission);
		LOG("SpecProductFrozenCommission [%.8lf] ", pTradingAccount->SpecProductFrozenCommission);
		LOG("SpecProductPositionProfit [%.8lf] ", pTradingAccount->SpecProductPositionProfit);
		LOG("SpecProductCloseProfit [%.8lf] ", pTradingAccount->SpecProductCloseProfit);
		LOG("SpecProductPositionProfitByAlg [%.8lf] ", pTradingAccount->SpecProductPositionProfitByAlg);
		LOG("SpecProductExchangeMargin [%.8lf] ", pTradingAccount->SpecProductExchangeMargin);
		LOG("FrozenSwap [%.8lf] ", pTradingAccount->FrozenSwap);
		LOG("RemainSwap [%.8lf] ", pTradingAccount->RemainSwap);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTradingAccount>\n");
};

void CTraderSpi::OnRspQryInvestor(CThostFtdcInvestorField *pInvestor, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestor> ");
	if (pInvestor)
	{
		LOG("InvestorID [%s] ", pInvestor->InvestorID);
		LOG("BrokerID [%s] ", pInvestor->BrokerID);
		LOG("InvestorGroupID [%s] ", pInvestor->InvestorGroupID);
		LOG("InvestorName [%s] ", pInvestor->InvestorName);
		LOG("IdentifiedCardNo [%s] ", pInvestor->IdentifiedCardNo);
		LOG("Telephone [%s] ", pInvestor->Telephone);
		LOG("Address [%s] ", pInvestor->Address);
		LOG("OpenDate [%s] ", pInvestor->OpenDate);
		LOG("Mobile [%s] ", pInvestor->Mobile);
		LOG("CommModelID [%s] ", pInvestor->CommModelID);
		LOG("MarginModelID [%s] ", pInvestor->MarginModelID);
		LOG("IsActive [%d] ", pInvestor->IsActive);
		LOG("IdentifiedCardType [%c] ", pInvestor->IdentifiedCardType);
		LOG("IsOrderFreq [%c] ", pInvestor->IsOrderFreq);
		LOG("IsOpenVolLimit [%c] ", pInvestor->IsOpenVolLimit);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestor>\n");
};

void CTraderSpi::OnRspQryTradingCode(CThostFtdcTradingCodeField *pTradingCode, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTradingCode> ");
	if (pTradingCode)
	{
		LOG("InvestorID [%s] ", pTradingCode->InvestorID);
		LOG("BrokerID [%s] ", pTradingCode->BrokerID);
		LOG("ExchangeID [%s] ", pTradingCode->ExchangeID);
		LOG("ClientID [%s] ", pTradingCode->ClientID);
		LOG("BranchID [%s] ", pTradingCode->BranchID);
		LOG("InvestUnitID [%s] ", pTradingCode->InvestUnitID);
		LOG("IsActive [%d] ", pTradingCode->IsActive);
		LOG("ClientIDType [%c] ", pTradingCode->ClientIDType);
		LOG("BizType [%c] ", pTradingCode->BizType);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTradingCode>\n");
};

void CTraderSpi::OnRspQryInstrumentMarginRate(CThostFtdcInstrumentMarginRateField *pInstrumentMarginRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInstrumentMarginRate> ");
	if (pInstrumentMarginRate)
	{
		LOG("reserve1 [%s] ", pInstrumentMarginRate->reserve1);
		LOG("BrokerID [%s] ", pInstrumentMarginRate->BrokerID);
		LOG("InvestorID [%s] ", pInstrumentMarginRate->InvestorID);
		LOG("ExchangeID [%s] ", pInstrumentMarginRate->ExchangeID);
		LOG("InvestUnitID [%s] ", pInstrumentMarginRate->InvestUnitID);
		LOG("InstrumentID [%s] ", pInstrumentMarginRate->InstrumentID);
		LOG("IsRelative [%d] ", pInstrumentMarginRate->IsRelative);
		LOG("InvestorRange [%c] ", pInstrumentMarginRate->InvestorRange);
		LOG("HedgeFlag [%c] ", pInstrumentMarginRate->HedgeFlag);
		LOG("LongMarginRatioByMoney [%.8lf] ", pInstrumentMarginRate->LongMarginRatioByMoney);
		LOG("LongMarginRatioByVolume [%.8lf] ", pInstrumentMarginRate->LongMarginRatioByVolume);
		LOG("ShortMarginRatioByMoney [%.8lf] ", pInstrumentMarginRate->ShortMarginRatioByMoney);
		LOG("ShortMarginRatioByVolume [%.8lf] ", pInstrumentMarginRate->ShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInstrumentMarginRate>\n");
};

void CTraderSpi::OnRspQryInstrumentCommissionRate(CThostFtdcInstrumentCommissionRateField *pInstrumentCommissionRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInstrumentCommissionRate> ");
	if (pInstrumentCommissionRate)
	{
		LOG("reserve1 [%s] ", pInstrumentCommissionRate->reserve1);
		LOG("BrokerID [%s] ", pInstrumentCommissionRate->BrokerID);
		LOG("InvestorID [%s] ", pInstrumentCommissionRate->InvestorID);
		LOG("ExchangeID [%s] ", pInstrumentCommissionRate->ExchangeID);
		LOG("InvestUnitID [%s] ", pInstrumentCommissionRate->InvestUnitID);
		LOG("InstrumentID [%s] ", pInstrumentCommissionRate->InstrumentID);
		LOG("InvestorRange [%c] ", pInstrumentCommissionRate->InvestorRange);
		LOG("BizType [%c] ", pInstrumentCommissionRate->BizType);
		LOG("OpenRatioByMoney [%.8lf] ", pInstrumentCommissionRate->OpenRatioByMoney);
		LOG("OpenRatioByVolume [%.8lf] ", pInstrumentCommissionRate->OpenRatioByVolume);
		LOG("CloseRatioByMoney [%.8lf] ", pInstrumentCommissionRate->CloseRatioByMoney);
		LOG("CloseRatioByVolume [%.8lf] ", pInstrumentCommissionRate->CloseRatioByVolume);
		LOG("CloseTodayRatioByMoney [%.8lf] ", pInstrumentCommissionRate->CloseTodayRatioByMoney);
		LOG("CloseTodayRatioByVolume [%.8lf] ", pInstrumentCommissionRate->CloseTodayRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInstrumentCommissionRate>\n");
};

void CTraderSpi::OnRspQryExchange(CThostFtdcExchangeField *pExchange, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryExchange> ");
	if (pExchange)
	{
		LOG("ExchangeID [%s] ", pExchange->ExchangeID);
		LOG("ExchangeName [%s] ", pExchange->ExchangeName);
		LOG("ExchangeProperty [%c] ", pExchange->ExchangeProperty);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryExchange>\n");
};

void CTraderSpi::OnRspQryProduct(CThostFtdcProductField *pProduct, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryProduct> ");
	if (pProduct)
	{
		LOG("reserve1 [%s] ", pProduct->reserve1);
		LOG("ProductName [%s] ", pProduct->ProductName);
		LOG("ExchangeID [%s] ", pProduct->ExchangeID);
		LOG("TradeCurrencyID [%s] ", pProduct->TradeCurrencyID);
		LOG("reserve2 [%s] ", pProduct->reserve2);
		LOG("ProductID [%s] ", pProduct->ProductID);
		LOG("ExchangeProductID [%s] ", pProduct->ExchangeProductID);
		LOG("VolumeMultiple [%d] ", pProduct->VolumeMultiple);
		LOG("MaxMarketOrderVolume [%d] ", pProduct->MaxMarketOrderVolume);
		LOG("MinMarketOrderVolume [%d] ", pProduct->MinMarketOrderVolume);
		LOG("MaxLimitOrderVolume [%d] ", pProduct->MaxLimitOrderVolume);
		LOG("MinLimitOrderVolume [%d] ", pProduct->MinLimitOrderVolume);
		LOG("ProductClass [%c] ", pProduct->ProductClass);
		LOG("PositionType [%c] ", pProduct->PositionType);
		LOG("PositionDateType [%c] ", pProduct->PositionDateType);
		LOG("CloseDealType [%c] ", pProduct->CloseDealType);
		LOG("MortgageFundUseRange [%c] ", pProduct->MortgageFundUseRange);
		LOG("OpenLimitControlLevel [%c] ", pProduct->OpenLimitControlLevel);
		LOG("OrderFreqControlLevel [%c] ", pProduct->OrderFreqControlLevel);
		LOG("PriceTick [%.8lf] ", pProduct->PriceTick);
		LOG("UnderlyingMultiple [%.8lf] ", pProduct->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryProduct>\n");
};

void CTraderSpi::OnRspQryInstrument(CThostFtdcInstrumentField *pInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInstrument> ");
	if (pInstrument)
	{
		LOG("reserve1 [%s] ", pInstrument->reserve1);
		LOG("ExchangeID [%s] ", pInstrument->ExchangeID);
		LOG("InstrumentName [%s] ", pInstrument->InstrumentName);
		LOG("reserve2 [%s] ", pInstrument->reserve2);
		LOG("reserve3 [%s] ", pInstrument->reserve3);
		LOG("CreateDate [%s] ", pInstrument->CreateDate);
		LOG("OpenDate [%s] ", pInstrument->OpenDate);
		LOG("ExpireDate [%s] ", pInstrument->ExpireDate);
		LOG("StartDelivDate [%s] ", pInstrument->StartDelivDate);
		LOG("EndDelivDate [%s] ", pInstrument->EndDelivDate);
		LOG("reserve4 [%s] ", pInstrument->reserve4);
		LOG("InstrumentID [%s] ", pInstrument->InstrumentID);
		LOG("ExchangeInstID [%s] ", pInstrument->ExchangeInstID);
		LOG("ProductID [%s] ", pInstrument->ProductID);
		LOG("UnderlyingInstrID [%s] ", pInstrument->UnderlyingInstrID);
		LOG("DeliveryYear [%d] ", pInstrument->DeliveryYear);
		LOG("DeliveryMonth [%d] ", pInstrument->DeliveryMonth);
		LOG("MaxMarketOrderVolume [%d] ", pInstrument->MaxMarketOrderVolume);
		LOG("MinMarketOrderVolume [%d] ", pInstrument->MinMarketOrderVolume);
		LOG("MaxLimitOrderVolume [%d] ", pInstrument->MaxLimitOrderVolume);
		LOG("MinLimitOrderVolume [%d] ", pInstrument->MinLimitOrderVolume);
		LOG("VolumeMultiple [%d] ", pInstrument->VolumeMultiple);
		LOG("IsTrading [%d] ", pInstrument->IsTrading);
		LOG("ProductClass [%c] ", pInstrument->ProductClass);
		LOG("InstLifePhase [%c] ", pInstrument->InstLifePhase);
		LOG("PositionType [%c] ", pInstrument->PositionType);
		LOG("PositionDateType [%c] ", pInstrument->PositionDateType);
		LOG("MaxMarginSideAlgorithm [%c] ", pInstrument->MaxMarginSideAlgorithm);
		LOG("OptionsType [%c] ", pInstrument->OptionsType);
		LOG("CombinationType [%c] ", pInstrument->CombinationType);
		LOG("PriceTick [%.8lf] ", pInstrument->PriceTick);
		LOG("LongMarginRatio [%.8lf] ", pInstrument->LongMarginRatio);
		LOG("ShortMarginRatio [%.8lf] ", pInstrument->ShortMarginRatio);
		LOG("StrikePrice [%.8lf] ", pInstrument->StrikePrice);
		LOG("UnderlyingMultiple [%.8lf] ", pInstrument->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInstrument>\n");
};

void CTraderSpi::OnRspQryDepthMarketData(CThostFtdcDepthMarketDataField *pDepthMarketData, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryDepthMarketData> ");
	if (pDepthMarketData)
	{
		LOG("TradingDay [%s] ", pDepthMarketData->TradingDay);
		LOG("reserve1 [%s] ", pDepthMarketData->reserve1);
		LOG("ExchangeID [%s] ", pDepthMarketData->ExchangeID);
		LOG("reserve2 [%s] ", pDepthMarketData->reserve2);
		LOG("UpdateTime [%s] ", pDepthMarketData->UpdateTime);
		LOG("ActionDay [%s] ", pDepthMarketData->ActionDay);
		LOG("InstrumentID [%s] ", pDepthMarketData->InstrumentID);
		LOG("ExchangeInstID [%s] ", pDepthMarketData->ExchangeInstID);
		LOG("Volume [%d] ", pDepthMarketData->Volume);
		LOG("UpdateMillisec [%d] ", pDepthMarketData->UpdateMillisec);
		LOG("BidVolume1 [%d] ", pDepthMarketData->BidVolume1);
		LOG("AskVolume1 [%d] ", pDepthMarketData->AskVolume1);
		LOG("BidVolume2 [%d] ", pDepthMarketData->BidVolume2);
		LOG("AskVolume2 [%d] ", pDepthMarketData->AskVolume2);
		LOG("BidVolume3 [%d] ", pDepthMarketData->BidVolume3);
		LOG("AskVolume3 [%d] ", pDepthMarketData->AskVolume3);
		LOG("BidVolume4 [%d] ", pDepthMarketData->BidVolume4);
		LOG("AskVolume4 [%d] ", pDepthMarketData->AskVolume4);
		LOG("BidVolume5 [%d] ", pDepthMarketData->BidVolume5);
		LOG("AskVolume5 [%d] ", pDepthMarketData->AskVolume5);
		LOG("LastPrice [%.8lf] ", pDepthMarketData->LastPrice);
		LOG("PreSettlementPrice [%.8lf] ", pDepthMarketData->PreSettlementPrice);
		LOG("PreClosePrice [%.8lf] ", pDepthMarketData->PreClosePrice);
		LOG("PreOpenInterest [%.8lf] ", pDepthMarketData->PreOpenInterest);
		LOG("OpenPrice [%.8lf] ", pDepthMarketData->OpenPrice);
		LOG("HighestPrice [%.8lf] ", pDepthMarketData->HighestPrice);
		LOG("LowestPrice [%.8lf] ", pDepthMarketData->LowestPrice);
		LOG("Turnover [%.8lf] ", pDepthMarketData->Turnover);
		LOG("OpenInterest [%.8lf] ", pDepthMarketData->OpenInterest);
		LOG("ClosePrice [%.8lf] ", pDepthMarketData->ClosePrice);
		LOG("SettlementPrice [%.8lf] ", pDepthMarketData->SettlementPrice);
		LOG("UpperLimitPrice [%.8lf] ", pDepthMarketData->UpperLimitPrice);
		LOG("LowerLimitPrice [%.8lf] ", pDepthMarketData->LowerLimitPrice);
		LOG("PreDelta [%.8lf] ", pDepthMarketData->PreDelta);
		LOG("CurrDelta [%.8lf] ", pDepthMarketData->CurrDelta);
		LOG("BidPrice1 [%.8lf] ", pDepthMarketData->BidPrice1);
		LOG("AskPrice1 [%.8lf] ", pDepthMarketData->AskPrice1);
		LOG("BidPrice2 [%.8lf] ", pDepthMarketData->BidPrice2);
		LOG("AskPrice2 [%.8lf] ", pDepthMarketData->AskPrice2);
		LOG("BidPrice3 [%.8lf] ", pDepthMarketData->BidPrice3);
		LOG("AskPrice3 [%.8lf] ", pDepthMarketData->AskPrice3);
		LOG("BidPrice4 [%.8lf] ", pDepthMarketData->BidPrice4);
		LOG("AskPrice4 [%.8lf] ", pDepthMarketData->AskPrice4);
		LOG("BidPrice5 [%.8lf] ", pDepthMarketData->BidPrice5);
		LOG("AskPrice5 [%.8lf] ", pDepthMarketData->AskPrice5);
		LOG("AveragePrice [%.8lf] ", pDepthMarketData->AveragePrice);
		LOG("BandingUpperPrice [%.8lf] ", pDepthMarketData->BandingUpperPrice);
		LOG("BandingLowerPrice [%.8lf] ", pDepthMarketData->BandingLowerPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryDepthMarketData>\n");
};

void CTraderSpi::OnRspQryTraderOffer(CThostFtdcTraderOfferField *pTraderOffer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTraderOffer> ");
	if (pTraderOffer)
	{
		LOG("ExchangeID [%s] ", pTraderOffer->ExchangeID);
		LOG("TraderID [%s] ", pTraderOffer->TraderID);
		LOG("ParticipantID [%s] ", pTraderOffer->ParticipantID);
		LOG("Password [%s] ", pTraderOffer->Password);
		LOG("OrderLocalID [%s] ", pTraderOffer->OrderLocalID);
		LOG("ConnectRequestDate [%s] ", pTraderOffer->ConnectRequestDate);
		LOG("ConnectRequestTime [%s] ", pTraderOffer->ConnectRequestTime);
		LOG("LastReportDate [%s] ", pTraderOffer->LastReportDate);
		LOG("LastReportTime [%s] ", pTraderOffer->LastReportTime);
		LOG("ConnectDate [%s] ", pTraderOffer->ConnectDate);
		LOG("ConnectTime [%s] ", pTraderOffer->ConnectTime);
		LOG("StartDate [%s] ", pTraderOffer->StartDate);
		LOG("StartTime [%s] ", pTraderOffer->StartTime);
		LOG("TradingDay [%s] ", pTraderOffer->TradingDay);
		LOG("BrokerID [%s] ", pTraderOffer->BrokerID);
		LOG("MaxTradeID [%s] ", pTraderOffer->MaxTradeID);
		LOG("MaxOrderMessageReference [%s] ", pTraderOffer->MaxOrderMessageReference);
		LOG("InstallID [%d] ", pTraderOffer->InstallID);
		LOG("TraderConnectStatus [%c] ", pTraderOffer->TraderConnectStatus);
		LOG("OrderCancelAlg [%c] ", pTraderOffer->OrderCancelAlg);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTraderOffer>\n");
};

void CTraderSpi::OnRspQrySettlementInfo(CThostFtdcSettlementInfoField *pSettlementInfo, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySettlementInfo> ");
	if (pSettlementInfo)
	{
		LOG("TradingDay [%s] ", pSettlementInfo->TradingDay);
		LOG("BrokerID [%s] ", pSettlementInfo->BrokerID);
		LOG("InvestorID [%s] ", pSettlementInfo->InvestorID);
		LOG("Content [%s] ", pSettlementInfo->Content);
		LOG("AccountID [%s] ", pSettlementInfo->AccountID);
		LOG("CurrencyID [%s] ", pSettlementInfo->CurrencyID);
		LOG("SettlementID [%d] ", pSettlementInfo->SettlementID);
		LOG("SequenceNo [%d] ", pSettlementInfo->SequenceNo);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySettlementInfo>\n");
};

void CTraderSpi::OnRspQryTransferBank(CThostFtdcTransferBankField *pTransferBank, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTransferBank> ");
	if (pTransferBank)
	{
		LOG("BankID [%s] ", pTransferBank->BankID);
		LOG("BankBrchID [%s] ", pTransferBank->BankBrchID);
		LOG("BankName [%s] ", pTransferBank->BankName);
		LOG("IsActive [%d] ", pTransferBank->IsActive);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTransferBank>\n");
};

void CTraderSpi::OnRspQryInvestorPositionDetail(CThostFtdcInvestorPositionDetailField *pInvestorPositionDetail, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestorPositionDetail> ");
	if (pInvestorPositionDetail)
	{
		LOG("reserve1 [%s] ", pInvestorPositionDetail->reserve1);
		LOG("BrokerID [%s] ", pInvestorPositionDetail->BrokerID);
		LOG("InvestorID [%s] ", pInvestorPositionDetail->InvestorID);
		LOG("OpenDate [%s] ", pInvestorPositionDetail->OpenDate);
		LOG("TradeID [%s] ", pInvestorPositionDetail->TradeID);
		LOG("TradingDay [%s] ", pInvestorPositionDetail->TradingDay);
		LOG("reserve2 [%s] ", pInvestorPositionDetail->reserve2);
		LOG("ExchangeID [%s] ", pInvestorPositionDetail->ExchangeID);
		LOG("InvestUnitID [%s] ", pInvestorPositionDetail->InvestUnitID);
		LOG("InstrumentID [%s] ", pInvestorPositionDetail->InstrumentID);
		LOG("CombInstrumentID [%s] ", pInvestorPositionDetail->CombInstrumentID);
		LOG("Volume [%d] ", pInvestorPositionDetail->Volume);
		LOG("SettlementID [%d] ", pInvestorPositionDetail->SettlementID);
		LOG("CloseVolume [%d] ", pInvestorPositionDetail->CloseVolume);
		LOG("TimeFirstVolume [%d] ", pInvestorPositionDetail->TimeFirstVolume);
		LOG("HedgeFlag [%c] ", pInvestorPositionDetail->HedgeFlag);
		LOG("Direction [%c] ", pInvestorPositionDetail->Direction);
		LOG("TradeType [%c] ", pInvestorPositionDetail->TradeType);
		LOG("SpecPosiType [%c] ", pInvestorPositionDetail->SpecPosiType);
		LOG("OpenPrice [%.8lf] ", pInvestorPositionDetail->OpenPrice);
		LOG("CloseProfitByDate [%.8lf] ", pInvestorPositionDetail->CloseProfitByDate);
		LOG("CloseProfitByTrade [%.8lf] ", pInvestorPositionDetail->CloseProfitByTrade);
		LOG("PositionProfitByDate [%.8lf] ", pInvestorPositionDetail->PositionProfitByDate);
		LOG("PositionProfitByTrade [%.8lf] ", pInvestorPositionDetail->PositionProfitByTrade);
		LOG("Margin [%.8lf] ", pInvestorPositionDetail->Margin);
		LOG("ExchMargin [%.8lf] ", pInvestorPositionDetail->ExchMargin);
		LOG("MarginRateByMoney [%.8lf] ", pInvestorPositionDetail->MarginRateByMoney);
		LOG("MarginRateByVolume [%.8lf] ", pInvestorPositionDetail->MarginRateByVolume);
		LOG("LastSettlementPrice [%.8lf] ", pInvestorPositionDetail->LastSettlementPrice);
		LOG("SettlementPrice [%.8lf] ", pInvestorPositionDetail->SettlementPrice);
		LOG("CloseAmount [%.8lf] ", pInvestorPositionDetail->CloseAmount);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestorPositionDetail>\n");
};

void CTraderSpi::OnRspQryNotice(CThostFtdcNoticeField *pNotice, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryNotice> ");
	if (pNotice)
	{
		LOG("BrokerID [%s] ", pNotice->BrokerID);
		LOG("Content [%s] ", pNotice->Content);
		LOG("SequenceLabel [%s] ", pNotice->SequenceLabel);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryNotice>\n");
};

void CTraderSpi::OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField *pSettlementInfoConfirm, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySettlementInfoConfirm> ");
	if (pSettlementInfoConfirm)
	{
		LOG("BrokerID [%s] ", pSettlementInfoConfirm->BrokerID);
		LOG("InvestorID [%s] ", pSettlementInfoConfirm->InvestorID);
		LOG("ConfirmDate [%s] ", pSettlementInfoConfirm->ConfirmDate);
		LOG("ConfirmTime [%s] ", pSettlementInfoConfirm->ConfirmTime);
		LOG("AccountID [%s] ", pSettlementInfoConfirm->AccountID);
		LOG("CurrencyID [%s] ", pSettlementInfoConfirm->CurrencyID);
		LOG("SettlementID [%d] ", pSettlementInfoConfirm->SettlementID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySettlementInfoConfirm>\n");
};

void CTraderSpi::OnRspQryInvestorPositionCombineDetail(CThostFtdcInvestorPositionCombineDetailField *pInvestorPositionCombineDetail, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestorPositionCombineDetail> ");
	if (pInvestorPositionCombineDetail)
	{
		LOG("TradingDay [%s] ", pInvestorPositionCombineDetail->TradingDay);
		LOG("OpenDate [%s] ", pInvestorPositionCombineDetail->OpenDate);
		LOG("ExchangeID [%s] ", pInvestorPositionCombineDetail->ExchangeID);
		LOG("BrokerID [%s] ", pInvestorPositionCombineDetail->BrokerID);
		LOG("InvestorID [%s] ", pInvestorPositionCombineDetail->InvestorID);
		LOG("ComTradeID [%s] ", pInvestorPositionCombineDetail->ComTradeID);
		LOG("TradeID [%s] ", pInvestorPositionCombineDetail->TradeID);
		LOG("reserve1 [%s] ", pInvestorPositionCombineDetail->reserve1);
		LOG("reserve2 [%s] ", pInvestorPositionCombineDetail->reserve2);
		LOG("InvestUnitID [%s] ", pInvestorPositionCombineDetail->InvestUnitID);
		LOG("InstrumentID [%s] ", pInvestorPositionCombineDetail->InstrumentID);
		LOG("CombInstrumentID [%s] ", pInvestorPositionCombineDetail->CombInstrumentID);
		LOG("SettlementID [%d] ", pInvestorPositionCombineDetail->SettlementID);
		LOG("TotalAmt [%d] ", pInvestorPositionCombineDetail->TotalAmt);
		LOG("LegID [%d] ", pInvestorPositionCombineDetail->LegID);
		LOG("LegMultiple [%d] ", pInvestorPositionCombineDetail->LegMultiple);
		LOG("TradeGroupID [%d] ", pInvestorPositionCombineDetail->TradeGroupID);
		LOG("HedgeFlag [%c] ", pInvestorPositionCombineDetail->HedgeFlag);
		LOG("Direction [%c] ", pInvestorPositionCombineDetail->Direction);
		LOG("Margin [%.8lf] ", pInvestorPositionCombineDetail->Margin);
		LOG("ExchMargin [%.8lf] ", pInvestorPositionCombineDetail->ExchMargin);
		LOG("MarginRateByMoney [%.8lf] ", pInvestorPositionCombineDetail->MarginRateByMoney);
		LOG("MarginRateByVolume [%.8lf] ", pInvestorPositionCombineDetail->MarginRateByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestorPositionCombineDetail>\n");
};

void CTraderSpi::OnRspQryCFMMCTradingAccountKey(CThostFtdcCFMMCTradingAccountKeyField *pCFMMCTradingAccountKey, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryCFMMCTradingAccountKey> ");
	if (pCFMMCTradingAccountKey)
	{
		LOG("BrokerID [%s] ", pCFMMCTradingAccountKey->BrokerID);
		LOG("ParticipantID [%s] ", pCFMMCTradingAccountKey->ParticipantID);
		LOG("AccountID [%s] ", pCFMMCTradingAccountKey->AccountID);
		LOG("CurrentKey [%s] ", pCFMMCTradingAccountKey->CurrentKey);
		LOG("KeyID [%d] ", pCFMMCTradingAccountKey->KeyID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryCFMMCTradingAccountKey>\n");
};

void CTraderSpi::OnRspQryEWarrantOffset(CThostFtdcEWarrantOffsetField *pEWarrantOffset, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryEWarrantOffset> ");
	if (pEWarrantOffset)
	{
		LOG("TradingDay [%s] ", pEWarrantOffset->TradingDay);
		LOG("BrokerID [%s] ", pEWarrantOffset->BrokerID);
		LOG("InvestorID [%s] ", pEWarrantOffset->InvestorID);
		LOG("ExchangeID [%s] ", pEWarrantOffset->ExchangeID);
		LOG("reserve1 [%s] ", pEWarrantOffset->reserve1);
		LOG("InvestUnitID [%s] ", pEWarrantOffset->InvestUnitID);
		LOG("InstrumentID [%s] ", pEWarrantOffset->InstrumentID);
		LOG("Volume [%d] ", pEWarrantOffset->Volume);
		LOG("Direction [%c] ", pEWarrantOffset->Direction);
		LOG("HedgeFlag [%c] ", pEWarrantOffset->HedgeFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryEWarrantOffset>\n");
};

void CTraderSpi::OnRspQryInvestorProductGroupMargin(CThostFtdcInvestorProductGroupMarginField *pInvestorProductGroupMargin, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestorProductGroupMargin> ");
	if (pInvestorProductGroupMargin)
	{
		LOG("reserve1 [%s] ", pInvestorProductGroupMargin->reserve1);
		LOG("BrokerID [%s] ", pInvestorProductGroupMargin->BrokerID);
		LOG("InvestorID [%s] ", pInvestorProductGroupMargin->InvestorID);
		LOG("TradingDay [%s] ", pInvestorProductGroupMargin->TradingDay);
		LOG("ExchangeID [%s] ", pInvestorProductGroupMargin->ExchangeID);
		LOG("InvestUnitID [%s] ", pInvestorProductGroupMargin->InvestUnitID);
		LOG("ProductGroupID [%s] ", pInvestorProductGroupMargin->ProductGroupID);
		LOG("SettlementID [%d] ", pInvestorProductGroupMargin->SettlementID);
		LOG("HedgeFlag [%c] ", pInvestorProductGroupMargin->HedgeFlag);
		LOG("FrozenMargin [%.8lf] ", pInvestorProductGroupMargin->FrozenMargin);
		LOG("LongFrozenMargin [%.8lf] ", pInvestorProductGroupMargin->LongFrozenMargin);
		LOG("ShortFrozenMargin [%.8lf] ", pInvestorProductGroupMargin->ShortFrozenMargin);
		LOG("UseMargin [%.8lf] ", pInvestorProductGroupMargin->UseMargin);
		LOG("LongUseMargin [%.8lf] ", pInvestorProductGroupMargin->LongUseMargin);
		LOG("ShortUseMargin [%.8lf] ", pInvestorProductGroupMargin->ShortUseMargin);
		LOG("ExchMargin [%.8lf] ", pInvestorProductGroupMargin->ExchMargin);
		LOG("LongExchMargin [%.8lf] ", pInvestorProductGroupMargin->LongExchMargin);
		LOG("ShortExchMargin [%.8lf] ", pInvestorProductGroupMargin->ShortExchMargin);
		LOG("CloseProfit [%.8lf] ", pInvestorProductGroupMargin->CloseProfit);
		LOG("FrozenCommission [%.8lf] ", pInvestorProductGroupMargin->FrozenCommission);
		LOG("Commission [%.8lf] ", pInvestorProductGroupMargin->Commission);
		LOG("FrozenCash [%.8lf] ", pInvestorProductGroupMargin->FrozenCash);
		LOG("CashIn [%.8lf] ", pInvestorProductGroupMargin->CashIn);
		LOG("PositionProfit [%.8lf] ", pInvestorProductGroupMargin->PositionProfit);
		LOG("OffsetAmount [%.8lf] ", pInvestorProductGroupMargin->OffsetAmount);
		LOG("LongOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->LongOffsetAmount);
		LOG("ShortOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ShortOffsetAmount);
		LOG("ExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ExchOffsetAmount);
		LOG("LongExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->LongExchOffsetAmount);
		LOG("ShortExchOffsetAmount [%.8lf] ", pInvestorProductGroupMargin->ShortExchOffsetAmount);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestorProductGroupMargin>\n");
};

void CTraderSpi::OnRspQryExchangeMarginRate(CThostFtdcExchangeMarginRateField *pExchangeMarginRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryExchangeMarginRate> ");
	if (pExchangeMarginRate)
	{
		LOG("BrokerID [%s] ", pExchangeMarginRate->BrokerID);
		LOG("reserve1 [%s] ", pExchangeMarginRate->reserve1);
		LOG("ExchangeID [%s] ", pExchangeMarginRate->ExchangeID);
		LOG("InstrumentID [%s] ", pExchangeMarginRate->InstrumentID);
		LOG("HedgeFlag [%c] ", pExchangeMarginRate->HedgeFlag);
		LOG("LongMarginRatioByMoney [%.8lf] ", pExchangeMarginRate->LongMarginRatioByMoney);
		LOG("LongMarginRatioByVolume [%.8lf] ", pExchangeMarginRate->LongMarginRatioByVolume);
		LOG("ShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRate->ShortMarginRatioByMoney);
		LOG("ShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRate->ShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryExchangeMarginRate>\n");
};

void CTraderSpi::OnRspQryExchangeMarginRateAdjust(CThostFtdcExchangeMarginRateAdjustField *pExchangeMarginRateAdjust, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryExchangeMarginRateAdjust> ");
	if (pExchangeMarginRateAdjust)
	{
		LOG("BrokerID [%s] ", pExchangeMarginRateAdjust->BrokerID);
		LOG("reserve1 [%s] ", pExchangeMarginRateAdjust->reserve1);
		LOG("InstrumentID [%s] ", pExchangeMarginRateAdjust->InstrumentID);
		LOG("HedgeFlag [%c] ", pExchangeMarginRateAdjust->HedgeFlag);
		LOG("LongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->LongMarginRatioByMoney);
		LOG("LongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->LongMarginRatioByVolume);
		LOG("ShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ShortMarginRatioByMoney);
		LOG("ShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ShortMarginRatioByVolume);
		LOG("ExchLongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ExchLongMarginRatioByMoney);
		LOG("ExchLongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ExchLongMarginRatioByVolume);
		LOG("ExchShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->ExchShortMarginRatioByMoney);
		LOG("ExchShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->ExchShortMarginRatioByVolume);
		LOG("NoLongMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->NoLongMarginRatioByMoney);
		LOG("NoLongMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->NoLongMarginRatioByVolume);
		LOG("NoShortMarginRatioByMoney [%.8lf] ", pExchangeMarginRateAdjust->NoShortMarginRatioByMoney);
		LOG("NoShortMarginRatioByVolume [%.8lf] ", pExchangeMarginRateAdjust->NoShortMarginRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryExchangeMarginRateAdjust>\n");
};

void CTraderSpi::OnRspQryExchangeRate(CThostFtdcExchangeRateField *pExchangeRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryExchangeRate> ");
	if (pExchangeRate)
	{
		LOG("BrokerID [%s] ", pExchangeRate->BrokerID);
		LOG("FromCurrencyID [%s] ", pExchangeRate->FromCurrencyID);
		LOG("ToCurrencyID [%s] ", pExchangeRate->ToCurrencyID);
		LOG("FromCurrencyUnit [%.8lf] ", pExchangeRate->FromCurrencyUnit);
		LOG("ExchangeRate [%.8lf] ", pExchangeRate->ExchangeRate);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryExchangeRate>\n");
};

void CTraderSpi::OnRspQrySecAgentACIDMap(CThostFtdcSecAgentACIDMapField *pSecAgentACIDMap, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySecAgentACIDMap> ");
	if (pSecAgentACIDMap)
	{
		LOG("BrokerID [%s] ", pSecAgentACIDMap->BrokerID);
		LOG("UserID [%s] ", pSecAgentACIDMap->UserID);
		LOG("AccountID [%s] ", pSecAgentACIDMap->AccountID);
		LOG("CurrencyID [%s] ", pSecAgentACIDMap->CurrencyID);
		LOG("BrokerSecAgentID [%s] ", pSecAgentACIDMap->BrokerSecAgentID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySecAgentACIDMap>\n");
};

void CTraderSpi::OnRspQryProductExchRate(CThostFtdcProductExchRateField *pProductExchRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryProductExchRate> ");
	if (pProductExchRate)
	{
		LOG("reserve1 [%s] ", pProductExchRate->reserve1);
		LOG("QuoteCurrencyID [%s] ", pProductExchRate->QuoteCurrencyID);
		LOG("ExchangeID [%s] ", pProductExchRate->ExchangeID);
		LOG("ProductID [%s] ", pProductExchRate->ProductID);
		LOG("ExchangeRate [%.8lf] ", pProductExchRate->ExchangeRate);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryProductExchRate>\n");
};

void CTraderSpi::OnRspQryProductGroup(CThostFtdcProductGroupField *pProductGroup, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryProductGroup> ");
	if (pProductGroup)
	{
		LOG("reserve1 [%s] ", pProductGroup->reserve1);
		LOG("ExchangeID [%s] ", pProductGroup->ExchangeID);
		LOG("reserve2 [%s] ", pProductGroup->reserve2);
		LOG("ProductID [%s] ", pProductGroup->ProductID);
		LOG("ProductGroupID [%s] ", pProductGroup->ProductGroupID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryProductGroup>\n");
};

void CTraderSpi::OnRspQryMMInstrumentCommissionRate(CThostFtdcMMInstrumentCommissionRateField *pMMInstrumentCommissionRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryMMInstrumentCommissionRate> ");
	if (pMMInstrumentCommissionRate)
	{
		LOG("reserve1 [%s] ", pMMInstrumentCommissionRate->reserve1);
		LOG("BrokerID [%s] ", pMMInstrumentCommissionRate->BrokerID);
		LOG("InvestorID [%s] ", pMMInstrumentCommissionRate->InvestorID);
		LOG("InstrumentID [%s] ", pMMInstrumentCommissionRate->InstrumentID);
		LOG("InvestorRange [%c] ", pMMInstrumentCommissionRate->InvestorRange);
		LOG("OpenRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->OpenRatioByMoney);
		LOG("OpenRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->OpenRatioByVolume);
		LOG("CloseRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->CloseRatioByMoney);
		LOG("CloseRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->CloseRatioByVolume);
		LOG("CloseTodayRatioByMoney [%.8lf] ", pMMInstrumentCommissionRate->CloseTodayRatioByMoney);
		LOG("CloseTodayRatioByVolume [%.8lf] ", pMMInstrumentCommissionRate->CloseTodayRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryMMInstrumentCommissionRate>\n");
};

void CTraderSpi::OnRspQryMMOptionInstrCommRate(CThostFtdcMMOptionInstrCommRateField *pMMOptionInstrCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryMMOptionInstrCommRate> ");
	if (pMMOptionInstrCommRate)
	{
		LOG("reserve1 [%s] ", pMMOptionInstrCommRate->reserve1);
		LOG("BrokerID [%s] ", pMMOptionInstrCommRate->BrokerID);
		LOG("InvestorID [%s] ", pMMOptionInstrCommRate->InvestorID);
		LOG("InstrumentID [%s] ", pMMOptionInstrCommRate->InstrumentID);
		LOG("InvestorRange [%c] ", pMMOptionInstrCommRate->InvestorRange);
		LOG("OpenRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->OpenRatioByMoney);
		LOG("OpenRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->OpenRatioByVolume);
		LOG("CloseRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->CloseRatioByMoney);
		LOG("CloseRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->CloseRatioByVolume);
		LOG("CloseTodayRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->CloseTodayRatioByMoney);
		LOG("CloseTodayRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->CloseTodayRatioByVolume);
		LOG("StrikeRatioByMoney [%.8lf] ", pMMOptionInstrCommRate->StrikeRatioByMoney);
		LOG("StrikeRatioByVolume [%.8lf] ", pMMOptionInstrCommRate->StrikeRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryMMOptionInstrCommRate>\n");
};

void CTraderSpi::OnRspQryInstrumentOrderCommRate(CThostFtdcInstrumentOrderCommRateField *pInstrumentOrderCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInstrumentOrderCommRate> ");
	if (pInstrumentOrderCommRate)
	{
		LOG("reserve1 [%s] ", pInstrumentOrderCommRate->reserve1);
		LOG("BrokerID [%s] ", pInstrumentOrderCommRate->BrokerID);
		LOG("InvestorID [%s] ", pInstrumentOrderCommRate->InvestorID);
		LOG("ExchangeID [%s] ", pInstrumentOrderCommRate->ExchangeID);
		LOG("InvestUnitID [%s] ", pInstrumentOrderCommRate->InvestUnitID);
		LOG("InstrumentID [%s] ", pInstrumentOrderCommRate->InstrumentID);
		LOG("InvestorRange [%c] ", pInstrumentOrderCommRate->InvestorRange);
		LOG("HedgeFlag [%c] ", pInstrumentOrderCommRate->HedgeFlag);
		LOG("OrderCommByVolume [%.8lf] ", pInstrumentOrderCommRate->OrderCommByVolume);
		LOG("OrderActionCommByVolume [%.8lf] ", pInstrumentOrderCommRate->OrderActionCommByVolume);
		LOG("OrderCommByTrade [%.8lf] ", pInstrumentOrderCommRate->OrderCommByTrade);
		LOG("OrderActionCommByTrade [%.8lf] ", pInstrumentOrderCommRate->OrderActionCommByTrade);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInstrumentOrderCommRate>\n");
};

void CTraderSpi::OnRspQrySecAgentTradingAccount(CThostFtdcTradingAccountField *pTradingAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySecAgentTradingAccount> ");
	if (pTradingAccount)
	{
		LOG("BrokerID [%s] ", pTradingAccount->BrokerID);
		LOG("AccountID [%s] ", pTradingAccount->AccountID);
		LOG("TradingDay [%s] ", pTradingAccount->TradingDay);
		LOG("CurrencyID [%s] ", pTradingAccount->CurrencyID);
		LOG("SettlementID [%d] ", pTradingAccount->SettlementID);
		LOG("BizType [%c] ", pTradingAccount->BizType);
		LOG("PreMortgage [%.8lf] ", pTradingAccount->PreMortgage);
		LOG("PreCredit [%.8lf] ", pTradingAccount->PreCredit);
		LOG("PreDeposit [%.8lf] ", pTradingAccount->PreDeposit);
		LOG("PreBalance [%.8lf] ", pTradingAccount->PreBalance);
		LOG("PreMargin [%.8lf] ", pTradingAccount->PreMargin);
		LOG("InterestBase [%.8lf] ", pTradingAccount->InterestBase);
		LOG("Interest [%.8lf] ", pTradingAccount->Interest);
		LOG("Deposit [%.8lf] ", pTradingAccount->Deposit);
		LOG("Withdraw [%.8lf] ", pTradingAccount->Withdraw);
		LOG("FrozenMargin [%.8lf] ", pTradingAccount->FrozenMargin);
		LOG("FrozenCash [%.8lf] ", pTradingAccount->FrozenCash);
		LOG("FrozenCommission [%.8lf] ", pTradingAccount->FrozenCommission);
		LOG("CurrMargin [%.8lf] ", pTradingAccount->CurrMargin);
		LOG("CashIn [%.8lf] ", pTradingAccount->CashIn);
		LOG("Commission [%.8lf] ", pTradingAccount->Commission);
		LOG("CloseProfit [%.8lf] ", pTradingAccount->CloseProfit);
		LOG("PositionProfit [%.8lf] ", pTradingAccount->PositionProfit);
		LOG("Balance [%.8lf] ", pTradingAccount->Balance);
		LOG("Available [%.8lf] ", pTradingAccount->Available);
		LOG("WithdrawQuota [%.8lf] ", pTradingAccount->WithdrawQuota);
		LOG("Reserve [%.8lf] ", pTradingAccount->Reserve);
		LOG("Credit [%.8lf] ", pTradingAccount->Credit);
		LOG("Mortgage [%.8lf] ", pTradingAccount->Mortgage);
		LOG("ExchangeMargin [%.8lf] ", pTradingAccount->ExchangeMargin);
		LOG("DeliveryMargin [%.8lf] ", pTradingAccount->DeliveryMargin);
		LOG("ExchangeDeliveryMargin [%.8lf] ", pTradingAccount->ExchangeDeliveryMargin);
		LOG("ReserveBalance [%.8lf] ", pTradingAccount->ReserveBalance);
		LOG("PreFundMortgageIn [%.8lf] ", pTradingAccount->PreFundMortgageIn);
		LOG("PreFundMortgageOut [%.8lf] ", pTradingAccount->PreFundMortgageOut);
		LOG("FundMortgageIn [%.8lf] ", pTradingAccount->FundMortgageIn);
		LOG("FundMortgageOut [%.8lf] ", pTradingAccount->FundMortgageOut);
		LOG("FundMortgageAvailable [%.8lf] ", pTradingAccount->FundMortgageAvailable);
		LOG("MortgageableFund [%.8lf] ", pTradingAccount->MortgageableFund);
		LOG("SpecProductMargin [%.8lf] ", pTradingAccount->SpecProductMargin);
		LOG("SpecProductFrozenMargin [%.8lf] ", pTradingAccount->SpecProductFrozenMargin);
		LOG("SpecProductCommission [%.8lf] ", pTradingAccount->SpecProductCommission);
		LOG("SpecProductFrozenCommission [%.8lf] ", pTradingAccount->SpecProductFrozenCommission);
		LOG("SpecProductPositionProfit [%.8lf] ", pTradingAccount->SpecProductPositionProfit);
		LOG("SpecProductCloseProfit [%.8lf] ", pTradingAccount->SpecProductCloseProfit);
		LOG("SpecProductPositionProfitByAlg [%.8lf] ", pTradingAccount->SpecProductPositionProfitByAlg);
		LOG("SpecProductExchangeMargin [%.8lf] ", pTradingAccount->SpecProductExchangeMargin);
		LOG("FrozenSwap [%.8lf] ", pTradingAccount->FrozenSwap);
		LOG("RemainSwap [%.8lf] ", pTradingAccount->RemainSwap);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySecAgentTradingAccount>\n");
};

void CTraderSpi::OnRspQrySecAgentCheckMode(CThostFtdcSecAgentCheckModeField *pSecAgentCheckMode, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySecAgentCheckMode> ");
	if (pSecAgentCheckMode)
	{
		LOG("InvestorID [%s] ", pSecAgentCheckMode->InvestorID);
		LOG("BrokerID [%s] ", pSecAgentCheckMode->BrokerID);
		LOG("CurrencyID [%s] ", pSecAgentCheckMode->CurrencyID);
		LOG("BrokerSecAgentID [%s] ", pSecAgentCheckMode->BrokerSecAgentID);
		LOG("CheckSelfAccount [%d] ", pSecAgentCheckMode->CheckSelfAccount);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySecAgentCheckMode>\n");
};

void CTraderSpi::OnRspQrySecAgentTradeInfo(CThostFtdcSecAgentTradeInfoField *pSecAgentTradeInfo, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQrySecAgentTradeInfo> ");
	if (pSecAgentTradeInfo)
	{
		LOG("BrokerID [%s] ", pSecAgentTradeInfo->BrokerID);
		LOG("BrokerSecAgentID [%s] ", pSecAgentTradeInfo->BrokerSecAgentID);
		LOG("InvestorID [%s] ", pSecAgentTradeInfo->InvestorID);
		LOG("LongCustomerName [%s] ", pSecAgentTradeInfo->LongCustomerName);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQrySecAgentTradeInfo>\n");
};

void CTraderSpi::OnRspQryOptionInstrTradeCost(CThostFtdcOptionInstrTradeCostField *pOptionInstrTradeCost, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryOptionInstrTradeCost> ");
	if (pOptionInstrTradeCost)
	{
		LOG("BrokerID [%s] ", pOptionInstrTradeCost->BrokerID);
		LOG("InvestorID [%s] ", pOptionInstrTradeCost->InvestorID);
		LOG("reserve1 [%s] ", pOptionInstrTradeCost->reserve1);
		LOG("ExchangeID [%s] ", pOptionInstrTradeCost->ExchangeID);
		LOG("InvestUnitID [%s] ", pOptionInstrTradeCost->InvestUnitID);
		LOG("InstrumentID [%s] ", pOptionInstrTradeCost->InstrumentID);
		LOG("HedgeFlag [%c] ", pOptionInstrTradeCost->HedgeFlag);
		LOG("FixedMargin [%.8lf] ", pOptionInstrTradeCost->FixedMargin);
		LOG("MiniMargin [%.8lf] ", pOptionInstrTradeCost->MiniMargin);
		LOG("Royalty [%.8lf] ", pOptionInstrTradeCost->Royalty);
		LOG("ExchFixedMargin [%.8lf] ", pOptionInstrTradeCost->ExchFixedMargin);
		LOG("ExchMiniMargin [%.8lf] ", pOptionInstrTradeCost->ExchMiniMargin);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryOptionInstrTradeCost>\n");
};

void CTraderSpi::OnRspQryOptionInstrCommRate(CThostFtdcOptionInstrCommRateField *pOptionInstrCommRate, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryOptionInstrCommRate> ");
	if (pOptionInstrCommRate)
	{
		LOG("reserve1 [%s] ", pOptionInstrCommRate->reserve1);
		LOG("BrokerID [%s] ", pOptionInstrCommRate->BrokerID);
		LOG("InvestorID [%s] ", pOptionInstrCommRate->InvestorID);
		LOG("ExchangeID [%s] ", pOptionInstrCommRate->ExchangeID);
		LOG("InvestUnitID [%s] ", pOptionInstrCommRate->InvestUnitID);
		LOG("InstrumentID [%s] ", pOptionInstrCommRate->InstrumentID);
		LOG("InvestorRange [%c] ", pOptionInstrCommRate->InvestorRange);
		LOG("OpenRatioByMoney [%.8lf] ", pOptionInstrCommRate->OpenRatioByMoney);
		LOG("OpenRatioByVolume [%.8lf] ", pOptionInstrCommRate->OpenRatioByVolume);
		LOG("CloseRatioByMoney [%.8lf] ", pOptionInstrCommRate->CloseRatioByMoney);
		LOG("CloseRatioByVolume [%.8lf] ", pOptionInstrCommRate->CloseRatioByVolume);
		LOG("CloseTodayRatioByMoney [%.8lf] ", pOptionInstrCommRate->CloseTodayRatioByMoney);
		LOG("CloseTodayRatioByVolume [%.8lf] ", pOptionInstrCommRate->CloseTodayRatioByVolume);
		LOG("StrikeRatioByMoney [%.8lf] ", pOptionInstrCommRate->StrikeRatioByMoney);
		LOG("StrikeRatioByVolume [%.8lf] ", pOptionInstrCommRate->StrikeRatioByVolume);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryOptionInstrCommRate>\n");
};

void CTraderSpi::OnRspQryExecOrder(CThostFtdcExecOrderField *pExecOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryExecOrder> ");
	if (pExecOrder)
	{
		LOG("BrokerID [%s] ", pExecOrder->BrokerID);
		LOG("InvestorID [%s] ", pExecOrder->InvestorID);
		LOG("reserve1 [%s] ", pExecOrder->reserve1);
		LOG("ExecOrderRef [%s] ", pExecOrder->ExecOrderRef);
		LOG("UserID [%s] ", pExecOrder->UserID);
		LOG("BusinessUnit [%s] ", pExecOrder->BusinessUnit);
		LOG("ExecOrderLocalID [%s] ", pExecOrder->ExecOrderLocalID);
		LOG("ExchangeID [%s] ", pExecOrder->ExchangeID);
		LOG("ParticipantID [%s] ", pExecOrder->ParticipantID);
		LOG("ClientID [%s] ", pExecOrder->ClientID);
		LOG("reserve2 [%s] ", pExecOrder->reserve2);
		LOG("TraderID [%s] ", pExecOrder->TraderID);
		LOG("TradingDay [%s] ", pExecOrder->TradingDay);
		LOG("ExecOrderSysID [%s] ", pExecOrder->ExecOrderSysID);
		LOG("InsertDate [%s] ", pExecOrder->InsertDate);
		LOG("InsertTime [%s] ", pExecOrder->InsertTime);
		LOG("CancelTime [%s] ", pExecOrder->CancelTime);
		LOG("ClearingPartID [%s] ", pExecOrder->ClearingPartID);
		LOG("UserProductInfo [%s] ", pExecOrder->UserProductInfo);
		LOG("StatusMsg [%s] ", pExecOrder->StatusMsg);
		LOG("ActiveUserID [%s] ", pExecOrder->ActiveUserID);
		LOG("BranchID [%s] ", pExecOrder->BranchID);
		LOG("InvestUnitID [%s] ", pExecOrder->InvestUnitID);
		LOG("AccountID [%s] ", pExecOrder->AccountID);
		LOG("CurrencyID [%s] ", pExecOrder->CurrencyID);
		LOG("reserve3 [%s] ", pExecOrder->reserve3);
		LOG("MacAddress [%s] ", pExecOrder->MacAddress);
		LOG("InstrumentID [%s] ", pExecOrder->InstrumentID);
		LOG("ExchangeInstID [%s] ", pExecOrder->ExchangeInstID);
		LOG("IPAddress [%s] ", pExecOrder->IPAddress);
		LOG("Volume [%d] ", pExecOrder->Volume);
		LOG("RequestID [%d] ", pExecOrder->RequestID);
		LOG("InstallID [%d] ", pExecOrder->InstallID);
		LOG("NotifySequence [%d] ", pExecOrder->NotifySequence);
		LOG("SettlementID [%d] ", pExecOrder->SettlementID);
		LOG("SequenceNo [%d] ", pExecOrder->SequenceNo);
		LOG("FrontID [%d] ", pExecOrder->FrontID);
		LOG("SessionID [%d] ", pExecOrder->SessionID);
		LOG("BrokerExecOrderSeq [%d] ", pExecOrder->BrokerExecOrderSeq);
		LOG("OffsetFlag [%c] ", pExecOrder->OffsetFlag);
		LOG("HedgeFlag [%c] ", pExecOrder->HedgeFlag);
		LOG("ActionType [%c] ", pExecOrder->ActionType);
		LOG("PosiDirection [%c] ", pExecOrder->PosiDirection);
		LOG("ReservePositionFlag [%c] ", pExecOrder->ReservePositionFlag);
		LOG("CloseFlag [%c] ", pExecOrder->CloseFlag);
		LOG("OrderSubmitStatus [%c] ", pExecOrder->OrderSubmitStatus);
		LOG("ExecResult [%c] ", pExecOrder->ExecResult);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryExecOrder>\n");
};

void CTraderSpi::OnRspQryForQuote(CThostFtdcForQuoteField *pForQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryForQuote> ");
	if (pForQuote)
	{
		LOG("BrokerID [%s] ", pForQuote->BrokerID);
		LOG("InvestorID [%s] ", pForQuote->InvestorID);
		LOG("reserve1 [%s] ", pForQuote->reserve1);
		LOG("ForQuoteRef [%s] ", pForQuote->ForQuoteRef);
		LOG("UserID [%s] ", pForQuote->UserID);
		LOG("ForQuoteLocalID [%s] ", pForQuote->ForQuoteLocalID);
		LOG("ExchangeID [%s] ", pForQuote->ExchangeID);
		LOG("ParticipantID [%s] ", pForQuote->ParticipantID);
		LOG("ClientID [%s] ", pForQuote->ClientID);
		LOG("reserve2 [%s] ", pForQuote->reserve2);
		LOG("TraderID [%s] ", pForQuote->TraderID);
		LOG("InsertDate [%s] ", pForQuote->InsertDate);
		LOG("InsertTime [%s] ", pForQuote->InsertTime);
		LOG("StatusMsg [%s] ", pForQuote->StatusMsg);
		LOG("ActiveUserID [%s] ", pForQuote->ActiveUserID);
		LOG("InvestUnitID [%s] ", pForQuote->InvestUnitID);
		LOG("reserve3 [%s] ", pForQuote->reserve3);
		LOG("MacAddress [%s] ", pForQuote->MacAddress);
		LOG("InstrumentID [%s] ", pForQuote->InstrumentID);
		LOG("ExchangeInstID [%s] ", pForQuote->ExchangeInstID);
		LOG("IPAddress [%s] ", pForQuote->IPAddress);
		LOG("InstallID [%d] ", pForQuote->InstallID);
		LOG("FrontID [%d] ", pForQuote->FrontID);
		LOG("SessionID [%d] ", pForQuote->SessionID);
		LOG("BrokerForQutoSeq [%d] ", pForQuote->BrokerForQutoSeq);
		LOG("ForQuoteStatus [%c] ", pForQuote->ForQuoteStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryForQuote>\n");
};

void CTraderSpi::OnRspQryQuote(CThostFtdcQuoteField *pQuote, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryQuote> ");
	if (pQuote)
	{
		LOG("BrokerID [%s] ", pQuote->BrokerID);
		LOG("InvestorID [%s] ", pQuote->InvestorID);
		LOG("reserve1 [%s] ", pQuote->reserve1);
		LOG("QuoteRef [%s] ", pQuote->QuoteRef);
		LOG("UserID [%s] ", pQuote->UserID);
		LOG("BusinessUnit [%s] ", pQuote->BusinessUnit);
		LOG("QuoteLocalID [%s] ", pQuote->QuoteLocalID);
		LOG("ExchangeID [%s] ", pQuote->ExchangeID);
		LOG("ParticipantID [%s] ", pQuote->ParticipantID);
		LOG("ClientID [%s] ", pQuote->ClientID);
		LOG("reserve2 [%s] ", pQuote->reserve2);
		LOG("TraderID [%s] ", pQuote->TraderID);
		LOG("TradingDay [%s] ", pQuote->TradingDay);
		LOG("QuoteSysID [%s] ", pQuote->QuoteSysID);
		LOG("InsertDate [%s] ", pQuote->InsertDate);
		LOG("InsertTime [%s] ", pQuote->InsertTime);
		LOG("CancelTime [%s] ", pQuote->CancelTime);
		LOG("ClearingPartID [%s] ", pQuote->ClearingPartID);
		LOG("AskOrderSysID [%s] ", pQuote->AskOrderSysID);
		LOG("BidOrderSysID [%s] ", pQuote->BidOrderSysID);
		LOG("UserProductInfo [%s] ", pQuote->UserProductInfo);
		LOG("StatusMsg [%s] ", pQuote->StatusMsg);
		LOG("ActiveUserID [%s] ", pQuote->ActiveUserID);
		LOG("AskOrderRef [%s] ", pQuote->AskOrderRef);
		LOG("BidOrderRef [%s] ", pQuote->BidOrderRef);
		LOG("ForQuoteSysID [%s] ", pQuote->ForQuoteSysID);
		LOG("BranchID [%s] ", pQuote->BranchID);
		LOG("InvestUnitID [%s] ", pQuote->InvestUnitID);
		LOG("AccountID [%s] ", pQuote->AccountID);
		LOG("CurrencyID [%s] ", pQuote->CurrencyID);
		LOG("reserve3 [%s] ", pQuote->reserve3);
		LOG("MacAddress [%s] ", pQuote->MacAddress);
		LOG("InstrumentID [%s] ", pQuote->InstrumentID);
		LOG("ExchangeInstID [%s] ", pQuote->ExchangeInstID);
		LOG("IPAddress [%s] ", pQuote->IPAddress);
		LOG("ReplaceSysID [%s] ", pQuote->ReplaceSysID);
		LOG("AskVolume [%d] ", pQuote->AskVolume);
		LOG("BidVolume [%d] ", pQuote->BidVolume);
		LOG("RequestID [%d] ", pQuote->RequestID);
		LOG("InstallID [%d] ", pQuote->InstallID);
		LOG("NotifySequence [%d] ", pQuote->NotifySequence);
		LOG("SettlementID [%d] ", pQuote->SettlementID);
		LOG("SequenceNo [%d] ", pQuote->SequenceNo);
		LOG("FrontID [%d] ", pQuote->FrontID);
		LOG("SessionID [%d] ", pQuote->SessionID);
		LOG("BrokerQuoteSeq [%d] ", pQuote->BrokerQuoteSeq);
		LOG("AskOffsetFlag [%c] ", pQuote->AskOffsetFlag);
		LOG("BidOffsetFlag [%c] ", pQuote->BidOffsetFlag);
		LOG("AskHedgeFlag [%c] ", pQuote->AskHedgeFlag);
		LOG("BidHedgeFlag [%c] ", pQuote->BidHedgeFlag);
		LOG("OrderSubmitStatus [%c] ", pQuote->OrderSubmitStatus);
		LOG("QuoteStatus [%c] ", pQuote->QuoteStatus);
		LOG("AskPrice [%.8lf] ", pQuote->AskPrice);
		LOG("BidPrice [%.8lf] ", pQuote->BidPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryQuote>\n");
};

void CTraderSpi::OnRspQryOptionSelfClose(CThostFtdcOptionSelfCloseField *pOptionSelfClose, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryOptionSelfClose> ");
	if (pOptionSelfClose)
	{
		LOG("BrokerID [%s] ", pOptionSelfClose->BrokerID);
		LOG("InvestorID [%s] ", pOptionSelfClose->InvestorID);
		LOG("reserve1 [%s] ", pOptionSelfClose->reserve1);
		LOG("OptionSelfCloseRef [%s] ", pOptionSelfClose->OptionSelfCloseRef);
		LOG("UserID [%s] ", pOptionSelfClose->UserID);
		LOG("BusinessUnit [%s] ", pOptionSelfClose->BusinessUnit);
		LOG("OptionSelfCloseLocalID [%s] ", pOptionSelfClose->OptionSelfCloseLocalID);
		LOG("ExchangeID [%s] ", pOptionSelfClose->ExchangeID);
		LOG("ParticipantID [%s] ", pOptionSelfClose->ParticipantID);
		LOG("ClientID [%s] ", pOptionSelfClose->ClientID);
		LOG("reserve2 [%s] ", pOptionSelfClose->reserve2);
		LOG("TraderID [%s] ", pOptionSelfClose->TraderID);
		LOG("TradingDay [%s] ", pOptionSelfClose->TradingDay);
		LOG("OptionSelfCloseSysID [%s] ", pOptionSelfClose->OptionSelfCloseSysID);
		LOG("InsertDate [%s] ", pOptionSelfClose->InsertDate);
		LOG("InsertTime [%s] ", pOptionSelfClose->InsertTime);
		LOG("CancelTime [%s] ", pOptionSelfClose->CancelTime);
		LOG("ClearingPartID [%s] ", pOptionSelfClose->ClearingPartID);
		LOG("UserProductInfo [%s] ", pOptionSelfClose->UserProductInfo);
		LOG("StatusMsg [%s] ", pOptionSelfClose->StatusMsg);
		LOG("ActiveUserID [%s] ", pOptionSelfClose->ActiveUserID);
		LOG("BranchID [%s] ", pOptionSelfClose->BranchID);
		LOG("InvestUnitID [%s] ", pOptionSelfClose->InvestUnitID);
		LOG("AccountID [%s] ", pOptionSelfClose->AccountID);
		LOG("CurrencyID [%s] ", pOptionSelfClose->CurrencyID);
		LOG("reserve3 [%s] ", pOptionSelfClose->reserve3);
		LOG("MacAddress [%s] ", pOptionSelfClose->MacAddress);
		LOG("InstrumentID [%s] ", pOptionSelfClose->InstrumentID);
		LOG("ExchangeInstID [%s] ", pOptionSelfClose->ExchangeInstID);
		LOG("IPAddress [%s] ", pOptionSelfClose->IPAddress);
		LOG("Volume [%d] ", pOptionSelfClose->Volume);
		LOG("RequestID [%d] ", pOptionSelfClose->RequestID);
		LOG("InstallID [%d] ", pOptionSelfClose->InstallID);
		LOG("NotifySequence [%d] ", pOptionSelfClose->NotifySequence);
		LOG("SettlementID [%d] ", pOptionSelfClose->SettlementID);
		LOG("SequenceNo [%d] ", pOptionSelfClose->SequenceNo);
		LOG("FrontID [%d] ", pOptionSelfClose->FrontID);
		LOG("SessionID [%d] ", pOptionSelfClose->SessionID);
		LOG("BrokerOptionSelfCloseSeq [%d] ", pOptionSelfClose->BrokerOptionSelfCloseSeq);
		LOG("HedgeFlag [%c] ", pOptionSelfClose->HedgeFlag);
		LOG("OptSelfCloseFlag [%c] ", pOptionSelfClose->OptSelfCloseFlag);
		LOG("OrderSubmitStatus [%c] ", pOptionSelfClose->OrderSubmitStatus);
		LOG("ExecResult [%c] ", pOptionSelfClose->ExecResult);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryOptionSelfClose>\n");
};

void CTraderSpi::OnRspQryInvestUnit(CThostFtdcInvestUnitField *pInvestUnit, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryInvestUnit> ");
	if (pInvestUnit)
	{
		LOG("BrokerID [%s] ", pInvestUnit->BrokerID);
		LOG("InvestorID [%s] ", pInvestUnit->InvestorID);
		LOG("InvestUnitID [%s] ", pInvestUnit->InvestUnitID);
		LOG("InvestorUnitName [%s] ", pInvestUnit->InvestorUnitName);
		LOG("InvestorGroupID [%s] ", pInvestUnit->InvestorGroupID);
		LOG("CommModelID [%s] ", pInvestUnit->CommModelID);
		LOG("MarginModelID [%s] ", pInvestUnit->MarginModelID);
		LOG("AccountID [%s] ", pInvestUnit->AccountID);
		LOG("CurrencyID [%s] ", pInvestUnit->CurrencyID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryInvestUnit>\n");
};

void CTraderSpi::OnRspQryCombInstrumentGuard(CThostFtdcCombInstrumentGuardField *pCombInstrumentGuard, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryCombInstrumentGuard> ");
	if (pCombInstrumentGuard)
	{
		LOG("BrokerID [%s] ", pCombInstrumentGuard->BrokerID);
		LOG("reserve1 [%s] ", pCombInstrumentGuard->reserve1);
		LOG("ExchangeID [%s] ", pCombInstrumentGuard->ExchangeID);
		LOG("InstrumentID [%s] ", pCombInstrumentGuard->InstrumentID);
		LOG("GuarantRatio [%.8lf] ", pCombInstrumentGuard->GuarantRatio);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryCombInstrumentGuard>\n");
};

void CTraderSpi::OnRspQryCombAction(CThostFtdcCombActionField *pCombAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryCombAction> ");
	if (pCombAction)
	{
		LOG("BrokerID [%s] ", pCombAction->BrokerID);
		LOG("InvestorID [%s] ", pCombAction->InvestorID);
		LOG("reserve1 [%s] ", pCombAction->reserve1);
		LOG("CombActionRef [%s] ", pCombAction->CombActionRef);
		LOG("UserID [%s] ", pCombAction->UserID);
		LOG("ActionLocalID [%s] ", pCombAction->ActionLocalID);
		LOG("ExchangeID [%s] ", pCombAction->ExchangeID);
		LOG("ParticipantID [%s] ", pCombAction->ParticipantID);
		LOG("ClientID [%s] ", pCombAction->ClientID);
		LOG("reserve2 [%s] ", pCombAction->reserve2);
		LOG("TraderID [%s] ", pCombAction->TraderID);
		LOG("TradingDay [%s] ", pCombAction->TradingDay);
		LOG("UserProductInfo [%s] ", pCombAction->UserProductInfo);
		LOG("StatusMsg [%s] ", pCombAction->StatusMsg);
		LOG("reserve3 [%s] ", pCombAction->reserve3);
		LOG("MacAddress [%s] ", pCombAction->MacAddress);
		LOG("ComTradeID [%s] ", pCombAction->ComTradeID);
		LOG("BranchID [%s] ", pCombAction->BranchID);
		LOG("InvestUnitID [%s] ", pCombAction->InvestUnitID);
		LOG("InstrumentID [%s] ", pCombAction->InstrumentID);
		LOG("ExchangeInstID [%s] ", pCombAction->ExchangeInstID);
		LOG("IPAddress [%s] ", pCombAction->IPAddress);
		LOG("Volume [%d] ", pCombAction->Volume);
		LOG("InstallID [%d] ", pCombAction->InstallID);
		LOG("NotifySequence [%d] ", pCombAction->NotifySequence);
		LOG("SettlementID [%d] ", pCombAction->SettlementID);
		LOG("SequenceNo [%d] ", pCombAction->SequenceNo);
		LOG("FrontID [%d] ", pCombAction->FrontID);
		LOG("SessionID [%d] ", pCombAction->SessionID);
		LOG("Direction [%c] ", pCombAction->Direction);
		LOG("CombDirection [%c] ", pCombAction->CombDirection);
		LOG("HedgeFlag [%c] ", pCombAction->HedgeFlag);
		LOG("ActionStatus [%c] ", pCombAction->ActionStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryCombAction>\n");
};

void CTraderSpi::OnRspQryTransferSerial(CThostFtdcTransferSerialField *pTransferSerial, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTransferSerial> ");
	if (pTransferSerial)
	{
		LOG("TradeDate [%s] ", pTransferSerial->TradeDate);
		LOG("TradingDay [%s] ", pTransferSerial->TradingDay);
		LOG("TradeTime [%s] ", pTransferSerial->TradeTime);
		LOG("TradeCode [%s] ", pTransferSerial->TradeCode);
		LOG("BankID [%s] ", pTransferSerial->BankID);
		LOG("BankBranchID [%s] ", pTransferSerial->BankBranchID);
		LOG("BankAccount [%s] ", pTransferSerial->BankAccount);
		LOG("BankSerial [%s] ", pTransferSerial->BankSerial);
		LOG("BrokerID [%s] ", pTransferSerial->BrokerID);
		LOG("BrokerBranchID [%s] ", pTransferSerial->BrokerBranchID);
		LOG("AccountID [%s] ", pTransferSerial->AccountID);
		LOG("InvestorID [%s] ", pTransferSerial->InvestorID);
		LOG("IdentifiedCardNo [%s] ", pTransferSerial->IdentifiedCardNo);
		LOG("CurrencyID [%s] ", pTransferSerial->CurrencyID);
		LOG("OperatorCode [%s] ", pTransferSerial->OperatorCode);
		LOG("BankNewAccount [%s] ", pTransferSerial->BankNewAccount);
		LOG("ErrorMsg [%s] ", pTransferSerial->ErrorMsg);
		LOG("PlateSerial [%d] ", pTransferSerial->PlateSerial);
		LOG("SessionID [%d] ", pTransferSerial->SessionID);
		LOG("FutureSerial [%d] ", pTransferSerial->FutureSerial);
		LOG("ErrorID [%d] ", pTransferSerial->ErrorID);
		LOG("BankAccType [%c] ", pTransferSerial->BankAccType);
		LOG("FutureAccType [%c] ", pTransferSerial->FutureAccType);
		LOG("IdCardType [%c] ", pTransferSerial->IdCardType);
		LOG("AvailabilityFlag [%c] ", pTransferSerial->AvailabilityFlag);
		LOG("TradeAmount [%.8lf] ", pTransferSerial->TradeAmount);
		LOG("CustFee [%.8lf] ", pTransferSerial->CustFee);
		LOG("BrokerFee [%.8lf] ", pTransferSerial->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTransferSerial>\n");
};

void CTraderSpi::OnRspQryAccountregister(CThostFtdcAccountregisterField *pAccountregister, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryAccountregister> ");
	if (pAccountregister)
	{
		LOG("TradeDay [%s] ", pAccountregister->TradeDay);
		LOG("BankID [%s] ", pAccountregister->BankID);
		LOG("BankBranchID [%s] ", pAccountregister->BankBranchID);
		LOG("BankAccount [%s] ", pAccountregister->BankAccount);
		LOG("BrokerID [%s] ", pAccountregister->BrokerID);
		LOG("BrokerBranchID [%s] ", pAccountregister->BrokerBranchID);
		LOG("AccountID [%s] ", pAccountregister->AccountID);
		LOG("IdentifiedCardNo [%s] ", pAccountregister->IdentifiedCardNo);
		LOG("CustomerName [%s] ", pAccountregister->CustomerName);
		LOG("CurrencyID [%s] ", pAccountregister->CurrencyID);
		LOG("RegDate [%s] ", pAccountregister->RegDate);
		LOG("OutDate [%s] ", pAccountregister->OutDate);
		LOG("LongCustomerName [%s] ", pAccountregister->LongCustomerName);
		LOG("TID [%d] ", pAccountregister->TID);
		LOG("IdCardType [%c] ", pAccountregister->IdCardType);
		LOG("OpenOrDestroy [%c] ", pAccountregister->OpenOrDestroy);
		LOG("CustType [%c] ", pAccountregister->CustType);
		LOG("BankAccType [%c] ", pAccountregister->BankAccType);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryAccountregister>\n");
};

void CTraderSpi::OnRspError(CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspError> ");
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspError>\n");
};
void CTraderSpi::OnRtnOrder(CThostFtdcOrderField *pOrder)
{
	LOG("[%s] <OnRtnOrder> ", time_str);
	if (pOrder)
	{
		LOG("RequestID [%d] ", pOrder->RequestID);
		LOG("BrokerID [%s] ", pOrder->BrokerID);
		LOG("InvestorID [%s] ", pOrder->InvestorID);
		LOG("reserve1 [%s] ", pOrder->reserve1);
		LOG("OrderRef [%s] ", pOrder->OrderRef);
		LOG("UserID [%s] ", pOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pOrder->BusinessUnit);
		LOG("OrderLocalID [%s] ", pOrder->OrderLocalID);
		LOG("ExchangeID [%s] ", pOrder->ExchangeID);
		LOG("ParticipantID [%s] ", pOrder->ParticipantID);
		LOG("ClientID [%s] ", pOrder->ClientID);
		LOG("reserve2 [%s] ", pOrder->reserve2);
		LOG("TraderID [%s] ", pOrder->TraderID);
		LOG("TradingDay [%s] ", pOrder->TradingDay);
		LOG("OrderSysID [%s] ", pOrder->OrderSysID);
		LOG("InsertDate [%s] ", pOrder->InsertDate);
		LOG("InsertTime [%s] ", pOrder->InsertTime);
		LOG("ActiveTime [%s] ", pOrder->ActiveTime);
		LOG("SuspendTime [%s] ", pOrder->SuspendTime);
		LOG("UpdateTime [%s] ", pOrder->UpdateTime);
		LOG("CancelTime [%s] ", pOrder->CancelTime);
		LOG("ActiveTraderID [%s] ", pOrder->ActiveTraderID);
		LOG("ClearingPartID [%s] ", pOrder->ClearingPartID);
		LOG("UserProductInfo [%s] ", pOrder->UserProductInfo);
		LOG("StatusMsg [%s] ", pOrder->StatusMsg);
		LOG("ActiveUserID [%s] ", pOrder->ActiveUserID);
		LOG("RelativeOrderSysID [%s] ", pOrder->RelativeOrderSysID);
		LOG("BranchID [%s] ", pOrder->BranchID);
		LOG("InvestUnitID [%s] ", pOrder->InvestUnitID);
		LOG("AccountID [%s] ", pOrder->AccountID);
		LOG("CurrencyID [%s] ", pOrder->CurrencyID);
		LOG("reserve3 [%s] ", pOrder->reserve3);
		LOG("MacAddress [%s] ", pOrder->MacAddress);
		LOG("InstrumentID [%s] ", pOrder->InstrumentID);
		LOG("ExchangeInstID [%s] ", pOrder->ExchangeInstID);
		LOG("IPAddress [%s] ", pOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pOrder->IsAutoSuspend);
		LOG("InstallID [%d] ", pOrder->InstallID);
		LOG("NotifySequence [%d] ", pOrder->NotifySequence);
		LOG("SettlementID [%d] ", pOrder->SettlementID);
		LOG("VolumeTraded [%d] ", pOrder->VolumeTraded);
		LOG("VolumeTotal [%d] ", pOrder->VolumeTotal);
		LOG("SequenceNo [%d] ", pOrder->SequenceNo);
		LOG("FrontID [%d] ", pOrder->FrontID);
		LOG("SessionID [%d] ", pOrder->SessionID);
		LOG("UserForceClose [%d] ", pOrder->UserForceClose);
		LOG("BrokerOrderSeq [%d] ", pOrder->BrokerOrderSeq);
		LOG("ZCETotalTradedVolume [%d] ", pOrder->ZCETotalTradedVolume);
		LOG("IsSwapOrder [%d] ", pOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pOrder->OrderPriceType);
		LOG("Direction [%c] ", pOrder->Direction);
		LOG("TimeCondition [%c] ", pOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pOrder->ForceCloseReason);
		LOG("OrderSubmitStatus [%c] ", pOrder->OrderSubmitStatus);
		LOG("OrderSource [%c] ", pOrder->OrderSource);
		LOG("OrderStatus [%c] ", pOrder->OrderStatus);
		LOG("OrderType [%c] ", pOrder->OrderType);
		LOG("LimitPrice [%.8lf] ", pOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pOrder->StopPrice);
	}
	LOG("</OnRtnOrder>\n");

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
	LOG("[%s] <OnRtnTrade> ", time_str);
	if (pTrade)
	{
		LOG("OnRtnTrade, BrokerID [%s] ", pTrade->BrokerID);
		LOG("InvestorID [%s] ", pTrade->InvestorID);
		LOG("reserve1 [%s] ", pTrade->reserve1);
		LOG("OrderRef [%s] ", pTrade->OrderRef);
		LOG("UserID [%s] ", pTrade->UserID);
		LOG("ExchangeID [%s] ", pTrade->ExchangeID);
		LOG("TradeID [%s] ", pTrade->TradeID);
		LOG("OrderSysID [%s] ", pTrade->OrderSysID);
		LOG("ParticipantID [%s] ", pTrade->ParticipantID);
		LOG("ClientID [%s] ", pTrade->ClientID);
		LOG("reserve2 [%s] ", pTrade->reserve2);
		LOG("TradeDate [%s] ", pTrade->TradeDate);
		LOG("TradeTime [%s] ", pTrade->TradeTime);
		LOG("TraderID [%s] ", pTrade->TraderID);
		LOG("OrderLocalID [%s] ", pTrade->OrderLocalID);
		LOG("ClearingPartID [%s] ", pTrade->ClearingPartID);
		LOG("BusinessUnit [%s] ", pTrade->BusinessUnit);
		LOG("TradingDay [%s] ", pTrade->TradingDay);
		LOG("InvestUnitID [%s] ", pTrade->InvestUnitID);
		LOG("InstrumentID [%s] ", pTrade->InstrumentID);
		LOG("ExchangeInstID [%s] ", pTrade->ExchangeInstID);
		LOG("Volume [%d] ", pTrade->Volume);
		LOG("SequenceNo [%d] ", pTrade->SequenceNo);
		LOG("SettlementID [%d] ", pTrade->SettlementID);
		LOG("BrokerOrderSeq [%d] ", pTrade->BrokerOrderSeq);
		LOG("Direction [%c] ", pTrade->Direction);
		LOG("TradingRole [%c] ", pTrade->TradingRole);
		LOG("OffsetFlag [%c] ", pTrade->OffsetFlag);
		LOG("HedgeFlag [%c] ", pTrade->HedgeFlag);
		LOG("TradeType [%c] ", pTrade->TradeType);
		LOG("PriceSource [%c] ", pTrade->PriceSource);
		LOG("TradeSource [%c] ", pTrade->TradeSource);
		LOG("Price [%.8lf] ", pTrade->Price);
	}
	LOG("</OnRtnTrade>\n");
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
	LOG("[%s] <OnErrRtnOrderInsert> ", time_str);
	if (pInputOrder)
	{
		LOG("BrokerID [%s] ", pInputOrder->BrokerID);
		LOG("InvestorID [%s] ", pInputOrder->InvestorID);
		LOG("reserve1 [%s] ", pInputOrder->reserve1);
		LOG("OrderRef [%s] ", pInputOrder->OrderRef);
		LOG("UserID [%s] ", pInputOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pInputOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pInputOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pInputOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pInputOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputOrder->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputOrder->InvestUnitID);
		LOG("AccountID [%s] ", pInputOrder->AccountID);
		LOG("CurrencyID [%s] ", pInputOrder->CurrencyID);
		LOG("ClientID [%s] ", pInputOrder->ClientID);
		LOG("reserve2 [%s] ", pInputOrder->reserve2);
		LOG("MacAddress [%s] ", pInputOrder->MacAddress);
		LOG("InstrumentID [%s] ", pInputOrder->InstrumentID);
		LOG("IPAddress [%s] ", pInputOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pInputOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pInputOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pInputOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pInputOrder->RequestID);
		LOG("UserForceClose [%d] ", pInputOrder->UserForceClose);
		LOG("IsSwapOrder [%d] ", pInputOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pInputOrder->OrderPriceType);
		LOG("Direction [%c] ", pInputOrder->Direction);
		LOG("TimeCondition [%c] ", pInputOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pInputOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pInputOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pInputOrder->ForceCloseReason);
		LOG("LimitPrice [%.8lf] ", pInputOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pInputOrder->StopPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnOrderInsert>\n");
};
void CTraderSpi::OnErrRtnOrderAction(CThostFtdcOrderActionField *pOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("[%s] <OnErrRtnOrderAction> ", time_str);
	if (pOrderAction)
	{
		LOG("BrokerID [%s] ", pOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pOrderAction->InvestorID);
		LOG("OrderRef [%s] ", pOrderAction->OrderRef);
		LOG("ExchangeID [%s] ", pOrderAction->ExchangeID);
		LOG("OrderSysID [%s] ", pOrderAction->OrderSysID);
		LOG("ActionDate [%s] ", pOrderAction->ActionDate);
		LOG("ActionTime [%s] ", pOrderAction->ActionTime);
		LOG("TraderID [%s] ", pOrderAction->TraderID);
		LOG("OrderLocalID [%s] ", pOrderAction->OrderLocalID);
		LOG("ActionLocalID [%s] ", pOrderAction->ActionLocalID);
		LOG("ParticipantID [%s] ", pOrderAction->ParticipantID);
		LOG("ClientID [%s] ", pOrderAction->ClientID);
		LOG("BusinessUnit [%s] ", pOrderAction->BusinessUnit);
		LOG("UserID [%s] ", pOrderAction->UserID);
		LOG("StatusMsg [%s] ", pOrderAction->StatusMsg);
		LOG("reserve1 [%s] ", pOrderAction->reserve1);
		LOG("BranchID [%s] ", pOrderAction->BranchID);
		LOG("InvestUnitID [%s] ", pOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pOrderAction->reserve2);
		LOG("MacAddress [%s] ", pOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pOrderAction->RequestID);
		LOG("FrontID [%d] ", pOrderAction->FrontID);
		LOG("SessionID [%d] ", pOrderAction->SessionID);
		LOG("VolumeChange [%d] ", pOrderAction->VolumeChange);
		LOG("InstallID [%d] ", pOrderAction->InstallID);
		LOG("ActionFlag [%c] ", pOrderAction->ActionFlag);
		LOG("OrderActionStatus [%c] ", pOrderAction->OrderActionStatus);
		LOG("LimitPrice [%.8lf] ", pOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnOrderAction>\n");
};
void CTraderSpi::OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField *pInstrumentStatus)
{
	LOG("[%s] <OnRtnInstrumentStatus> ", time_str);
	if (pInstrumentStatus)
	{
		LOG("ExchangeID [%s] ", pInstrumentStatus->ExchangeID);
		LOG("reserve1 [%s] ", pInstrumentStatus->reserve1);
		LOG("SettlementGroupID [%s] ", pInstrumentStatus->SettlementGroupID);
		LOG("reserve2 [%s] ", pInstrumentStatus->reserve2);
		LOG("EnterTime [%s] ", pInstrumentStatus->EnterTime);
		LOG("ExchangeInstID [%s] ", pInstrumentStatus->ExchangeInstID);
		LOG("InstrumentID [%s] ", pInstrumentStatus->InstrumentID);
		LOG("TradingSegmentSN [%d] ", pInstrumentStatus->TradingSegmentSN);
		LOG("InstrumentStatus [%c] ", pInstrumentStatus->InstrumentStatus);
		LOG("EnterReason [%c] ", pInstrumentStatus->EnterReason);
	}
	LOG("</OnRtnInstrumentStatus>\n");
};
void CTraderSpi::OnRtnBulletin(CThostFtdcBulletinField *pBulletin)
{
	LOG("<OnRtnBulletin> ");
	if (pBulletin)
	{
		LOG("ExchangeID [%s] ", pBulletin->ExchangeID);
		LOG("TradingDay [%s] ", pBulletin->TradingDay);
		LOG("NewsType [%s] ", pBulletin->NewsType);
		LOG("SendTime [%s] ", pBulletin->SendTime);
		LOG("Abstract [%s] ", pBulletin->Abstract);
		LOG("ComeFrom [%s] ", pBulletin->ComeFrom);
		LOG("Content [%s] ", pBulletin->Content);
		LOG("URLLink [%s] ", pBulletin->URLLink);
		LOG("MarketID [%s] ", pBulletin->MarketID);
		LOG("BulletinID [%d] ", pBulletin->BulletinID);
		LOG("SequenceNo [%d] ", pBulletin->SequenceNo);
		LOG("NewsUrgency [%c] ", pBulletin->NewsUrgency);
	}
	LOG("</OnRtnBulletin>\n");
};
void CTraderSpi::OnRtnTradingNotice(CThostFtdcTradingNoticeInfoField *pTradingNoticeInfo)
{
	LOG("<OnRtnTradingNotice> ");
	if (pTradingNoticeInfo)
	{
		LOG("BrokerID [%s] ", pTradingNoticeInfo->BrokerID);
		LOG("InvestorID [%s] ", pTradingNoticeInfo->InvestorID);
		LOG("SendTime [%s] ", pTradingNoticeInfo->SendTime);
		LOG("FieldContent [%s] ", pTradingNoticeInfo->FieldContent);
		LOG("InvestUnitID [%s] ", pTradingNoticeInfo->InvestUnitID);
		LOG("SequenceNo [%d] ", pTradingNoticeInfo->SequenceNo);
		LOG("SequenceSeries [%d] ", pTradingNoticeInfo->SequenceSeries);
	}
	LOG("</OnRtnTradingNotice>\n");
};
void CTraderSpi::OnRtnErrorConditionalOrder(CThostFtdcErrorConditionalOrderField *pErrorConditionalOrder)
{
	LOG("<OnRtnErrorConditionalOrder> ");
	if (pErrorConditionalOrder)
	{
		LOG("BrokerID [%s] ", pErrorConditionalOrder->BrokerID);
		LOG("InvestorID [%s] ", pErrorConditionalOrder->InvestorID);
		LOG("reserve1 [%s] ", pErrorConditionalOrder->reserve1);
		LOG("OrderRef [%s] ", pErrorConditionalOrder->OrderRef);
		LOG("UserID [%s] ", pErrorConditionalOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pErrorConditionalOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pErrorConditionalOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pErrorConditionalOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pErrorConditionalOrder->BusinessUnit);
		LOG("OrderLocalID [%s] ", pErrorConditionalOrder->OrderLocalID);
		LOG("ExchangeID [%s] ", pErrorConditionalOrder->ExchangeID);
		LOG("ParticipantID [%s] ", pErrorConditionalOrder->ParticipantID);
		LOG("ClientID [%s] ", pErrorConditionalOrder->ClientID);
		LOG("reserve2 [%s] ", pErrorConditionalOrder->reserve2);
		LOG("TraderID [%s] ", pErrorConditionalOrder->TraderID);
		LOG("TradingDay [%s] ", pErrorConditionalOrder->TradingDay);
		LOG("OrderSysID [%s] ", pErrorConditionalOrder->OrderSysID);
		LOG("InsertDate [%s] ", pErrorConditionalOrder->InsertDate);
		LOG("InsertTime [%s] ", pErrorConditionalOrder->InsertTime);
		LOG("ActiveTime [%s] ", pErrorConditionalOrder->ActiveTime);
		LOG("SuspendTime [%s] ", pErrorConditionalOrder->SuspendTime);
		LOG("UpdateTime [%s] ", pErrorConditionalOrder->UpdateTime);
		LOG("CancelTime [%s] ", pErrorConditionalOrder->CancelTime);
		LOG("ActiveTraderID [%s] ", pErrorConditionalOrder->ActiveTraderID);
		LOG("ClearingPartID [%s] ", pErrorConditionalOrder->ClearingPartID);
		LOG("UserProductInfo [%s] ", pErrorConditionalOrder->UserProductInfo);
		LOG("StatusMsg [%s] ", pErrorConditionalOrder->StatusMsg);
		LOG("ActiveUserID [%s] ", pErrorConditionalOrder->ActiveUserID);
		LOG("RelativeOrderSysID [%s] ", pErrorConditionalOrder->RelativeOrderSysID);
		LOG("ErrorMsg [%s] ", pErrorConditionalOrder->ErrorMsg);
		LOG("BranchID [%s] ", pErrorConditionalOrder->BranchID);
		LOG("InvestUnitID [%s] ", pErrorConditionalOrder->InvestUnitID);
		LOG("AccountID [%s] ", pErrorConditionalOrder->AccountID);
		LOG("CurrencyID [%s] ", pErrorConditionalOrder->CurrencyID);
		LOG("reserve3 [%s] ", pErrorConditionalOrder->reserve3);
		LOG("MacAddress [%s] ", pErrorConditionalOrder->MacAddress);
		LOG("InstrumentID [%s] ", pErrorConditionalOrder->InstrumentID);
		LOG("ExchangeInstID [%s] ", pErrorConditionalOrder->ExchangeInstID);
		LOG("IPAddress [%s] ", pErrorConditionalOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pErrorConditionalOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pErrorConditionalOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pErrorConditionalOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pErrorConditionalOrder->RequestID);
		LOG("InstallID [%d] ", pErrorConditionalOrder->InstallID);
		LOG("NotifySequence [%d] ", pErrorConditionalOrder->NotifySequence);
		LOG("SettlementID [%d] ", pErrorConditionalOrder->SettlementID);
		LOG("VolumeTraded [%d] ", pErrorConditionalOrder->VolumeTraded);
		LOG("VolumeTotal [%d] ", pErrorConditionalOrder->VolumeTotal);
		LOG("SequenceNo [%d] ", pErrorConditionalOrder->SequenceNo);
		LOG("FrontID [%d] ", pErrorConditionalOrder->FrontID);
		LOG("SessionID [%d] ", pErrorConditionalOrder->SessionID);
		LOG("UserForceClose [%d] ", pErrorConditionalOrder->UserForceClose);
		LOG("BrokerOrderSeq [%d] ", pErrorConditionalOrder->BrokerOrderSeq);
		LOG("ZCETotalTradedVolume [%d] ", pErrorConditionalOrder->ZCETotalTradedVolume);
		LOG("ErrorID [%d] ", pErrorConditionalOrder->ErrorID);
		LOG("IsSwapOrder [%d] ", pErrorConditionalOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pErrorConditionalOrder->OrderPriceType);
		LOG("Direction [%c] ", pErrorConditionalOrder->Direction);
		LOG("TimeCondition [%c] ", pErrorConditionalOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pErrorConditionalOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pErrorConditionalOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pErrorConditionalOrder->ForceCloseReason);
		LOG("OrderSubmitStatus [%c] ", pErrorConditionalOrder->OrderSubmitStatus);
		LOG("OrderSource [%c] ", pErrorConditionalOrder->OrderSource);
		LOG("OrderStatus [%c] ", pErrorConditionalOrder->OrderStatus);
		LOG("OrderType [%c] ", pErrorConditionalOrder->OrderType);
		LOG("LimitPrice [%.8lf] ", pErrorConditionalOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pErrorConditionalOrder->StopPrice);
	}
	LOG("</OnRtnErrorConditionalOrder>\n");
};
void CTraderSpi::OnRtnExecOrder(CThostFtdcExecOrderField *pExecOrder)
{
	LOG("<OnRtnExecOrder> ");
	if (pExecOrder)
	{
		LOG("BrokerID [%s] ", pExecOrder->BrokerID);
		LOG("InvestorID [%s] ", pExecOrder->InvestorID);
		LOG("reserve1 [%s] ", pExecOrder->reserve1);
		LOG("ExecOrderRef [%s] ", pExecOrder->ExecOrderRef);
		LOG("UserID [%s] ", pExecOrder->UserID);
		LOG("BusinessUnit [%s] ", pExecOrder->BusinessUnit);
		LOG("ExecOrderLocalID [%s] ", pExecOrder->ExecOrderLocalID);
		LOG("ExchangeID [%s] ", pExecOrder->ExchangeID);
		LOG("ParticipantID [%s] ", pExecOrder->ParticipantID);
		LOG("ClientID [%s] ", pExecOrder->ClientID);
		LOG("reserve2 [%s] ", pExecOrder->reserve2);
		LOG("TraderID [%s] ", pExecOrder->TraderID);
		LOG("TradingDay [%s] ", pExecOrder->TradingDay);
		LOG("ExecOrderSysID [%s] ", pExecOrder->ExecOrderSysID);
		LOG("InsertDate [%s] ", pExecOrder->InsertDate);
		LOG("InsertTime [%s] ", pExecOrder->InsertTime);
		LOG("CancelTime [%s] ", pExecOrder->CancelTime);
		LOG("ClearingPartID [%s] ", pExecOrder->ClearingPartID);
		LOG("UserProductInfo [%s] ", pExecOrder->UserProductInfo);
		LOG("StatusMsg [%s] ", pExecOrder->StatusMsg);
		LOG("ActiveUserID [%s] ", pExecOrder->ActiveUserID);
		LOG("BranchID [%s] ", pExecOrder->BranchID);
		LOG("InvestUnitID [%s] ", pExecOrder->InvestUnitID);
		LOG("AccountID [%s] ", pExecOrder->AccountID);
		LOG("CurrencyID [%s] ", pExecOrder->CurrencyID);
		LOG("reserve3 [%s] ", pExecOrder->reserve3);
		LOG("MacAddress [%s] ", pExecOrder->MacAddress);
		LOG("InstrumentID [%s] ", pExecOrder->InstrumentID);
		LOG("ExchangeInstID [%s] ", pExecOrder->ExchangeInstID);
		LOG("IPAddress [%s] ", pExecOrder->IPAddress);
		LOG("Volume [%d] ", pExecOrder->Volume);
		LOG("RequestID [%d] ", pExecOrder->RequestID);
		LOG("InstallID [%d] ", pExecOrder->InstallID);
		LOG("NotifySequence [%d] ", pExecOrder->NotifySequence);
		LOG("SettlementID [%d] ", pExecOrder->SettlementID);
		LOG("SequenceNo [%d] ", pExecOrder->SequenceNo);
		LOG("FrontID [%d] ", pExecOrder->FrontID);
		LOG("SessionID [%d] ", pExecOrder->SessionID);
		LOG("BrokerExecOrderSeq [%d] ", pExecOrder->BrokerExecOrderSeq);
		LOG("OffsetFlag [%c] ", pExecOrder->OffsetFlag);
		LOG("HedgeFlag [%c] ", pExecOrder->HedgeFlag);
		LOG("ActionType [%c] ", pExecOrder->ActionType);
		LOG("PosiDirection [%c] ", pExecOrder->PosiDirection);
		LOG("ReservePositionFlag [%c] ", pExecOrder->ReservePositionFlag);
		LOG("CloseFlag [%c] ", pExecOrder->CloseFlag);
		LOG("OrderSubmitStatus [%c] ", pExecOrder->OrderSubmitStatus);
		LOG("ExecResult [%c] ", pExecOrder->ExecResult);
	}
	LOG("</OnRtnExecOrder>\n");
};
void CTraderSpi::OnErrRtnExecOrderInsert(CThostFtdcInputExecOrderField *pInputExecOrder, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnExecOrderInsert> ");
	if (pInputExecOrder)
	{
		LOG("BrokerID [%s] ", pInputExecOrder->BrokerID);
		LOG("InvestorID [%s] ", pInputExecOrder->InvestorID);
		LOG("reserve1 [%s] ", pInputExecOrder->reserve1);
		LOG("ExecOrderRef [%s] ", pInputExecOrder->ExecOrderRef);
		LOG("UserID [%s] ", pInputExecOrder->UserID);
		LOG("BusinessUnit [%s] ", pInputExecOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputExecOrder->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputExecOrder->InvestUnitID);
		LOG("AccountID [%s] ", pInputExecOrder->AccountID);
		LOG("CurrencyID [%s] ", pInputExecOrder->CurrencyID);
		LOG("ClientID [%s] ", pInputExecOrder->ClientID);
		LOG("reserve2 [%s] ", pInputExecOrder->reserve2);
		LOG("MacAddress [%s] ", pInputExecOrder->MacAddress);
		LOG("InstrumentID [%s] ", pInputExecOrder->InstrumentID);
		LOG("IPAddress [%s] ", pInputExecOrder->IPAddress);
		LOG("Volume [%d] ", pInputExecOrder->Volume);
		LOG("RequestID [%d] ", pInputExecOrder->RequestID);
		LOG("OffsetFlag [%c] ", pInputExecOrder->OffsetFlag);
		LOG("HedgeFlag [%c] ", pInputExecOrder->HedgeFlag);
		LOG("ActionType [%c] ", pInputExecOrder->ActionType);
		LOG("PosiDirection [%c] ", pInputExecOrder->PosiDirection);
		LOG("ReservePositionFlag [%c] ", pInputExecOrder->ReservePositionFlag);
		LOG("CloseFlag [%c] ", pInputExecOrder->CloseFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnExecOrderInsert>\n");
};
void CTraderSpi::OnErrRtnExecOrderAction(CThostFtdcExecOrderActionField *pExecOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnExecOrderAction> ");
	if (pExecOrderAction)
	{
		LOG("BrokerID [%s] ", pExecOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pExecOrderAction->InvestorID);
		LOG("ExecOrderRef [%s] ", pExecOrderAction->ExecOrderRef);
		LOG("ExchangeID [%s] ", pExecOrderAction->ExchangeID);
		LOG("ExecOrderSysID [%s] ", pExecOrderAction->ExecOrderSysID);
		LOG("ActionDate [%s] ", pExecOrderAction->ActionDate);
		LOG("ActionTime [%s] ", pExecOrderAction->ActionTime);
		LOG("TraderID [%s] ", pExecOrderAction->TraderID);
		LOG("ExecOrderLocalID [%s] ", pExecOrderAction->ExecOrderLocalID);
		LOG("ActionLocalID [%s] ", pExecOrderAction->ActionLocalID);
		LOG("ParticipantID [%s] ", pExecOrderAction->ParticipantID);
		LOG("ClientID [%s] ", pExecOrderAction->ClientID);
		LOG("BusinessUnit [%s] ", pExecOrderAction->BusinessUnit);
		LOG("UserID [%s] ", pExecOrderAction->UserID);
		LOG("StatusMsg [%s] ", pExecOrderAction->StatusMsg);
		LOG("reserve1 [%s] ", pExecOrderAction->reserve1);
		LOG("BranchID [%s] ", pExecOrderAction->BranchID);
		LOG("InvestUnitID [%s] ", pExecOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pExecOrderAction->reserve2);
		LOG("MacAddress [%s] ", pExecOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pExecOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pExecOrderAction->IPAddress);
		LOG("ExecOrderActionRef [%d] ", pExecOrderAction->ExecOrderActionRef);
		LOG("RequestID [%d] ", pExecOrderAction->RequestID);
		LOG("FrontID [%d] ", pExecOrderAction->FrontID);
		LOG("SessionID [%d] ", pExecOrderAction->SessionID);
		LOG("InstallID [%d] ", pExecOrderAction->InstallID);
		LOG("ActionFlag [%c] ", pExecOrderAction->ActionFlag);
		LOG("OrderActionStatus [%c] ", pExecOrderAction->OrderActionStatus);
		LOG("ActionType [%c] ", pExecOrderAction->ActionType);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnExecOrderAction>\n");
};
void CTraderSpi::OnErrRtnForQuoteInsert(CThostFtdcInputForQuoteField *pInputForQuote, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnForQuoteInsert> ");
	if (pInputForQuote)
	{
		LOG("BrokerID [%s] ", pInputForQuote->BrokerID);
		LOG("InvestorID [%s] ", pInputForQuote->InvestorID);
		LOG("reserve1 [%s] ", pInputForQuote->reserve1);
		LOG("ForQuoteRef [%s] ", pInputForQuote->ForQuoteRef);
		LOG("UserID [%s] ", pInputForQuote->UserID);
		LOG("ExchangeID [%s] ", pInputForQuote->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputForQuote->InvestUnitID);
		LOG("reserve2 [%s] ", pInputForQuote->reserve2);
		LOG("MacAddress [%s] ", pInputForQuote->MacAddress);
		LOG("InstrumentID [%s] ", pInputForQuote->InstrumentID);
		LOG("IPAddress [%s] ", pInputForQuote->IPAddress);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnForQuoteInsert>\n");
};
void CTraderSpi::OnRtnQuote(CThostFtdcQuoteField *pQuote)
{
	LOG("<OnRtnQuote> ");
	if (pQuote)
	{
		LOG("BrokerID [%s] ", pQuote->BrokerID);
		LOG("InvestorID [%s] ", pQuote->InvestorID);
		LOG("reserve1 [%s] ", pQuote->reserve1);
		LOG("QuoteRef [%s] ", pQuote->QuoteRef);
		LOG("UserID [%s] ", pQuote->UserID);
		LOG("BusinessUnit [%s] ", pQuote->BusinessUnit);
		LOG("QuoteLocalID [%s] ", pQuote->QuoteLocalID);
		LOG("ExchangeID [%s] ", pQuote->ExchangeID);
		LOG("ParticipantID [%s] ", pQuote->ParticipantID);
		LOG("ClientID [%s] ", pQuote->ClientID);
		LOG("reserve2 [%s] ", pQuote->reserve2);
		LOG("TraderID [%s] ", pQuote->TraderID);
		LOG("TradingDay [%s] ", pQuote->TradingDay);
		LOG("QuoteSysID [%s] ", pQuote->QuoteSysID);
		LOG("InsertDate [%s] ", pQuote->InsertDate);
		LOG("InsertTime [%s] ", pQuote->InsertTime);
		LOG("CancelTime [%s] ", pQuote->CancelTime);
		LOG("ClearingPartID [%s] ", pQuote->ClearingPartID);
		LOG("AskOrderSysID [%s] ", pQuote->AskOrderSysID);
		LOG("BidOrderSysID [%s] ", pQuote->BidOrderSysID);
		LOG("UserProductInfo [%s] ", pQuote->UserProductInfo);
		LOG("StatusMsg [%s] ", pQuote->StatusMsg);
		LOG("ActiveUserID [%s] ", pQuote->ActiveUserID);
		LOG("AskOrderRef [%s] ", pQuote->AskOrderRef);
		LOG("BidOrderRef [%s] ", pQuote->BidOrderRef);
		LOG("ForQuoteSysID [%s] ", pQuote->ForQuoteSysID);
		LOG("BranchID [%s] ", pQuote->BranchID);
		LOG("InvestUnitID [%s] ", pQuote->InvestUnitID);
		LOG("AccountID [%s] ", pQuote->AccountID);
		LOG("CurrencyID [%s] ", pQuote->CurrencyID);
		LOG("reserve3 [%s] ", pQuote->reserve3);
		LOG("MacAddress [%s] ", pQuote->MacAddress);
		LOG("InstrumentID [%s] ", pQuote->InstrumentID);
		LOG("ExchangeInstID [%s] ", pQuote->ExchangeInstID);
		LOG("IPAddress [%s] ", pQuote->IPAddress);
		LOG("ReplaceSysID [%s] ", pQuote->ReplaceSysID);
		LOG("AskVolume [%d] ", pQuote->AskVolume);
		LOG("BidVolume [%d] ", pQuote->BidVolume);
		LOG("RequestID [%d] ", pQuote->RequestID);
		LOG("InstallID [%d] ", pQuote->InstallID);
		LOG("NotifySequence [%d] ", pQuote->NotifySequence);
		LOG("SettlementID [%d] ", pQuote->SettlementID);
		LOG("SequenceNo [%d] ", pQuote->SequenceNo);
		LOG("FrontID [%d] ", pQuote->FrontID);
		LOG("SessionID [%d] ", pQuote->SessionID);
		LOG("BrokerQuoteSeq [%d] ", pQuote->BrokerQuoteSeq);
		LOG("AskOffsetFlag [%c] ", pQuote->AskOffsetFlag);
		LOG("BidOffsetFlag [%c] ", pQuote->BidOffsetFlag);
		LOG("AskHedgeFlag [%c] ", pQuote->AskHedgeFlag);
		LOG("BidHedgeFlag [%c] ", pQuote->BidHedgeFlag);
		LOG("OrderSubmitStatus [%c] ", pQuote->OrderSubmitStatus);
		LOG("QuoteStatus [%c] ", pQuote->QuoteStatus);
		LOG("AskPrice [%.8lf] ", pQuote->AskPrice);
		LOG("BidPrice [%.8lf] ", pQuote->BidPrice);
	}
	LOG("</OnRtnQuote>\n");
};
void CTraderSpi::OnErrRtnQuoteInsert(CThostFtdcInputQuoteField *pInputQuote, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnQuoteInsert> ");
	if (pInputQuote)
	{
		LOG("BrokerID [%s] ", pInputQuote->BrokerID);
		LOG("InvestorID [%s] ", pInputQuote->InvestorID);
		LOG("reserve1 [%s] ", pInputQuote->reserve1);
		LOG("QuoteRef [%s] ", pInputQuote->QuoteRef);
		LOG("UserID [%s] ", pInputQuote->UserID);
		LOG("BusinessUnit [%s] ", pInputQuote->BusinessUnit);
		LOG("AskOrderRef [%s] ", pInputQuote->AskOrderRef);
		LOG("BidOrderRef [%s] ", pInputQuote->BidOrderRef);
		LOG("ForQuoteSysID [%s] ", pInputQuote->ForQuoteSysID);
		LOG("ExchangeID [%s] ", pInputQuote->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputQuote->InvestUnitID);
		LOG("ClientID [%s] ", pInputQuote->ClientID);
		LOG("reserve2 [%s] ", pInputQuote->reserve2);
		LOG("MacAddress [%s] ", pInputQuote->MacAddress);
		LOG("InstrumentID [%s] ", pInputQuote->InstrumentID);
		LOG("IPAddress [%s] ", pInputQuote->IPAddress);
		LOG("ReplaceSysID [%s] ", pInputQuote->ReplaceSysID);
		LOG("AskVolume [%d] ", pInputQuote->AskVolume);
		LOG("BidVolume [%d] ", pInputQuote->BidVolume);
		LOG("RequestID [%d] ", pInputQuote->RequestID);
		LOG("AskOffsetFlag [%c] ", pInputQuote->AskOffsetFlag);
		LOG("BidOffsetFlag [%c] ", pInputQuote->BidOffsetFlag);
		LOG("AskHedgeFlag [%c] ", pInputQuote->AskHedgeFlag);
		LOG("BidHedgeFlag [%c] ", pInputQuote->BidHedgeFlag);
		LOG("AskPrice [%.8lf] ", pInputQuote->AskPrice);
		LOG("BidPrice [%.8lf] ", pInputQuote->BidPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnQuoteInsert>\n");
};
void CTraderSpi::OnErrRtnQuoteAction(CThostFtdcQuoteActionField *pQuoteAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnQuoteAction> ");
	if (pQuoteAction)
	{
		LOG("BrokerID [%s] ", pQuoteAction->BrokerID);
		LOG("InvestorID [%s] ", pQuoteAction->InvestorID);
		LOG("QuoteRef [%s] ", pQuoteAction->QuoteRef);
		LOG("ExchangeID [%s] ", pQuoteAction->ExchangeID);
		LOG("QuoteSysID [%s] ", pQuoteAction->QuoteSysID);
		LOG("ActionDate [%s] ", pQuoteAction->ActionDate);
		LOG("ActionTime [%s] ", pQuoteAction->ActionTime);
		LOG("TraderID [%s] ", pQuoteAction->TraderID);
		LOG("QuoteLocalID [%s] ", pQuoteAction->QuoteLocalID);
		LOG("ActionLocalID [%s] ", pQuoteAction->ActionLocalID);
		LOG("ParticipantID [%s] ", pQuoteAction->ParticipantID);
		LOG("ClientID [%s] ", pQuoteAction->ClientID);
		LOG("BusinessUnit [%s] ", pQuoteAction->BusinessUnit);
		LOG("UserID [%s] ", pQuoteAction->UserID);
		LOG("StatusMsg [%s] ", pQuoteAction->StatusMsg);
		LOG("reserve1 [%s] ", pQuoteAction->reserve1);
		LOG("BranchID [%s] ", pQuoteAction->BranchID);
		LOG("InvestUnitID [%s] ", pQuoteAction->InvestUnitID);
		LOG("reserve2 [%s] ", pQuoteAction->reserve2);
		LOG("MacAddress [%s] ", pQuoteAction->MacAddress);
		LOG("InstrumentID [%s] ", pQuoteAction->InstrumentID);
		LOG("IPAddress [%s] ", pQuoteAction->IPAddress);
		LOG("QuoteActionRef [%d] ", pQuoteAction->QuoteActionRef);
		LOG("RequestID [%d] ", pQuoteAction->RequestID);
		LOG("FrontID [%d] ", pQuoteAction->FrontID);
		LOG("SessionID [%d] ", pQuoteAction->SessionID);
		LOG("InstallID [%d] ", pQuoteAction->InstallID);
		LOG("ActionFlag [%c] ", pQuoteAction->ActionFlag);
		LOG("OrderActionStatus [%c] ", pQuoteAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnQuoteAction>\n");
};
void CTraderSpi::OnRtnForQuoteRsp(CThostFtdcForQuoteRspField *pForQuoteRsp)
{
	LOG("<OnRtnForQuoteRsp> ");
	if (pForQuoteRsp)
	{
		LOG("TradingDay [%s] ", pForQuoteRsp->TradingDay);
		LOG("reserve1 [%s] ", pForQuoteRsp->reserve1);
		LOG("ForQuoteSysID [%s] ", pForQuoteRsp->ForQuoteSysID);
		LOG("ForQuoteTime [%s] ", pForQuoteRsp->ForQuoteTime);
		LOG("ActionDay [%s] ", pForQuoteRsp->ActionDay);
		LOG("ExchangeID [%s] ", pForQuoteRsp->ExchangeID);
		LOG("InstrumentID [%s] ", pForQuoteRsp->InstrumentID);
	}
	LOG("</OnRtnForQuoteRsp>\n");
};
void CTraderSpi::OnRtnCFMMCTradingAccountToken(CThostFtdcCFMMCTradingAccountTokenField *pCFMMCTradingAccountToken)
{
	LOG("<OnRtnCFMMCTradingAccountToken> ");
	if (pCFMMCTradingAccountToken)
	{
		LOG("BrokerID [%s] ", pCFMMCTradingAccountToken->BrokerID);
		LOG("ParticipantID [%s] ", pCFMMCTradingAccountToken->ParticipantID);
		LOG("AccountID [%s] ", pCFMMCTradingAccountToken->AccountID);
		LOG("Token [%s] ", pCFMMCTradingAccountToken->Token);
		LOG("KeyID [%d] ", pCFMMCTradingAccountToken->KeyID);
	}
	LOG("</OnRtnCFMMCTradingAccountToken>\n");
};
void CTraderSpi::OnErrRtnBatchOrderAction(CThostFtdcBatchOrderActionField *pBatchOrderAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnBatchOrderAction> ");
	if (pBatchOrderAction)
	{
		LOG("BrokerID [%s] ", pBatchOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pBatchOrderAction->InvestorID);
		LOG("ExchangeID [%s] ", pBatchOrderAction->ExchangeID);
		LOG("ActionDate [%s] ", pBatchOrderAction->ActionDate);
		LOG("ActionTime [%s] ", pBatchOrderAction->ActionTime);
		LOG("TraderID [%s] ", pBatchOrderAction->TraderID);
		LOG("ActionLocalID [%s] ", pBatchOrderAction->ActionLocalID);
		LOG("ParticipantID [%s] ", pBatchOrderAction->ParticipantID);
		LOG("ClientID [%s] ", pBatchOrderAction->ClientID);
		LOG("BusinessUnit [%s] ", pBatchOrderAction->BusinessUnit);
		LOG("UserID [%s] ", pBatchOrderAction->UserID);
		LOG("StatusMsg [%s] ", pBatchOrderAction->StatusMsg);
		LOG("InvestUnitID [%s] ", pBatchOrderAction->InvestUnitID);
		LOG("reserve1 [%s] ", pBatchOrderAction->reserve1);
		LOG("MacAddress [%s] ", pBatchOrderAction->MacAddress);
		LOG("IPAddress [%s] ", pBatchOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pBatchOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pBatchOrderAction->RequestID);
		LOG("FrontID [%d] ", pBatchOrderAction->FrontID);
		LOG("SessionID [%d] ", pBatchOrderAction->SessionID);
		LOG("InstallID [%d] ", pBatchOrderAction->InstallID);
		LOG("OrderActionStatus [%c] ", pBatchOrderAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnBatchOrderAction>\n");
};
void CTraderSpi::OnRtnOptionSelfClose(CThostFtdcOptionSelfCloseField *pOptionSelfClose)
{
	LOG("<OnRtnOptionSelfClose> ");
	if (pOptionSelfClose)
	{
		LOG("BrokerID [%s] ", pOptionSelfClose->BrokerID);
		LOG("InvestorID [%s] ", pOptionSelfClose->InvestorID);
		LOG("reserve1 [%s] ", pOptionSelfClose->reserve1);
		LOG("OptionSelfCloseRef [%s] ", pOptionSelfClose->OptionSelfCloseRef);
		LOG("UserID [%s] ", pOptionSelfClose->UserID);
		LOG("BusinessUnit [%s] ", pOptionSelfClose->BusinessUnit);
		LOG("OptionSelfCloseLocalID [%s] ", pOptionSelfClose->OptionSelfCloseLocalID);
		LOG("ExchangeID [%s] ", pOptionSelfClose->ExchangeID);
		LOG("ParticipantID [%s] ", pOptionSelfClose->ParticipantID);
		LOG("ClientID [%s] ", pOptionSelfClose->ClientID);
		LOG("reserve2 [%s] ", pOptionSelfClose->reserve2);
		LOG("TraderID [%s] ", pOptionSelfClose->TraderID);
		LOG("TradingDay [%s] ", pOptionSelfClose->TradingDay);
		LOG("OptionSelfCloseSysID [%s] ", pOptionSelfClose->OptionSelfCloseSysID);
		LOG("InsertDate [%s] ", pOptionSelfClose->InsertDate);
		LOG("InsertTime [%s] ", pOptionSelfClose->InsertTime);
		LOG("CancelTime [%s] ", pOptionSelfClose->CancelTime);
		LOG("ClearingPartID [%s] ", pOptionSelfClose->ClearingPartID);
		LOG("UserProductInfo [%s] ", pOptionSelfClose->UserProductInfo);
		LOG("StatusMsg [%s] ", pOptionSelfClose->StatusMsg);
		LOG("ActiveUserID [%s] ", pOptionSelfClose->ActiveUserID);
		LOG("BranchID [%s] ", pOptionSelfClose->BranchID);
		LOG("InvestUnitID [%s] ", pOptionSelfClose->InvestUnitID);
		LOG("AccountID [%s] ", pOptionSelfClose->AccountID);
		LOG("CurrencyID [%s] ", pOptionSelfClose->CurrencyID);
		LOG("reserve3 [%s] ", pOptionSelfClose->reserve3);
		LOG("MacAddress [%s] ", pOptionSelfClose->MacAddress);
		LOG("InstrumentID [%s] ", pOptionSelfClose->InstrumentID);
		LOG("ExchangeInstID [%s] ", pOptionSelfClose->ExchangeInstID);
		LOG("IPAddress [%s] ", pOptionSelfClose->IPAddress);
		LOG("Volume [%d] ", pOptionSelfClose->Volume);
		LOG("RequestID [%d] ", pOptionSelfClose->RequestID);
		LOG("InstallID [%d] ", pOptionSelfClose->InstallID);
		LOG("NotifySequence [%d] ", pOptionSelfClose->NotifySequence);
		LOG("SettlementID [%d] ", pOptionSelfClose->SettlementID);
		LOG("SequenceNo [%d] ", pOptionSelfClose->SequenceNo);
		LOG("FrontID [%d] ", pOptionSelfClose->FrontID);
		LOG("SessionID [%d] ", pOptionSelfClose->SessionID);
		LOG("BrokerOptionSelfCloseSeq [%d] ", pOptionSelfClose->BrokerOptionSelfCloseSeq);
		LOG("HedgeFlag [%c] ", pOptionSelfClose->HedgeFlag);
		LOG("OptSelfCloseFlag [%c] ", pOptionSelfClose->OptSelfCloseFlag);
		LOG("OrderSubmitStatus [%c] ", pOptionSelfClose->OrderSubmitStatus);
		LOG("ExecResult [%c] ", pOptionSelfClose->ExecResult);
	}
	LOG("</OnRtnOptionSelfClose>\n");
};
void CTraderSpi::OnErrRtnOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField *pInputOptionSelfClose, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnOptionSelfCloseInsert> ");
	if (pInputOptionSelfClose)
	{
		LOG("BrokerID [%s] ", pInputOptionSelfClose->BrokerID);
		LOG("InvestorID [%s] ", pInputOptionSelfClose->InvestorID);
		LOG("reserve1 [%s] ", pInputOptionSelfClose->reserve1);
		LOG("OptionSelfCloseRef [%s] ", pInputOptionSelfClose->OptionSelfCloseRef);
		LOG("UserID [%s] ", pInputOptionSelfClose->UserID);
		LOG("BusinessUnit [%s] ", pInputOptionSelfClose->BusinessUnit);
		LOG("ExchangeID [%s] ", pInputOptionSelfClose->ExchangeID);
		LOG("InvestUnitID [%s] ", pInputOptionSelfClose->InvestUnitID);
		LOG("AccountID [%s] ", pInputOptionSelfClose->AccountID);
		LOG("CurrencyID [%s] ", pInputOptionSelfClose->CurrencyID);
		LOG("ClientID [%s] ", pInputOptionSelfClose->ClientID);
		LOG("reserve2 [%s] ", pInputOptionSelfClose->reserve2);
		LOG("MacAddress [%s] ", pInputOptionSelfClose->MacAddress);
		LOG("InstrumentID [%s] ", pInputOptionSelfClose->InstrumentID);
		LOG("IPAddress [%s] ", pInputOptionSelfClose->IPAddress);
		LOG("Volume [%d] ", pInputOptionSelfClose->Volume);
		LOG("RequestID [%d] ", pInputOptionSelfClose->RequestID);
		LOG("HedgeFlag [%c] ", pInputOptionSelfClose->HedgeFlag);
		LOG("OptSelfCloseFlag [%c] ", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnOptionSelfCloseInsert>\n");
};
void CTraderSpi::OnErrRtnOptionSelfCloseAction(CThostFtdcOptionSelfCloseActionField *pOptionSelfCloseAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnOptionSelfCloseAction> ");
	if (pOptionSelfCloseAction)
	{
		LOG("BrokerID [%s] ", pOptionSelfCloseAction->BrokerID);
		LOG("InvestorID [%s] ", pOptionSelfCloseAction->InvestorID);
		LOG("OptionSelfCloseRef [%s] ", pOptionSelfCloseAction->OptionSelfCloseRef);
		LOG("ExchangeID [%s] ", pOptionSelfCloseAction->ExchangeID);
		LOG("OptionSelfCloseSysID [%s] ", pOptionSelfCloseAction->OptionSelfCloseSysID);
		LOG("ActionDate [%s] ", pOptionSelfCloseAction->ActionDate);
		LOG("ActionTime [%s] ", pOptionSelfCloseAction->ActionTime);
		LOG("TraderID [%s] ", pOptionSelfCloseAction->TraderID);
		LOG("OptionSelfCloseLocalID [%s] ", pOptionSelfCloseAction->OptionSelfCloseLocalID);
		LOG("ActionLocalID [%s] ", pOptionSelfCloseAction->ActionLocalID);
		LOG("ParticipantID [%s] ", pOptionSelfCloseAction->ParticipantID);
		LOG("ClientID [%s] ", pOptionSelfCloseAction->ClientID);
		LOG("BusinessUnit [%s] ", pOptionSelfCloseAction->BusinessUnit);
		LOG("UserID [%s] ", pOptionSelfCloseAction->UserID);
		LOG("StatusMsg [%s] ", pOptionSelfCloseAction->StatusMsg);
		LOG("reserve1 [%s] ", pOptionSelfCloseAction->reserve1);
		LOG("BranchID [%s] ", pOptionSelfCloseAction->BranchID);
		LOG("InvestUnitID [%s] ", pOptionSelfCloseAction->InvestUnitID);
		LOG("reserve2 [%s] ", pOptionSelfCloseAction->reserve2);
		LOG("MacAddress [%s] ", pOptionSelfCloseAction->MacAddress);
		LOG("InstrumentID [%s] ", pOptionSelfCloseAction->InstrumentID);
		LOG("IPAddress [%s] ", pOptionSelfCloseAction->IPAddress);
		LOG("OptionSelfCloseActionRef [%d] ", pOptionSelfCloseAction->OptionSelfCloseActionRef);
		LOG("RequestID [%d] ", pOptionSelfCloseAction->RequestID);
		LOG("FrontID [%d] ", pOptionSelfCloseAction->FrontID);
		LOG("SessionID [%d] ", pOptionSelfCloseAction->SessionID);
		LOG("InstallID [%d] ", pOptionSelfCloseAction->InstallID);
		LOG("ActionFlag [%c] ", pOptionSelfCloseAction->ActionFlag);
		LOG("OrderActionStatus [%c] ", pOptionSelfCloseAction->OrderActionStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnOptionSelfCloseAction>\n");
};
void CTraderSpi::OnRtnCombAction(CThostFtdcCombActionField *pCombAction)
{
	LOG("<OnRtnCombAction> ");
	if (pCombAction)
	{
		LOG("BrokerID [%s] ", pCombAction->BrokerID);
		LOG("InvestorID [%s] ", pCombAction->InvestorID);
		LOG("reserve1 [%s] ", pCombAction->reserve1);
		LOG("CombActionRef [%s] ", pCombAction->CombActionRef);
		LOG("UserID [%s] ", pCombAction->UserID);
		LOG("ActionLocalID [%s] ", pCombAction->ActionLocalID);
		LOG("ExchangeID [%s] ", pCombAction->ExchangeID);
		LOG("ParticipantID [%s] ", pCombAction->ParticipantID);
		LOG("ClientID [%s] ", pCombAction->ClientID);
		LOG("reserve2 [%s] ", pCombAction->reserve2);
		LOG("TraderID [%s] ", pCombAction->TraderID);
		LOG("TradingDay [%s] ", pCombAction->TradingDay);
		LOG("UserProductInfo [%s] ", pCombAction->UserProductInfo);
		LOG("StatusMsg [%s] ", pCombAction->StatusMsg);
		LOG("reserve3 [%s] ", pCombAction->reserve3);
		LOG("MacAddress [%s] ", pCombAction->MacAddress);
		LOG("ComTradeID [%s] ", pCombAction->ComTradeID);
		LOG("BranchID [%s] ", pCombAction->BranchID);
		LOG("InvestUnitID [%s] ", pCombAction->InvestUnitID);
		LOG("InstrumentID [%s] ", pCombAction->InstrumentID);
		LOG("ExchangeInstID [%s] ", pCombAction->ExchangeInstID);
		LOG("IPAddress [%s] ", pCombAction->IPAddress);
		LOG("Volume [%d] ", pCombAction->Volume);
		LOG("InstallID [%d] ", pCombAction->InstallID);
		LOG("NotifySequence [%d] ", pCombAction->NotifySequence);
		LOG("SettlementID [%d] ", pCombAction->SettlementID);
		LOG("SequenceNo [%d] ", pCombAction->SequenceNo);
		LOG("FrontID [%d] ", pCombAction->FrontID);
		LOG("SessionID [%d] ", pCombAction->SessionID);
		LOG("Direction [%c] ", pCombAction->Direction);
		LOG("CombDirection [%c] ", pCombAction->CombDirection);
		LOG("HedgeFlag [%c] ", pCombAction->HedgeFlag);
		LOG("ActionStatus [%c] ", pCombAction->ActionStatus);
	}
	LOG("</OnRtnCombAction>\n");
};
void CTraderSpi::OnErrRtnCombActionInsert(CThostFtdcInputCombActionField *pInputCombAction, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnCombActionInsert> ");
	if (pInputCombAction)
	{
		LOG("BrokerID [%s] ", pInputCombAction->BrokerID);
		LOG("InvestorID [%s] ", pInputCombAction->InvestorID);
		LOG("reserve1 [%s] ", pInputCombAction->reserve1);
		LOG("CombActionRef [%s] ", pInputCombAction->CombActionRef);
		LOG("UserID [%s] ", pInputCombAction->UserID);
		LOG("ExchangeID [%s] ", pInputCombAction->ExchangeID);
		LOG("reserve2 [%s] ", pInputCombAction->reserve2);
		LOG("MacAddress [%s] ", pInputCombAction->MacAddress);
		LOG("InvestUnitID [%s] ", pInputCombAction->InvestUnitID);
		LOG("InstrumentID [%s] ", pInputCombAction->InstrumentID);
		LOG("IPAddress [%s] ", pInputCombAction->IPAddress);
		LOG("Volume [%d] ", pInputCombAction->Volume);
		LOG("FrontID [%d] ", pInputCombAction->FrontID);
		LOG("SessionID [%d] ", pInputCombAction->SessionID);
		LOG("Direction [%c] ", pInputCombAction->Direction);
		LOG("CombDirection [%c] ", pInputCombAction->CombDirection);
		LOG("HedgeFlag [%c] ", pInputCombAction->HedgeFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnCombActionInsert>\n");
};
void CTraderSpi::OnRspQryContractBank(CThostFtdcContractBankField *pContractBank, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryContractBank> ");
	if (pContractBank)
	{
		LOG("BrokerID [%s] ", pContractBank->BrokerID);
		LOG("BankID [%s] ", pContractBank->BankID);
		LOG("BankBrchID [%s] ", pContractBank->BankBrchID);
		LOG("BankName [%s] ", pContractBank->BankName);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryContractBank>\n");
};

void CTraderSpi::OnRspQryParkedOrder(CThostFtdcParkedOrderField *pParkedOrder, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryParkedOrder> ");
	if (pParkedOrder)
	{
		LOG("BrokerID [%s] ", pParkedOrder->BrokerID);
		LOG("InvestorID [%s] ", pParkedOrder->InvestorID);
		LOG("reserve1 [%s] ", pParkedOrder->reserve1);
		LOG("OrderRef [%s] ", pParkedOrder->OrderRef);
		LOG("UserID [%s] ", pParkedOrder->UserID);
		LOG("CombOffsetFlag [%s] ", pParkedOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s] ", pParkedOrder->CombHedgeFlag);
		LOG("GTDDate [%s] ", pParkedOrder->GTDDate);
		LOG("BusinessUnit [%s] ", pParkedOrder->BusinessUnit);
		LOG("ExchangeID [%s] ", pParkedOrder->ExchangeID);
		LOG("ParkedOrderID [%s] ", pParkedOrder->ParkedOrderID);
		LOG("ErrorMsg [%s] ", pParkedOrder->ErrorMsg);
		LOG("AccountID [%s] ", pParkedOrder->AccountID);
		LOG("CurrencyID [%s] ", pParkedOrder->CurrencyID);
		LOG("ClientID [%s] ", pParkedOrder->ClientID);
		LOG("InvestUnitID [%s] ", pParkedOrder->InvestUnitID);
		LOG("reserve2 [%s] ", pParkedOrder->reserve2);
		LOG("MacAddress [%s] ", pParkedOrder->MacAddress);
		LOG("InstrumentID [%s] ", pParkedOrder->InstrumentID);
		LOG("IPAddress [%s] ", pParkedOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d] ", pParkedOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d] ", pParkedOrder->MinVolume);
		LOG("IsAutoSuspend [%d] ", pParkedOrder->IsAutoSuspend);
		LOG("RequestID [%d] ", pParkedOrder->RequestID);
		LOG("UserForceClose [%d] ", pParkedOrder->UserForceClose);
		LOG("ErrorID [%d] ", pParkedOrder->ErrorID);
		LOG("IsSwapOrder [%d] ", pParkedOrder->IsSwapOrder);
		LOG("OrderPriceType [%c] ", pParkedOrder->OrderPriceType);
		LOG("Direction [%c] ", pParkedOrder->Direction);
		LOG("TimeCondition [%c] ", pParkedOrder->TimeCondition);
		LOG("VolumeCondition [%c] ", pParkedOrder->VolumeCondition);
		LOG("ContingentCondition [%c] ", pParkedOrder->ContingentCondition);
		LOG("ForceCloseReason [%c] ", pParkedOrder->ForceCloseReason);
		LOG("UserType [%c] ", pParkedOrder->UserType);
		LOG("Status [%c] ", pParkedOrder->Status);
		LOG("LimitPrice [%.8lf] ", pParkedOrder->LimitPrice);
		LOG("StopPrice [%.8lf] ", pParkedOrder->StopPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryParkedOrder>\n");
};

void CTraderSpi::OnRspQryParkedOrderAction(CThostFtdcParkedOrderActionField *pParkedOrderAction, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryParkedOrderAction> ");
	if (pParkedOrderAction)
	{
		LOG("BrokerID [%s] ", pParkedOrderAction->BrokerID);
		LOG("InvestorID [%s] ", pParkedOrderAction->InvestorID);
		LOG("OrderRef [%s] ", pParkedOrderAction->OrderRef);
		LOG("ExchangeID [%s] ", pParkedOrderAction->ExchangeID);
		LOG("OrderSysID [%s] ", pParkedOrderAction->OrderSysID);
		LOG("UserID [%s] ", pParkedOrderAction->UserID);
		LOG("reserve1 [%s] ", pParkedOrderAction->reserve1);
		LOG("ParkedOrderActionID [%s] ", pParkedOrderAction->ParkedOrderActionID);
		LOG("ErrorMsg [%s] ", pParkedOrderAction->ErrorMsg);
		LOG("InvestUnitID [%s] ", pParkedOrderAction->InvestUnitID);
		LOG("reserve2 [%s] ", pParkedOrderAction->reserve2);
		LOG("MacAddress [%s] ", pParkedOrderAction->MacAddress);
		LOG("InstrumentID [%s] ", pParkedOrderAction->InstrumentID);
		LOG("IPAddress [%s] ", pParkedOrderAction->IPAddress);
		LOG("OrderActionRef [%d] ", pParkedOrderAction->OrderActionRef);
		LOG("RequestID [%d] ", pParkedOrderAction->RequestID);
		LOG("FrontID [%d] ", pParkedOrderAction->FrontID);
		LOG("SessionID [%d] ", pParkedOrderAction->SessionID);
		LOG("VolumeChange [%d] ", pParkedOrderAction->VolumeChange);
		LOG("ErrorID [%d] ", pParkedOrderAction->ErrorID);
		LOG("ActionFlag [%c] ", pParkedOrderAction->ActionFlag);
		LOG("UserType [%c] ", pParkedOrderAction->UserType);
		LOG("Status [%c] ", pParkedOrderAction->Status);
		LOG("LimitPrice [%.8lf] ", pParkedOrderAction->LimitPrice);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryParkedOrderAction>\n");
};

void CTraderSpi::OnRspQryTradingNotice(CThostFtdcTradingNoticeField *pTradingNotice, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryTradingNotice> ");
	if (pTradingNotice)
	{
		LOG("BrokerID [%s] ", pTradingNotice->BrokerID);
		LOG("InvestorID [%s] ", pTradingNotice->InvestorID);
		LOG("UserID [%s] ", pTradingNotice->UserID);
		LOG("SendTime [%s] ", pTradingNotice->SendTime);
		LOG("FieldContent [%s] ", pTradingNotice->FieldContent);
		LOG("InvestUnitID [%s] ", pTradingNotice->InvestUnitID);
		LOG("SequenceNo [%d] ", pTradingNotice->SequenceNo);
		LOG("InvestorRange [%c] ", pTradingNotice->InvestorRange);
		LOG("SequenceSeries [%d] ", pTradingNotice->SequenceSeries);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryTradingNotice>\n");
};

void CTraderSpi::OnRspQryBrokerTradingParams(CThostFtdcBrokerTradingParamsField *pBrokerTradingParams, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryBrokerTradingParams> ");
	if (pBrokerTradingParams)
	{
		LOG("BrokerID [%s] ", pBrokerTradingParams->BrokerID);
		LOG("InvestorID [%s] ", pBrokerTradingParams->InvestorID);
		LOG("CurrencyID [%s] ", pBrokerTradingParams->CurrencyID);
		LOG("AccountID [%s] ", pBrokerTradingParams->AccountID);
		LOG("MarginPriceType [%c] ", pBrokerTradingParams->MarginPriceType);
		LOG("Algorithm [%c] ", pBrokerTradingParams->Algorithm);
		LOG("AvailIncludeCloseProfit [%c] ", pBrokerTradingParams->AvailIncludeCloseProfit);
		LOG("OptionRoyaltyPriceType [%c] ", pBrokerTradingParams->OptionRoyaltyPriceType);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryBrokerTradingParams>\n");
};

void CTraderSpi::OnRspQryBrokerTradingAlgos(CThostFtdcBrokerTradingAlgosField *pBrokerTradingAlgos, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryBrokerTradingAlgos> ");
	if (pBrokerTradingAlgos)
	{
		LOG("BrokerID [%s] ", pBrokerTradingAlgos->BrokerID);
		LOG("ExchangeID [%s] ", pBrokerTradingAlgos->ExchangeID);
		LOG("reserve1 [%s] ", pBrokerTradingAlgos->reserve1);
		LOG("InstrumentID [%s] ", pBrokerTradingAlgos->InstrumentID);
		LOG("HandlePositionAlgoID [%c] ", pBrokerTradingAlgos->HandlePositionAlgoID);
		LOG("FindMarginRateAlgoID [%c] ", pBrokerTradingAlgos->FindMarginRateAlgoID);
		LOG("HandleTradingAccountAlgoID [%c] ", pBrokerTradingAlgos->HandleTradingAccountAlgoID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryBrokerTradingAlgos>\n");
};

void CTraderSpi::OnRspQueryCFMMCTradingAccountToken(CThostFtdcQueryCFMMCTradingAccountTokenField *pQueryCFMMCTradingAccountToken, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQueryCFMMCTradingAccountToken> ");
	if (pQueryCFMMCTradingAccountToken)
	{
		LOG("BrokerID [%s] ", pQueryCFMMCTradingAccountToken->BrokerID);
		LOG("InvestorID [%s] ", pQueryCFMMCTradingAccountToken->InvestorID);
		LOG("InvestUnitID [%s] ", pQueryCFMMCTradingAccountToken->InvestUnitID);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQueryCFMMCTradingAccountToken>\n");
};

void CTraderSpi::OnRtnFromBankToFutureByBank(CThostFtdcRspTransferField *pRspTransfer)
{
	LOG("<OnRtnFromBankToFutureByBank> ");
	if (pRspTransfer)
	{
		LOG("TradeCode [%s] ", pRspTransfer->TradeCode);
		LOG("BankID [%s] ", pRspTransfer->BankID);
		LOG("BankBranchID [%s] ", pRspTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pRspTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspTransfer->TradeDate);
		LOG("TradeTime [%s] ", pRspTransfer->TradeTime);
		LOG("BankSerial [%s] ", pRspTransfer->BankSerial);
		LOG("TradingDay [%s] ", pRspTransfer->TradingDay);
		LOG("CustomerName [%s] ", pRspTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pRspTransfer->BankPassWord);
		LOG("AccountID [%s] ", pRspTransfer->AccountID);
		LOG("Password [%s] ", pRspTransfer->Password);
		LOG("UserID [%s] ", pRspTransfer->UserID);
		LOG("CurrencyID [%s] ", pRspTransfer->CurrencyID);
		LOG("Message [%s] ", pRspTransfer->Message);
		LOG("Digest [%s] ", pRspTransfer->Digest);
		LOG("DeviceID [%s] ", pRspTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pRspTransfer->OperNo);
		LOG("ErrorMsg [%s] ", pRspTransfer->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pRspTransfer->PlateSerial);
		LOG("SessionID [%d] ", pRspTransfer->SessionID);
		LOG("InstallID [%d] ", pRspTransfer->InstallID);
		LOG("FutureSerial [%d] ", pRspTransfer->FutureSerial);
		LOG("RequestID [%d] ", pRspTransfer->RequestID);
		LOG("TID [%d] ", pRspTransfer->TID);
		LOG("ErrorID [%d] ", pRspTransfer->ErrorID);
		LOG("LastFragment [%c] ", pRspTransfer->LastFragment);
		LOG("IdCardType [%c] ", pRspTransfer->IdCardType);
		LOG("CustType [%c] ", pRspTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pRspTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	LOG("</OnRtnFromBankToFutureByBank>\n");
};
void CTraderSpi::OnRtnFromFutureToBankByBank(CThostFtdcRspTransferField *pRspTransfer)
{
	LOG("<OnRtnFromFutureToBankByBank> ");
	if (pRspTransfer)
	{
		LOG("TradeCode [%s] ", pRspTransfer->TradeCode);
		LOG("BankID [%s] ", pRspTransfer->BankID);
		LOG("BankBranchID [%s] ", pRspTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pRspTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspTransfer->TradeDate);
		LOG("TradeTime [%s] ", pRspTransfer->TradeTime);
		LOG("BankSerial [%s] ", pRspTransfer->BankSerial);
		LOG("TradingDay [%s] ", pRspTransfer->TradingDay);
		LOG("CustomerName [%s] ", pRspTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pRspTransfer->BankPassWord);
		LOG("AccountID [%s] ", pRspTransfer->AccountID);
		LOG("Password [%s] ", pRspTransfer->Password);
		LOG("UserID [%s] ", pRspTransfer->UserID);
		LOG("CurrencyID [%s] ", pRspTransfer->CurrencyID);
		LOG("Message [%s] ", pRspTransfer->Message);
		LOG("Digest [%s] ", pRspTransfer->Digest);
		LOG("DeviceID [%s] ", pRspTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pRspTransfer->OperNo);
		LOG("ErrorMsg [%s] ", pRspTransfer->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pRspTransfer->PlateSerial);
		LOG("SessionID [%d] ", pRspTransfer->SessionID);
		LOG("InstallID [%d] ", pRspTransfer->InstallID);
		LOG("FutureSerial [%d] ", pRspTransfer->FutureSerial);
		LOG("RequestID [%d] ", pRspTransfer->RequestID);
		LOG("TID [%d] ", pRspTransfer->TID);
		LOG("ErrorID [%d] ", pRspTransfer->ErrorID);
		LOG("LastFragment [%c] ", pRspTransfer->LastFragment);
		LOG("IdCardType [%c] ", pRspTransfer->IdCardType);
		LOG("CustType [%c] ", pRspTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pRspTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	LOG("</OnRtnFromFutureToBankByBank>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByBank(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromBankToFutureByBank> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromBankToFutureByBank>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByBank(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromFutureToBankByBank> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromFutureToBankByBank>\n");
};
void CTraderSpi::OnRtnFromBankToFutureByFuture(CThostFtdcRspTransferField *pRspTransfer)
{
	LOG("<OnRtnFromBankToFutureByFuture> ");
	if (pRspTransfer)
	{
		LOG("TradeCode [%s] ", pRspTransfer->TradeCode);
		LOG("BankID [%s] ", pRspTransfer->BankID);
		LOG("BankBranchID [%s] ", pRspTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pRspTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspTransfer->TradeDate);
		LOG("TradeTime [%s] ", pRspTransfer->TradeTime);
		LOG("BankSerial [%s] ", pRspTransfer->BankSerial);
		LOG("TradingDay [%s] ", pRspTransfer->TradingDay);
		LOG("CustomerName [%s] ", pRspTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pRspTransfer->BankPassWord);
		LOG("AccountID [%s] ", pRspTransfer->AccountID);
		LOG("Password [%s] ", pRspTransfer->Password);
		LOG("UserID [%s] ", pRspTransfer->UserID);
		LOG("CurrencyID [%s] ", pRspTransfer->CurrencyID);
		LOG("Message [%s] ", pRspTransfer->Message);
		LOG("Digest [%s] ", pRspTransfer->Digest);
		LOG("DeviceID [%s] ", pRspTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pRspTransfer->OperNo);
		LOG("ErrorMsg [%s] ", pRspTransfer->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pRspTransfer->PlateSerial);
		LOG("SessionID [%d] ", pRspTransfer->SessionID);
		LOG("InstallID [%d] ", pRspTransfer->InstallID);
		LOG("FutureSerial [%d] ", pRspTransfer->FutureSerial);
		LOG("RequestID [%d] ", pRspTransfer->RequestID);
		LOG("TID [%d] ", pRspTransfer->TID);
		LOG("ErrorID [%d] ", pRspTransfer->ErrorID);
		LOG("LastFragment [%c] ", pRspTransfer->LastFragment);
		LOG("IdCardType [%c] ", pRspTransfer->IdCardType);
		LOG("CustType [%c] ", pRspTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pRspTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	LOG("</OnRtnFromBankToFutureByFuture>\n");
};
void CTraderSpi::OnRtnFromFutureToBankByFuture(CThostFtdcRspTransferField *pRspTransfer)
{
	LOG("<OnRtnFromFutureToBankByFuture> ");
	if (pRspTransfer)
	{
		LOG("TradeCode [%s] ", pRspTransfer->TradeCode);
		LOG("BankID [%s] ", pRspTransfer->BankID);
		LOG("BankBranchID [%s] ", pRspTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pRspTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspTransfer->TradeDate);
		LOG("TradeTime [%s] ", pRspTransfer->TradeTime);
		LOG("BankSerial [%s] ", pRspTransfer->BankSerial);
		LOG("TradingDay [%s] ", pRspTransfer->TradingDay);
		LOG("CustomerName [%s] ", pRspTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pRspTransfer->BankPassWord);
		LOG("AccountID [%s] ", pRspTransfer->AccountID);
		LOG("Password [%s] ", pRspTransfer->Password);
		LOG("UserID [%s] ", pRspTransfer->UserID);
		LOG("CurrencyID [%s] ", pRspTransfer->CurrencyID);
		LOG("Message [%s] ", pRspTransfer->Message);
		LOG("Digest [%s] ", pRspTransfer->Digest);
		LOG("DeviceID [%s] ", pRspTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pRspTransfer->OperNo);
		LOG("ErrorMsg [%s] ", pRspTransfer->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pRspTransfer->PlateSerial);
		LOG("SessionID [%d] ", pRspTransfer->SessionID);
		LOG("InstallID [%d] ", pRspTransfer->InstallID);
		LOG("FutureSerial [%d] ", pRspTransfer->FutureSerial);
		LOG("RequestID [%d] ", pRspTransfer->RequestID);
		LOG("TID [%d] ", pRspTransfer->TID);
		LOG("ErrorID [%d] ", pRspTransfer->ErrorID);
		LOG("LastFragment [%c] ", pRspTransfer->LastFragment);
		LOG("IdCardType [%c] ", pRspTransfer->IdCardType);
		LOG("CustType [%c] ", pRspTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pRspTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspTransfer->BrokerFee);
	}
	LOG("</OnRtnFromFutureToBankByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByFutureManual(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromBankToFutureByFutureManual> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromBankToFutureByFutureManual>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByFutureManual(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromFutureToBankByFutureManual> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromFutureToBankByFutureManual>\n");
};
void CTraderSpi::OnRtnQueryBankBalanceByFuture(CThostFtdcNotifyQueryAccountField *pNotifyQueryAccount)
{
	LOG("<OnRtnQueryBankBalanceByFuture> ");
	if (pNotifyQueryAccount)
	{
		LOG("TradeCode [%s] ", pNotifyQueryAccount->TradeCode);
		LOG("BankID [%s] ", pNotifyQueryAccount->BankID);
		LOG("BankBranchID [%s] ", pNotifyQueryAccount->BankBranchID);
		LOG("BrokerID [%s] ", pNotifyQueryAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pNotifyQueryAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pNotifyQueryAccount->TradeDate);
		LOG("TradeTime [%s] ", pNotifyQueryAccount->TradeTime);
		LOG("BankSerial [%s] ", pNotifyQueryAccount->BankSerial);
		LOG("TradingDay [%s] ", pNotifyQueryAccount->TradingDay);
		LOG("CustomerName [%s] ", pNotifyQueryAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pNotifyQueryAccount->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pNotifyQueryAccount->BankAccount);
		LOG("BankPassWord [%s] ", pNotifyQueryAccount->BankPassWord);
		LOG("AccountID [%s] ", pNotifyQueryAccount->AccountID);
		LOG("Password [%s] ", pNotifyQueryAccount->Password);
		LOG("UserID [%s] ", pNotifyQueryAccount->UserID);
		LOG("CurrencyID [%s] ", pNotifyQueryAccount->CurrencyID);
		LOG("Digest [%s] ", pNotifyQueryAccount->Digest);
		LOG("DeviceID [%s] ", pNotifyQueryAccount->DeviceID);
		LOG("BrokerIDByBank [%s] ", pNotifyQueryAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pNotifyQueryAccount->BankSecuAcc);
		LOG("OperNo [%s] ", pNotifyQueryAccount->OperNo);
		LOG("ErrorMsg [%s] ", pNotifyQueryAccount->ErrorMsg);
		LOG("LongCustomerName [%s] ", pNotifyQueryAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pNotifyQueryAccount->PlateSerial);
		LOG("SessionID [%d] ", pNotifyQueryAccount->SessionID);
		LOG("FutureSerial [%d] ", pNotifyQueryAccount->FutureSerial);
		LOG("InstallID [%d] ", pNotifyQueryAccount->InstallID);
		LOG("RequestID [%d] ", pNotifyQueryAccount->RequestID);
		LOG("TID [%d] ", pNotifyQueryAccount->TID);
		LOG("ErrorID [%d] ", pNotifyQueryAccount->ErrorID);
		LOG("LastFragment [%c] ", pNotifyQueryAccount->LastFragment);
		LOG("IdCardType [%c] ", pNotifyQueryAccount->IdCardType);
		LOG("CustType [%c] ", pNotifyQueryAccount->CustType);
		LOG("VerifyCertNoFlag [%c] ", pNotifyQueryAccount->VerifyCertNoFlag);
		LOG("BankAccType [%c] ", pNotifyQueryAccount->BankAccType);
		LOG("BankSecuAccType [%c] ", pNotifyQueryAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pNotifyQueryAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pNotifyQueryAccount->SecuPwdFlag);
		LOG("BankUseAmount [%.8lf] ", pNotifyQueryAccount->BankUseAmount);
		LOG("BankFetchAmount [%.8lf] ", pNotifyQueryAccount->BankFetchAmount);
	}
	LOG("</OnRtnQueryBankBalanceByFuture>\n");
};
void CTraderSpi::OnErrRtnBankToFutureByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnBankToFutureByFuture> ");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s] ", pReqTransfer->TradeCode);
		LOG("BankID [%s] ", pReqTransfer->BankID);
		LOG("BankBranchID [%s] ", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqTransfer->TradeDate);
		LOG("TradeTime [%s] ", pReqTransfer->TradeTime);
		LOG("BankSerial [%s] ", pReqTransfer->BankSerial);
		LOG("TradingDay [%s] ", pReqTransfer->TradingDay);
		LOG("CustomerName [%s] ", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pReqTransfer->BankPassWord);
		LOG("AccountID [%s] ", pReqTransfer->AccountID);
		LOG("Password [%s] ", pReqTransfer->Password);
		LOG("UserID [%s] ", pReqTransfer->UserID);
		LOG("CurrencyID [%s] ", pReqTransfer->CurrencyID);
		LOG("Message [%s] ", pReqTransfer->Message);
		LOG("Digest [%s] ", pReqTransfer->Digest);
		LOG("DeviceID [%s] ", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s] ", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqTransfer->PlateSerial);
		LOG("SessionID [%d] ", pReqTransfer->SessionID);
		LOG("InstallID [%d] ", pReqTransfer->InstallID);
		LOG("FutureSerial [%d] ", pReqTransfer->FutureSerial);
		LOG("RequestID [%d] ", pReqTransfer->RequestID);
		LOG("TID [%d] ", pReqTransfer->TID);
		LOG("LastFragment [%c] ", pReqTransfer->LastFragment);
		LOG("IdCardType [%c] ", pReqTransfer->IdCardType);
		LOG("CustType [%c] ", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnBankToFutureByFuture>\n");
};
void CTraderSpi::OnErrRtnFutureToBankByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnFutureToBankByFuture> ");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s] ", pReqTransfer->TradeCode);
		LOG("BankID [%s] ", pReqTransfer->BankID);
		LOG("BankBranchID [%s] ", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqTransfer->TradeDate);
		LOG("TradeTime [%s] ", pReqTransfer->TradeTime);
		LOG("BankSerial [%s] ", pReqTransfer->BankSerial);
		LOG("TradingDay [%s] ", pReqTransfer->TradingDay);
		LOG("CustomerName [%s] ", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pReqTransfer->BankPassWord);
		LOG("AccountID [%s] ", pReqTransfer->AccountID);
		LOG("Password [%s] ", pReqTransfer->Password);
		LOG("UserID [%s] ", pReqTransfer->UserID);
		LOG("CurrencyID [%s] ", pReqTransfer->CurrencyID);
		LOG("Message [%s] ", pReqTransfer->Message);
		LOG("Digest [%s] ", pReqTransfer->Digest);
		LOG("DeviceID [%s] ", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s] ", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqTransfer->PlateSerial);
		LOG("SessionID [%d] ", pReqTransfer->SessionID);
		LOG("InstallID [%d] ", pReqTransfer->InstallID);
		LOG("FutureSerial [%d] ", pReqTransfer->FutureSerial);
		LOG("RequestID [%d] ", pReqTransfer->RequestID);
		LOG("TID [%d] ", pReqTransfer->TID);
		LOG("LastFragment [%c] ", pReqTransfer->LastFragment);
		LOG("IdCardType [%c] ", pReqTransfer->IdCardType);
		LOG("CustType [%c] ", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnFutureToBankByFuture>\n");
};
void CTraderSpi::OnErrRtnRepealBankToFutureByFutureManual(CThostFtdcReqRepealField *pReqRepeal, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnRepealBankToFutureByFutureManual> ");
	if (pReqRepeal)
	{
		LOG("BankRepealSerial [%s] ", pReqRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pReqRepeal->TradeCode);
		LOG("BankID [%s] ", pReqRepeal->BankID);
		LOG("BankBranchID [%s] ", pReqRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pReqRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqRepeal->TradeDate);
		LOG("TradeTime [%s] ", pReqRepeal->TradeTime);
		LOG("BankSerial [%s] ", pReqRepeal->BankSerial);
		LOG("TradingDay [%s] ", pReqRepeal->TradingDay);
		LOG("CustomerName [%s] ", pReqRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pReqRepeal->BankPassWord);
		LOG("AccountID [%s] ", pReqRepeal->AccountID);
		LOG("Password [%s] ", pReqRepeal->Password);
		LOG("UserID [%s] ", pReqRepeal->UserID);
		LOG("CurrencyID [%s] ", pReqRepeal->CurrencyID);
		LOG("Message [%s] ", pReqRepeal->Message);
		LOG("Digest [%s] ", pReqRepeal->Digest);
		LOG("DeviceID [%s] ", pReqRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pReqRepeal->OperNo);
		LOG("LongCustomerName [%s] ", pReqRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pReqRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pReqRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pReqRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pReqRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pReqRepeal->PlateSerial);
		LOG("SessionID [%d] ", pReqRepeal->SessionID);
		LOG("InstallID [%d] ", pReqRepeal->InstallID);
		LOG("FutureSerial [%d] ", pReqRepeal->FutureSerial);
		LOG("RequestID [%d] ", pReqRepeal->RequestID);
		LOG("TID [%d] ", pReqRepeal->TID);
		LOG("BankRepealFlag [%c] ", pReqRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pReqRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pReqRepeal->LastFragment);
		LOG("IdCardType [%c] ", pReqRepeal->IdCardType);
		LOG("CustType [%c] ", pReqRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pReqRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqRepeal->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnRepealBankToFutureByFutureManual>\n");
};
void CTraderSpi::OnErrRtnRepealFutureToBankByFutureManual(CThostFtdcReqRepealField *pReqRepeal, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnRepealFutureToBankByFutureManual> ");
	if (pReqRepeal)
	{
		LOG("BankRepealSerial [%s] ", pReqRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pReqRepeal->TradeCode);
		LOG("BankID [%s] ", pReqRepeal->BankID);
		LOG("BankBranchID [%s] ", pReqRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pReqRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqRepeal->TradeDate);
		LOG("TradeTime [%s] ", pReqRepeal->TradeTime);
		LOG("BankSerial [%s] ", pReqRepeal->BankSerial);
		LOG("TradingDay [%s] ", pReqRepeal->TradingDay);
		LOG("CustomerName [%s] ", pReqRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pReqRepeal->BankPassWord);
		LOG("AccountID [%s] ", pReqRepeal->AccountID);
		LOG("Password [%s] ", pReqRepeal->Password);
		LOG("UserID [%s] ", pReqRepeal->UserID);
		LOG("CurrencyID [%s] ", pReqRepeal->CurrencyID);
		LOG("Message [%s] ", pReqRepeal->Message);
		LOG("Digest [%s] ", pReqRepeal->Digest);
		LOG("DeviceID [%s] ", pReqRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pReqRepeal->OperNo);
		LOG("LongCustomerName [%s] ", pReqRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pReqRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pReqRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pReqRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pReqRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pReqRepeal->PlateSerial);
		LOG("SessionID [%d] ", pReqRepeal->SessionID);
		LOG("InstallID [%d] ", pReqRepeal->InstallID);
		LOG("FutureSerial [%d] ", pReqRepeal->FutureSerial);
		LOG("RequestID [%d] ", pReqRepeal->RequestID);
		LOG("TID [%d] ", pReqRepeal->TID);
		LOG("BankRepealFlag [%c] ", pReqRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pReqRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pReqRepeal->LastFragment);
		LOG("IdCardType [%c] ", pReqRepeal->IdCardType);
		LOG("CustType [%c] ", pReqRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pReqRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqRepeal->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnRepealFutureToBankByFutureManual>\n");
};
void CTraderSpi::OnErrRtnQueryBankBalanceByFuture(CThostFtdcReqQueryAccountField *pReqQueryAccount, CThostFtdcRspInfoField *pRspInfo)
{
	LOG("<OnErrRtnQueryBankBalanceByFuture> ");
	if (pReqQueryAccount)
	{
		LOG("TradeCode [%s] ", pReqQueryAccount->TradeCode);
		LOG("BankID [%s] ", pReqQueryAccount->BankID);
		LOG("BankBranchID [%s] ", pReqQueryAccount->BankBranchID);
		LOG("BrokerID [%s] ", pReqQueryAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqQueryAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqQueryAccount->TradeDate);
		LOG("TradeTime [%s] ", pReqQueryAccount->TradeTime);
		LOG("BankSerial [%s] ", pReqQueryAccount->BankSerial);
		LOG("TradingDay [%s] ", pReqQueryAccount->TradingDay);
		LOG("CustomerName [%s] ", pReqQueryAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqQueryAccount->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqQueryAccount->BankAccount);
		LOG("BankPassWord [%s] ", pReqQueryAccount->BankPassWord);
		LOG("AccountID [%s] ", pReqQueryAccount->AccountID);
		LOG("Password [%s] ", pReqQueryAccount->Password);
		LOG("UserID [%s] ", pReqQueryAccount->UserID);
		LOG("CurrencyID [%s] ", pReqQueryAccount->CurrencyID);
		LOG("Digest [%s] ", pReqQueryAccount->Digest);
		LOG("DeviceID [%s] ", pReqQueryAccount->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqQueryAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqQueryAccount->BankSecuAcc);
		LOG("OperNo [%s] ", pReqQueryAccount->OperNo);
		LOG("LongCustomerName [%s] ", pReqQueryAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqQueryAccount->PlateSerial);
		LOG("SessionID [%d] ", pReqQueryAccount->SessionID);
		LOG("FutureSerial [%d] ", pReqQueryAccount->FutureSerial);
		LOG("InstallID [%d] ", pReqQueryAccount->InstallID);
		LOG("RequestID [%d] ", pReqQueryAccount->RequestID);
		LOG("TID [%d] ", pReqQueryAccount->TID);
		LOG("LastFragment [%c] ", pReqQueryAccount->LastFragment);
		LOG("IdCardType [%c] ", pReqQueryAccount->IdCardType);
		LOG("CustType [%c] ", pReqQueryAccount->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqQueryAccount->VerifyCertNoFlag);
		LOG("BankAccType [%c] ", pReqQueryAccount->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqQueryAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqQueryAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqQueryAccount->SecuPwdFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("</OnErrRtnQueryBankBalanceByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromBankToFutureByFuture(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromBankToFutureByFuture> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromBankToFutureByFuture>\n");
};
void CTraderSpi::OnRtnRepealFromFutureToBankByFuture(CThostFtdcRspRepealField *pRspRepeal)
{
	LOG("<OnRtnRepealFromFutureToBankByFuture> ");
	if (pRspRepeal)
	{
		LOG("BankRepealSerial [%s] ", pRspRepeal->BankRepealSerial);
		LOG("TradeCode [%s] ", pRspRepeal->TradeCode);
		LOG("BankID [%s] ", pRspRepeal->BankID);
		LOG("BankBranchID [%s] ", pRspRepeal->BankBranchID);
		LOG("BrokerID [%s] ", pRspRepeal->BrokerID);
		LOG("BrokerBranchID [%s] ", pRspRepeal->BrokerBranchID);
		LOG("TradeDate [%s] ", pRspRepeal->TradeDate);
		LOG("TradeTime [%s] ", pRspRepeal->TradeTime);
		LOG("BankSerial [%s] ", pRspRepeal->BankSerial);
		LOG("TradingDay [%s] ", pRspRepeal->TradingDay);
		LOG("CustomerName [%s] ", pRspRepeal->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pRspRepeal->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pRspRepeal->BankAccount);
		LOG("BankPassWord [%s] ", pRspRepeal->BankPassWord);
		LOG("AccountID [%s] ", pRspRepeal->AccountID);
		LOG("Password [%s] ", pRspRepeal->Password);
		LOG("UserID [%s] ", pRspRepeal->UserID);
		LOG("CurrencyID [%s] ", pRspRepeal->CurrencyID);
		LOG("Message [%s] ", pRspRepeal->Message);
		LOG("Digest [%s] ", pRspRepeal->Digest);
		LOG("DeviceID [%s] ", pRspRepeal->DeviceID);
		LOG("BrokerIDByBank [%s] ", pRspRepeal->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pRspRepeal->BankSecuAcc);
		LOG("OperNo [%s] ", pRspRepeal->OperNo);
		LOG("ErrorMsg [%s] ", pRspRepeal->ErrorMsg);
		LOG("LongCustomerName [%s] ", pRspRepeal->LongCustomerName);
		LOG("RepealTimeInterval [%d] ", pRspRepeal->RepealTimeInterval);
		LOG("RepealedTimes [%d] ", pRspRepeal->RepealedTimes);
		LOG("PlateRepealSerial [%d] ", pRspRepeal->PlateRepealSerial);
		LOG("FutureRepealSerial [%d] ", pRspRepeal->FutureRepealSerial);
		LOG("PlateSerial [%d] ", pRspRepeal->PlateSerial);
		LOG("SessionID [%d] ", pRspRepeal->SessionID);
		LOG("InstallID [%d] ", pRspRepeal->InstallID);
		LOG("FutureSerial [%d] ", pRspRepeal->FutureSerial);
		LOG("RequestID [%d] ", pRspRepeal->RequestID);
		LOG("TID [%d] ", pRspRepeal->TID);
		LOG("ErrorID [%d] ", pRspRepeal->ErrorID);
		LOG("BankRepealFlag [%c] ", pRspRepeal->BankRepealFlag);
		LOG("BrokerRepealFlag [%c] ", pRspRepeal->BrokerRepealFlag);
		LOG("LastFragment [%c] ", pRspRepeal->LastFragment);
		LOG("IdCardType [%c] ", pRspRepeal->IdCardType);
		LOG("CustType [%c] ", pRspRepeal->CustType);
		LOG("VerifyCertNoFlag [%c] ", pRspRepeal->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pRspRepeal->FeePayFlag);
		LOG("BankAccType [%c] ", pRspRepeal->BankAccType);
		LOG("BankSecuAccType [%c] ", pRspRepeal->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pRspRepeal->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pRspRepeal->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pRspRepeal->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pRspRepeal->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pRspRepeal->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pRspRepeal->CustFee);
		LOG("BrokerFee [%.8lf] ", pRspRepeal->BrokerFee);
	}
	LOG("</OnRtnRepealFromFutureToBankByFuture>\n");
};
void CTraderSpi::OnRspFromBankToFutureByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspFromBankToFutureByFuture> ");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s] ", pReqTransfer->TradeCode);
		LOG("BankID [%s] ", pReqTransfer->BankID);
		LOG("BankBranchID [%s] ", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqTransfer->TradeDate);
		LOG("TradeTime [%s] ", pReqTransfer->TradeTime);
		LOG("BankSerial [%s] ", pReqTransfer->BankSerial);
		LOG("TradingDay [%s] ", pReqTransfer->TradingDay);
		LOG("CustomerName [%s] ", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pReqTransfer->BankPassWord);
		LOG("AccountID [%s] ", pReqTransfer->AccountID);
		LOG("Password [%s] ", pReqTransfer->Password);
		LOG("UserID [%s] ", pReqTransfer->UserID);
		LOG("CurrencyID [%s] ", pReqTransfer->CurrencyID);
		LOG("Message [%s] ", pReqTransfer->Message);
		LOG("Digest [%s] ", pReqTransfer->Digest);
		LOG("DeviceID [%s] ", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s] ", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqTransfer->PlateSerial);
		LOG("SessionID [%d] ", pReqTransfer->SessionID);
		LOG("InstallID [%d] ", pReqTransfer->InstallID);
		LOG("FutureSerial [%d] ", pReqTransfer->FutureSerial);
		LOG("RequestID [%d] ", pReqTransfer->RequestID);
		LOG("TID [%d] ", pReqTransfer->TID);
		LOG("LastFragment [%c] ", pReqTransfer->LastFragment);
		LOG("IdCardType [%c] ", pReqTransfer->IdCardType);
		LOG("CustType [%c] ", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspFromBankToFutureByFuture>\n");
};

void CTraderSpi::OnRspFromFutureToBankByFuture(CThostFtdcReqTransferField *pReqTransfer, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspFromFutureToBankByFuture> ");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s] ", pReqTransfer->TradeCode);
		LOG("BankID [%s] ", pReqTransfer->BankID);
		LOG("BankBranchID [%s] ", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s] ", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqTransfer->TradeDate);
		LOG("TradeTime [%s] ", pReqTransfer->TradeTime);
		LOG("BankSerial [%s] ", pReqTransfer->BankSerial);
		LOG("TradingDay [%s] ", pReqTransfer->TradingDay);
		LOG("CustomerName [%s] ", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s] ", pReqTransfer->BankPassWord);
		LOG("AccountID [%s] ", pReqTransfer->AccountID);
		LOG("Password [%s] ", pReqTransfer->Password);
		LOG("UserID [%s] ", pReqTransfer->UserID);
		LOG("CurrencyID [%s] ", pReqTransfer->CurrencyID);
		LOG("Message [%s] ", pReqTransfer->Message);
		LOG("Digest [%s] ", pReqTransfer->Digest);
		LOG("DeviceID [%s] ", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s] ", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s] ", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqTransfer->PlateSerial);
		LOG("SessionID [%d] ", pReqTransfer->SessionID);
		LOG("InstallID [%d] ", pReqTransfer->InstallID);
		LOG("FutureSerial [%d] ", pReqTransfer->FutureSerial);
		LOG("RequestID [%d] ", pReqTransfer->RequestID);
		LOG("TID [%d] ", pReqTransfer->TID);
		LOG("LastFragment [%c] ", pReqTransfer->LastFragment);
		LOG("IdCardType [%c] ", pReqTransfer->IdCardType);
		LOG("CustType [%c] ", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c] ", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c] ", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c] ", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf] ", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf] ", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf] ", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf] ", pReqTransfer->BrokerFee);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspFromFutureToBankByFuture>\n");
};

void CTraderSpi::OnRspQueryBankAccountMoneyByFuture(CThostFtdcReqQueryAccountField *pReqQueryAccount, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQueryBankAccountMoneyByFuture> ");
	if (pReqQueryAccount)
	{
		LOG("TradeCode [%s] ", pReqQueryAccount->TradeCode);
		LOG("BankID [%s] ", pReqQueryAccount->BankID);
		LOG("BankBranchID [%s] ", pReqQueryAccount->BankBranchID);
		LOG("BrokerID [%s] ", pReqQueryAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pReqQueryAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pReqQueryAccount->TradeDate);
		LOG("TradeTime [%s] ", pReqQueryAccount->TradeTime);
		LOG("BankSerial [%s] ", pReqQueryAccount->BankSerial);
		LOG("TradingDay [%s] ", pReqQueryAccount->TradingDay);
		LOG("CustomerName [%s] ", pReqQueryAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pReqQueryAccount->IdentifiedCardNo);
		LOG("BankAccount [%s] ", pReqQueryAccount->BankAccount);
		LOG("BankPassWord [%s] ", pReqQueryAccount->BankPassWord);
		LOG("AccountID [%s] ", pReqQueryAccount->AccountID);
		LOG("Password [%s] ", pReqQueryAccount->Password);
		LOG("UserID [%s] ", pReqQueryAccount->UserID);
		LOG("CurrencyID [%s] ", pReqQueryAccount->CurrencyID);
		LOG("Digest [%s] ", pReqQueryAccount->Digest);
		LOG("DeviceID [%s] ", pReqQueryAccount->DeviceID);
		LOG("BrokerIDByBank [%s] ", pReqQueryAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pReqQueryAccount->BankSecuAcc);
		LOG("OperNo [%s] ", pReqQueryAccount->OperNo);
		LOG("LongCustomerName [%s] ", pReqQueryAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pReqQueryAccount->PlateSerial);
		LOG("SessionID [%d] ", pReqQueryAccount->SessionID);
		LOG("FutureSerial [%d] ", pReqQueryAccount->FutureSerial);
		LOG("InstallID [%d] ", pReqQueryAccount->InstallID);
		LOG("RequestID [%d] ", pReqQueryAccount->RequestID);
		LOG("TID [%d] ", pReqQueryAccount->TID);
		LOG("LastFragment [%c] ", pReqQueryAccount->LastFragment);
		LOG("IdCardType [%c] ", pReqQueryAccount->IdCardType);
		LOG("CustType [%c] ", pReqQueryAccount->CustType);
		LOG("VerifyCertNoFlag [%c] ", pReqQueryAccount->VerifyCertNoFlag);
		LOG("BankAccType [%c] ", pReqQueryAccount->BankAccType);
		LOG("BankSecuAccType [%c] ", pReqQueryAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pReqQueryAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pReqQueryAccount->SecuPwdFlag);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQueryBankAccountMoneyByFuture>\n");
};

void CTraderSpi::OnRtnOpenAccountByBank(CThostFtdcOpenAccountField *pOpenAccount)
{
	LOG("<OnRtnOpenAccountByBank> ");
	if (pOpenAccount)
	{
		LOG("TradeCode [%s] ", pOpenAccount->TradeCode);
		LOG("BankID [%s] ", pOpenAccount->BankID);
		LOG("BankBranchID [%s] ", pOpenAccount->BankBranchID);
		LOG("BrokerID [%s] ", pOpenAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pOpenAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pOpenAccount->TradeDate);
		LOG("TradeTime [%s] ", pOpenAccount->TradeTime);
		LOG("BankSerial [%s] ", pOpenAccount->BankSerial);
		LOG("TradingDay [%s] ", pOpenAccount->TradingDay);
		LOG("CustomerName [%s] ", pOpenAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pOpenAccount->IdentifiedCardNo);
		LOG("CountryCode [%s] ", pOpenAccount->CountryCode);
		LOG("Address [%s] ", pOpenAccount->Address);
		LOG("ZipCode [%s] ", pOpenAccount->ZipCode);
		LOG("Telephone [%s] ", pOpenAccount->Telephone);
		LOG("MobilePhone [%s] ", pOpenAccount->MobilePhone);
		LOG("Fax [%s] ", pOpenAccount->Fax);
		LOG("EMail [%s] ", pOpenAccount->EMail);
		LOG("BankAccount [%s] ", pOpenAccount->BankAccount);
		LOG("BankPassWord [%s] ", pOpenAccount->BankPassWord);
		LOG("AccountID [%s] ", pOpenAccount->AccountID);
		LOG("Password [%s] ", pOpenAccount->Password);
		LOG("CurrencyID [%s] ", pOpenAccount->CurrencyID);
		LOG("Digest [%s] ", pOpenAccount->Digest);
		LOG("DeviceID [%s] ", pOpenAccount->DeviceID);
		LOG("BrokerIDByBank [%s] ", pOpenAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pOpenAccount->BankSecuAcc);
		LOG("OperNo [%s] ", pOpenAccount->OperNo);
		LOG("UserID [%s] ", pOpenAccount->UserID);
		LOG("ErrorMsg [%s] ", pOpenAccount->ErrorMsg);
		LOG("LongCustomerName [%s] ", pOpenAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pOpenAccount->PlateSerial);
		LOG("SessionID [%d] ", pOpenAccount->SessionID);
		LOG("InstallID [%d] ", pOpenAccount->InstallID);
		LOG("TID [%d] ", pOpenAccount->TID);
		LOG("ErrorID [%d] ", pOpenAccount->ErrorID);
		LOG("LastFragment [%c] ", pOpenAccount->LastFragment);
		LOG("IdCardType [%c] ", pOpenAccount->IdCardType);
		LOG("Gender [%c] ", pOpenAccount->Gender);
		LOG("CustType [%c] ", pOpenAccount->CustType);
		LOG("MoneyAccountStatus [%c] ", pOpenAccount->MoneyAccountStatus);
		LOG("VerifyCertNoFlag [%c] ", pOpenAccount->VerifyCertNoFlag);
		LOG("CashExchangeCode [%c] ", pOpenAccount->CashExchangeCode);
		LOG("BankAccType [%c] ", pOpenAccount->BankAccType);
		LOG("BankSecuAccType [%c] ", pOpenAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pOpenAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pOpenAccount->SecuPwdFlag);
	}
	LOG("</OnRtnOpenAccountByBank>\n");
};
void CTraderSpi::OnRtnCancelAccountByBank(CThostFtdcCancelAccountField *pCancelAccount)
{
	LOG("<OnRtnCancelAccountByBank> ");
	if (pCancelAccount)
	{
		LOG("TradeCode [%s] ", pCancelAccount->TradeCode);
		LOG("BankID [%s] ", pCancelAccount->BankID);
		LOG("BankBranchID [%s] ", pCancelAccount->BankBranchID);
		LOG("BrokerID [%s] ", pCancelAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pCancelAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pCancelAccount->TradeDate);
		LOG("TradeTime [%s] ", pCancelAccount->TradeTime);
		LOG("BankSerial [%s] ", pCancelAccount->BankSerial);
		LOG("TradingDay [%s] ", pCancelAccount->TradingDay);
		LOG("CustomerName [%s] ", pCancelAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pCancelAccount->IdentifiedCardNo);
		LOG("CountryCode [%s] ", pCancelAccount->CountryCode);
		LOG("Address [%s] ", pCancelAccount->Address);
		LOG("ZipCode [%s] ", pCancelAccount->ZipCode);
		LOG("Telephone [%s] ", pCancelAccount->Telephone);
		LOG("MobilePhone [%s] ", pCancelAccount->MobilePhone);
		LOG("Fax [%s] ", pCancelAccount->Fax);
		LOG("EMail [%s] ", pCancelAccount->EMail);
		LOG("BankAccount [%s] ", pCancelAccount->BankAccount);
		LOG("BankPassWord [%s] ", pCancelAccount->BankPassWord);
		LOG("AccountID [%s] ", pCancelAccount->AccountID);
		LOG("Password [%s] ", pCancelAccount->Password);
		LOG("CurrencyID [%s] ", pCancelAccount->CurrencyID);
		LOG("Digest [%s] ", pCancelAccount->Digest);
		LOG("DeviceID [%s] ", pCancelAccount->DeviceID);
		LOG("BrokerIDByBank [%s] ", pCancelAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s] ", pCancelAccount->BankSecuAcc);
		LOG("OperNo [%s] ", pCancelAccount->OperNo);
		LOG("UserID [%s] ", pCancelAccount->UserID);
		LOG("ErrorMsg [%s] ", pCancelAccount->ErrorMsg);
		LOG("LongCustomerName [%s] ", pCancelAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pCancelAccount->PlateSerial);
		LOG("SessionID [%d] ", pCancelAccount->SessionID);
		LOG("InstallID [%d] ", pCancelAccount->InstallID);
		LOG("TID [%d] ", pCancelAccount->TID);
		LOG("ErrorID [%d] ", pCancelAccount->ErrorID);
		LOG("LastFragment [%c] ", pCancelAccount->LastFragment);
		LOG("IdCardType [%c] ", pCancelAccount->IdCardType);
		LOG("Gender [%c] ", pCancelAccount->Gender);
		LOG("CustType [%c] ", pCancelAccount->CustType);
		LOG("MoneyAccountStatus [%c] ", pCancelAccount->MoneyAccountStatus);
		LOG("VerifyCertNoFlag [%c] ", pCancelAccount->VerifyCertNoFlag);
		LOG("CashExchangeCode [%c] ", pCancelAccount->CashExchangeCode);
		LOG("BankAccType [%c] ", pCancelAccount->BankAccType);
		LOG("BankSecuAccType [%c] ", pCancelAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c] ", pCancelAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pCancelAccount->SecuPwdFlag);
	}
	LOG("</OnRtnCancelAccountByBank>\n");
};
void CTraderSpi::OnRtnChangeAccountByBank(CThostFtdcChangeAccountField *pChangeAccount)
{
	LOG("<OnRtnChangeAccountByBank> ");
	if (pChangeAccount)
	{
		LOG("TradeCode [%s] ", pChangeAccount->TradeCode);
		LOG("BankID [%s] ", pChangeAccount->BankID);
		LOG("BankBranchID [%s] ", pChangeAccount->BankBranchID);
		LOG("BrokerID [%s] ", pChangeAccount->BrokerID);
		LOG("BrokerBranchID [%s] ", pChangeAccount->BrokerBranchID);
		LOG("TradeDate [%s] ", pChangeAccount->TradeDate);
		LOG("TradeTime [%s] ", pChangeAccount->TradeTime);
		LOG("BankSerial [%s] ", pChangeAccount->BankSerial);
		LOG("TradingDay [%s] ", pChangeAccount->TradingDay);
		LOG("CustomerName [%s] ", pChangeAccount->CustomerName);
		LOG("IdentifiedCardNo [%s] ", pChangeAccount->IdentifiedCardNo);
		LOG("CountryCode [%s] ", pChangeAccount->CountryCode);
		LOG("Address [%s] ", pChangeAccount->Address);
		LOG("ZipCode [%s] ", pChangeAccount->ZipCode);
		LOG("Telephone [%s] ", pChangeAccount->Telephone);
		LOG("MobilePhone [%s] ", pChangeAccount->MobilePhone);
		LOG("Fax [%s] ", pChangeAccount->Fax);
		LOG("EMail [%s] ", pChangeAccount->EMail);
		LOG("BankAccount [%s] ", pChangeAccount->BankAccount);
		LOG("BankPassWord [%s] ", pChangeAccount->BankPassWord);
		LOG("NewBankAccount [%s] ", pChangeAccount->NewBankAccount);
		LOG("NewBankPassWord [%s] ", pChangeAccount->NewBankPassWord);
		LOG("AccountID [%s] ", pChangeAccount->AccountID);
		LOG("Password [%s] ", pChangeAccount->Password);
		LOG("CurrencyID [%s] ", pChangeAccount->CurrencyID);
		LOG("BrokerIDByBank [%s] ", pChangeAccount->BrokerIDByBank);
		LOG("Digest [%s] ", pChangeAccount->Digest);
		LOG("ErrorMsg [%s] ", pChangeAccount->ErrorMsg);
		LOG("LongCustomerName [%s] ", pChangeAccount->LongCustomerName);
		LOG("PlateSerial [%d] ", pChangeAccount->PlateSerial);
		LOG("SessionID [%d] ", pChangeAccount->SessionID);
		LOG("InstallID [%d] ", pChangeAccount->InstallID);
		LOG("TID [%d] ", pChangeAccount->TID);
		LOG("ErrorID [%d] ", pChangeAccount->ErrorID);
		LOG("LastFragment [%c] ", pChangeAccount->LastFragment);
		LOG("IdCardType [%c] ", pChangeAccount->IdCardType);
		LOG("Gender [%c] ", pChangeAccount->Gender);
		LOG("CustType [%c] ", pChangeAccount->CustType);
		LOG("MoneyAccountStatus [%c] ", pChangeAccount->MoneyAccountStatus);
		LOG("BankAccType [%c] ", pChangeAccount->BankAccType);
		LOG("VerifyCertNoFlag [%c] ", pChangeAccount->VerifyCertNoFlag);
		LOG("BankPwdFlag [%c] ", pChangeAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c] ", pChangeAccount->SecuPwdFlag);
	}
	LOG("</OnRtnChangeAccountByBank>\n");
};
void CTraderSpi::OnRspQryClassifiedInstrument(CThostFtdcInstrumentField *pInstrument, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryClassifiedInstrument> ");
	if (pInstrument)
	{
		LOG("reserve1 [%s] ", pInstrument->reserve1);
		LOG("ExchangeID [%s] ", pInstrument->ExchangeID);
		LOG("InstrumentName [%s] ", pInstrument->InstrumentName);
		LOG("reserve2 [%s] ", pInstrument->reserve2);
		LOG("reserve3 [%s] ", pInstrument->reserve3);
		LOG("CreateDate [%s] ", pInstrument->CreateDate);
		LOG("OpenDate [%s] ", pInstrument->OpenDate);
		LOG("ExpireDate [%s] ", pInstrument->ExpireDate);
		LOG("StartDelivDate [%s] ", pInstrument->StartDelivDate);
		LOG("EndDelivDate [%s] ", pInstrument->EndDelivDate);
		LOG("reserve4 [%s] ", pInstrument->reserve4);
		LOG("InstrumentID [%s] ", pInstrument->InstrumentID);
		LOG("ExchangeInstID [%s] ", pInstrument->ExchangeInstID);
		LOG("ProductID [%s] ", pInstrument->ProductID);
		LOG("UnderlyingInstrID [%s] ", pInstrument->UnderlyingInstrID);
		LOG("DeliveryYear [%d] ", pInstrument->DeliveryYear);
		LOG("DeliveryMonth [%d] ", pInstrument->DeliveryMonth);
		LOG("MaxMarketOrderVolume [%d] ", pInstrument->MaxMarketOrderVolume);
		LOG("MinMarketOrderVolume [%d] ", pInstrument->MinMarketOrderVolume);
		LOG("MaxLimitOrderVolume [%d] ", pInstrument->MaxLimitOrderVolume);
		LOG("MinLimitOrderVolume [%d] ", pInstrument->MinLimitOrderVolume);
		LOG("VolumeMultiple [%d] ", pInstrument->VolumeMultiple);
		LOG("IsTrading [%d] ", pInstrument->IsTrading);
		LOG("ProductClass [%c] ", pInstrument->ProductClass);
		LOG("InstLifePhase [%c] ", pInstrument->InstLifePhase);
		LOG("PositionType [%c] ", pInstrument->PositionType);
		LOG("PositionDateType [%c] ", pInstrument->PositionDateType);
		LOG("MaxMarginSideAlgorithm [%c] ", pInstrument->MaxMarginSideAlgorithm);
		LOG("OptionsType [%c] ", pInstrument->OptionsType);
		LOG("CombinationType [%c] ", pInstrument->CombinationType);
		LOG("PriceTick [%.8lf] ", pInstrument->PriceTick);
		LOG("LongMarginRatio [%.8lf] ", pInstrument->LongMarginRatio);
		LOG("ShortMarginRatio [%.8lf] ", pInstrument->ShortMarginRatio);
		LOG("StrikePrice [%.8lf] ", pInstrument->StrikePrice);
		LOG("UnderlyingMultiple [%.8lf] ", pInstrument->UnderlyingMultiple);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryClassifiedInstrument>\n");
};

void CTraderSpi::OnRspQryCombPromotionParam(CThostFtdcCombPromotionParamField *pCombPromotionParam, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryCombPromotionParam> ");
	if (pCombPromotionParam)
	{
		LOG("ExchangeID [%s] ", pCombPromotionParam->ExchangeID);
		LOG("InstrumentID [%s] ", pCombPromotionParam->InstrumentID);
		LOG("CombHedgeFlag [%s] ", pCombPromotionParam->CombHedgeFlag);
		LOG("Xparameter [%.8lf] ", pCombPromotionParam->Xparameter);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryCombPromotionParam>\n");
};

void CTraderSpi::OnRspQryRiskSettleInvstPosition(CThostFtdcRiskSettleInvstPositionField *pRiskSettleInvstPosition, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryRiskSettleInvstPosition> ");
	if (pRiskSettleInvstPosition)
	{
		LOG("InstrumentID [%s] ", pRiskSettleInvstPosition->InstrumentID);
		LOG("BrokerID [%s] ", pRiskSettleInvstPosition->BrokerID);
		LOG("InvestorID [%s] ", pRiskSettleInvstPosition->InvestorID);
		LOG("TradingDay [%s] ", pRiskSettleInvstPosition->TradingDay);
		LOG("ExchangeID [%s] ", pRiskSettleInvstPosition->ExchangeID);
		LOG("InvestUnitID [%s] ", pRiskSettleInvstPosition->InvestUnitID);
		LOG("YdPosition [%d] ", pRiskSettleInvstPosition->YdPosition);
		LOG("Position [%d] ", pRiskSettleInvstPosition->Position);
		LOG("LongFrozen [%d] ", pRiskSettleInvstPosition->LongFrozen);
		LOG("ShortFrozen [%d] ", pRiskSettleInvstPosition->ShortFrozen);
		LOG("OpenVolume [%d] ", pRiskSettleInvstPosition->OpenVolume);
		LOG("CloseVolume [%d] ", pRiskSettleInvstPosition->CloseVolume);
		LOG("SettlementID [%d] ", pRiskSettleInvstPosition->SettlementID);
		LOG("CombPosition [%d] ", pRiskSettleInvstPosition->CombPosition);
		LOG("CombLongFrozen [%d] ", pRiskSettleInvstPosition->CombLongFrozen);
		LOG("CombShortFrozen [%d] ", pRiskSettleInvstPosition->CombShortFrozen);
		LOG("TodayPosition [%d] ", pRiskSettleInvstPosition->TodayPosition);
		LOG("StrikeFrozen [%d] ", pRiskSettleInvstPosition->StrikeFrozen);
		LOG("AbandonFrozen [%d] ", pRiskSettleInvstPosition->AbandonFrozen);
		LOG("YdStrikeFrozen [%d] ", pRiskSettleInvstPosition->YdStrikeFrozen);
		LOG("TasPosition [%d] ", pRiskSettleInvstPosition->TasPosition);
		LOG("PosiDirection [%c] ", pRiskSettleInvstPosition->PosiDirection);
		LOG("HedgeFlag [%c] ", pRiskSettleInvstPosition->HedgeFlag);
		LOG("PositionDate [%c] ", pRiskSettleInvstPosition->PositionDate);
		LOG("LongFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->LongFrozenAmount);
		LOG("ShortFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->ShortFrozenAmount);
		LOG("OpenAmount [%.8lf] ", pRiskSettleInvstPosition->OpenAmount);
		LOG("CloseAmount [%.8lf] ", pRiskSettleInvstPosition->CloseAmount);
		LOG("PositionCost [%.8lf] ", pRiskSettleInvstPosition->PositionCost);
		LOG("PreMargin [%.8lf] ", pRiskSettleInvstPosition->PreMargin);
		LOG("UseMargin [%.8lf] ", pRiskSettleInvstPosition->UseMargin);
		LOG("FrozenMargin [%.8lf] ", pRiskSettleInvstPosition->FrozenMargin);
		LOG("FrozenCash [%.8lf] ", pRiskSettleInvstPosition->FrozenCash);
		LOG("FrozenCommission [%.8lf] ", pRiskSettleInvstPosition->FrozenCommission);
		LOG("CashIn [%.8lf] ", pRiskSettleInvstPosition->CashIn);
		LOG("Commission [%.8lf] ", pRiskSettleInvstPosition->Commission);
		LOG("CloseProfit [%.8lf] ", pRiskSettleInvstPosition->CloseProfit);
		LOG("PositionProfit [%.8lf] ", pRiskSettleInvstPosition->PositionProfit);
		LOG("PreSettlementPrice [%.8lf] ", pRiskSettleInvstPosition->PreSettlementPrice);
		LOG("SettlementPrice [%.8lf] ", pRiskSettleInvstPosition->SettlementPrice);
		LOG("OpenCost [%.8lf] ", pRiskSettleInvstPosition->OpenCost);
		LOG("ExchangeMargin [%.8lf] ", pRiskSettleInvstPosition->ExchangeMargin);
		LOG("CloseProfitByDate [%.8lf] ", pRiskSettleInvstPosition->CloseProfitByDate);
		LOG("CloseProfitByTrade [%.8lf] ", pRiskSettleInvstPosition->CloseProfitByTrade);
		LOG("MarginRateByMoney [%.8lf] ", pRiskSettleInvstPosition->MarginRateByMoney);
		LOG("MarginRateByVolume [%.8lf] ", pRiskSettleInvstPosition->MarginRateByVolume);
		LOG("StrikeFrozenAmount [%.8lf] ", pRiskSettleInvstPosition->StrikeFrozenAmount);
		LOG("PositionCostOffset [%.8lf] ", pRiskSettleInvstPosition->PositionCostOffset);
		LOG("TasPositionCost [%.8lf] ", pRiskSettleInvstPosition->TasPositionCost);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryRiskSettleInvstPosition>\n");
};

void CTraderSpi::OnRspQryRiskSettleProductStatus(CThostFtdcRiskSettleProductStatusField *pRiskSettleProductStatus, CThostFtdcRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
	LOG("<OnRspQryRiskSettleProductStatus> ");
	if (pRiskSettleProductStatus)
	{
		LOG("ExchangeID [%s] ", pRiskSettleProductStatus->ExchangeID);
		LOG("ProductID [%s] ", pRiskSettleProductStatus->ProductID);
		LOG("ProductStatus [%c] ", pRiskSettleProductStatus->ProductStatus);
	}
	if (pRspInfo)
	{
		LOG("ErrorMsg [%s] ", pRspInfo->ErrorMsg);
		LOG("ErrorID [%d] ", pRspInfo->ErrorID);
	}
	LOG("nRequestID [%d] ", nRequestID);
	LOG("bIsLast [%d] ", bIsLast);
	LOG("</OnRspQryRiskSettleProductStatus>\n");
};
