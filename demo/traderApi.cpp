#include "stdafx.h"
#include "traderApi.h"
#include <stdio.h>
#include "define.h"
#include <chrono>
#include <ctime>

CThostFtdcTraderApi* CTraderApi::CreateFtdcTraderApi(const char *pszFlowPath /*= ""*/)
{
	return m_pApi = CThostFtdcTraderApi::CreateFtdcTraderApi(pszFlowPath);
}

const char * CTraderApi::GetApiVersion()
{
	return m_pApi->GetApiVersion();
}

//////////////////////////////////////////////////////////////////////////以下可替换模板

void CTraderApi::Release()
{
	LOG("<Release>\n");
	LOG("</Release>\n");

	m_pApi->Release();
};

void CTraderApi::Init()
{
	LOG("[%s] <Init>", time_str);
	LOG("</Init>\n");

	m_pApi->Init();
};

int CTraderApi::Join()
{
	LOG("[%s] <Join>", time_str);
	LOG("</Join>\n");

	return m_pApi->Join();
};
const char* CTraderApi::GetTradingDay()
{
	LOG("<GetTradingDay>\n");
	LOG("</GetTradingDay>\n");

	return m_pApi->GetTradingDay();
};

void CTraderApi::RegisterFront(char* pszFrontAddress)
{
	LOG("[%s] <RegisterFront>", time_str);
	LOG("pszFrontAddress [%s]", pszFrontAddress);
	LOG("</RegisterFront>\n");

	m_pApi->RegisterFront(pszFrontAddress);
}

void CTraderApi::RegisterNameServer(char* pszNsAddress)
{
	LOG("<RegisterNameServer>\n");
	LOG("pszNsAddress [%s]", pszNsAddress);
	LOG("</RegisterNameServer>\n");

	m_pApi->RegisterNameServer(pszNsAddress);
}

void CTraderApi::RegisterFensUserInfo(CThostFtdcFensUserInfoField* pFensUserInfo)
{
	LOG("<RegisterFensUserInfo>\n");
	if (pFensUserInfo)
	{
		LOG("BrokerID [%s]", pFensUserInfo->BrokerID);
		LOG("UserID [%s]", pFensUserInfo->UserID);
		LOG("LoginMode [%c]", pFensUserInfo->LoginMode);
	}
	LOG("</RegisterFensUserInfo>\n");

	m_pApi->RegisterFensUserInfo(pFensUserInfo);
};

void CTraderApi::RegisterSpi(CThostFtdcTraderSpi* pSpi)
{
	m_pApi->RegisterSpi(pSpi);
};

void CTraderApi::SubscribePrivateTopic(THOST_TE_RESUME_TYPE nResumeType)
{
	m_pApi->SubscribePrivateTopic(nResumeType);
}

void CTraderApi::SubscribePublicTopic(THOST_TE_RESUME_TYPE nResumeType)
{
	m_pApi->SubscribePublicTopic(nResumeType);
}

int CTraderApi::ReqAuthenticate(CThostFtdcReqAuthenticateField* pReqAuthenticateField, int nRequestID)
{
	LOG("[%s] <ReqAuthenticate>", time_str);
	if (pReqAuthenticateField)
	{
		LOG("BrokerID [%s]", pReqAuthenticateField->BrokerID);
		LOG("UserID [%s]", pReqAuthenticateField->UserID);
		LOG("UserProductInfo [%s]", pReqAuthenticateField->UserProductInfo);
		LOG("AuthCode [%s]", pReqAuthenticateField->AuthCode);
		LOG("AppID [%s]", pReqAuthenticateField->AppID);
	}
	LOG("nRequestID [%d]", nRequestID);
	return m_pApi->ReqAuthenticate(pReqAuthenticateField, nRequestID);
};


int CTraderApi::RegisterUserSystemInfo(CThostFtdcUserSystemInfoField* pUserSystemInfo)
{
	LOG("<RegisterUserSystemInfo>\n");
	if (pUserSystemInfo)
	{
		LOG("BrokerID [%s]", pUserSystemInfo->BrokerID);
		LOG("UserID [%s]", pUserSystemInfo->UserID);
		LOG("ClientSystemInfo [%s]", pUserSystemInfo->ClientSystemInfo);
		LOG("reserve1 [%s]", pUserSystemInfo->reserve1);
		LOG("ClientLoginTime [%s]", pUserSystemInfo->ClientLoginTime);
		LOG("ClientAppID [%s]", pUserSystemInfo->ClientAppID);
		LOG("ClientPublicIP [%s]", pUserSystemInfo->ClientPublicIP);
		LOG("ClientLoginRemark [%s]", pUserSystemInfo->ClientLoginRemark);
		LOG("ClientSystemInfoLen [%d]", pUserSystemInfo->ClientSystemInfoLen);
		LOG("ClientIPPort [%d]", pUserSystemInfo->ClientIPPort);
	}
	LOG("</RegisterUserSystemInfo>\n");

	return m_pApi->RegisterUserSystemInfo(pUserSystemInfo);
};

int CTraderApi::SubmitUserSystemInfo(CThostFtdcUserSystemInfoField* pUserSystemInfo)
{
	LOG("<SubmitUserSystemInfo>\n");
	if (pUserSystemInfo)
	{
		LOG("BrokerID [%s]", pUserSystemInfo->BrokerID);
		LOG("UserID [%s]", pUserSystemInfo->UserID);
		LOG("ClientSystemInfo [%s]", pUserSystemInfo->ClientSystemInfo);
		LOG("reserve1 [%s]", pUserSystemInfo->reserve1);
		LOG("ClientLoginTime [%s]", pUserSystemInfo->ClientLoginTime);
		LOG("ClientAppID [%s]", pUserSystemInfo->ClientAppID);
		LOG("ClientPublicIP [%s]", pUserSystemInfo->ClientPublicIP);
		LOG("ClientLoginRemark [%s]", pUserSystemInfo->ClientLoginRemark);
		LOG("ClientSystemInfoLen [%d]", pUserSystemInfo->ClientSystemInfoLen);
		LOG("ClientIPPort [%d]", pUserSystemInfo->ClientIPPort);
	}
	LOG("</SubmitUserSystemInfo>\n");

	return m_pApi->SubmitUserSystemInfo(pUserSystemInfo);
};

int CTraderApi::ReqUserLogin(CThostFtdcReqUserLoginField* pReqUserLoginField, int nRequestID)
{
	LOG("[%s] <ReqUserLogin>", time_str);
	if (pReqUserLoginField)
	{
		LOG("TradingDay [%s]", pReqUserLoginField->TradingDay);
		LOG("BrokerID [%s]", pReqUserLoginField->BrokerID);
		LOG("UserID [%s]", pReqUserLoginField->UserID);
		LOG("Password [%s]", pReqUserLoginField->Password);
		LOG("UserProductInfo [%s]", pReqUserLoginField->UserProductInfo);
		LOG("InterfaceProductInfo [%s]", pReqUserLoginField->InterfaceProductInfo);
		LOG("ProtocolInfo [%s]", pReqUserLoginField->ProtocolInfo);
		LOG("MacAddress [%s]", pReqUserLoginField->MacAddress);
		LOG("OneTimePassword [%s]", pReqUserLoginField->OneTimePassword);
		LOG("reserve1 [%s]", pReqUserLoginField->reserve1);
		LOG("LoginRemark [%s]", pReqUserLoginField->LoginRemark);
		LOG("ClientIPAddress [%s]", pReqUserLoginField->ClientIPAddress);
		LOG("ClientIPPort [%d]", pReqUserLoginField->ClientIPPort);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserLogin>\n");

	return m_pApi->ReqUserLogin(pReqUserLoginField, nRequestID);
};


int CTraderApi::ReqUserLogout(CThostFtdcUserLogoutField* pUserLogout, int nRequestID)
{
	LOG("<ReqUserLogout>\n");
	if (pUserLogout)
	{
		LOG("BrokerID [%s]", pUserLogout->BrokerID);
		LOG("UserID [%s]", pUserLogout->UserID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserLogout>\n");

	return m_pApi->ReqUserLogout(pUserLogout, nRequestID);
};


int CTraderApi::ReqUserPasswordUpdate(CThostFtdcUserPasswordUpdateField* pUserPasswordUpdate, int nRequestID)
{
	LOG("<ReqUserPasswordUpdate>\n");
	if (pUserPasswordUpdate)
	{
		LOG("BrokerID [%s]", pUserPasswordUpdate->BrokerID);
		LOG("UserID [%s]", pUserPasswordUpdate->UserID);
		LOG("OldPassword [%s]", pUserPasswordUpdate->OldPassword);
		LOG("NewPassword [%s]", pUserPasswordUpdate->NewPassword);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserPasswordUpdate>\n");

	return m_pApi->ReqUserPasswordUpdate(pUserPasswordUpdate, nRequestID);
};


int CTraderApi::ReqTradingAccountPasswordUpdate(CThostFtdcTradingAccountPasswordUpdateField* pTradingAccountPasswordUpdate, int nRequestID)
{
	LOG("<ReqTradingAccountPasswordUpdate>\n");
	if (pTradingAccountPasswordUpdate)
	{
		LOG("BrokerID [%s]", pTradingAccountPasswordUpdate->BrokerID);
		LOG("AccountID [%s]", pTradingAccountPasswordUpdate->AccountID);
		LOG("OldPassword [%s]", pTradingAccountPasswordUpdate->OldPassword);
		LOG("NewPassword [%s]", pTradingAccountPasswordUpdate->NewPassword);
		LOG("CurrencyID [%s]", pTradingAccountPasswordUpdate->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqTradingAccountPasswordUpdate>\n");

	return m_pApi->ReqTradingAccountPasswordUpdate(pTradingAccountPasswordUpdate, nRequestID);
};


int CTraderApi::ReqUserAuthMethod(CThostFtdcReqUserAuthMethodField* pReqUserAuthMethod, int nRequestID)
{
	LOG("<ReqUserAuthMethod>\n");
	if (pReqUserAuthMethod)
	{
		LOG("TradingDay [%s]", pReqUserAuthMethod->TradingDay);
		LOG("BrokerID [%s]", pReqUserAuthMethod->BrokerID);
		LOG("UserID [%s]", pReqUserAuthMethod->UserID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserAuthMethod>\n");

	return m_pApi->ReqUserAuthMethod(pReqUserAuthMethod, nRequestID);
};


int CTraderApi::ReqGenUserCaptcha(CThostFtdcReqGenUserCaptchaField* pReqGenUserCaptcha, int nRequestID)
{
	LOG("<ReqGenUserCaptcha>\n");
	if (pReqGenUserCaptcha)
	{
		LOG("TradingDay [%s]", pReqGenUserCaptcha->TradingDay);
		LOG("BrokerID [%s]", pReqGenUserCaptcha->BrokerID);
		LOG("UserID [%s]", pReqGenUserCaptcha->UserID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqGenUserCaptcha>\n");

	return m_pApi->ReqGenUserCaptcha(pReqGenUserCaptcha, nRequestID);
};


int CTraderApi::ReqGenUserText(CThostFtdcReqGenUserTextField* pReqGenUserText, int nRequestID)
{
	LOG("<ReqGenUserText>\n");
	if (pReqGenUserText)
	{
		LOG("TradingDay [%s]", pReqGenUserText->TradingDay);
		LOG("BrokerID [%s]", pReqGenUserText->BrokerID);
		LOG("UserID [%s]", pReqGenUserText->UserID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqGenUserText>\n");

	return m_pApi->ReqGenUserText(pReqGenUserText, nRequestID);
};


int CTraderApi::ReqUserLoginWithCaptcha(CThostFtdcReqUserLoginWithCaptchaField* pReqUserLoginWithCaptcha, int nRequestID)
{
	LOG("<ReqUserLoginWithCaptcha>\n");
	if (pReqUserLoginWithCaptcha)
	{
		LOG("TradingDay [%s]", pReqUserLoginWithCaptcha->TradingDay);
		LOG("BrokerID [%s]", pReqUserLoginWithCaptcha->BrokerID);
		LOG("UserID [%s]", pReqUserLoginWithCaptcha->UserID);
		LOG("Password [%s]", pReqUserLoginWithCaptcha->Password);
		LOG("UserProductInfo [%s]", pReqUserLoginWithCaptcha->UserProductInfo);
		LOG("InterfaceProductInfo [%s]", pReqUserLoginWithCaptcha->InterfaceProductInfo);
		LOG("ProtocolInfo [%s]", pReqUserLoginWithCaptcha->ProtocolInfo);
		LOG("MacAddress [%s]", pReqUserLoginWithCaptcha->MacAddress);
		LOG("reserve1 [%s]", pReqUserLoginWithCaptcha->reserve1);
		LOG("LoginRemark [%s]", pReqUserLoginWithCaptcha->LoginRemark);
		LOG("Captcha [%s]", pReqUserLoginWithCaptcha->Captcha);
		LOG("ClientIPAddress [%s]", pReqUserLoginWithCaptcha->ClientIPAddress);
		LOG("ClientIPPort [%d]", pReqUserLoginWithCaptcha->ClientIPPort);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserLoginWithCaptcha>\n");

	return m_pApi->ReqUserLoginWithCaptcha(pReqUserLoginWithCaptcha, nRequestID);
};


int CTraderApi::ReqUserLoginWithText(CThostFtdcReqUserLoginWithTextField* pReqUserLoginWithText, int nRequestID)
{
	LOG("<ReqUserLoginWithText>\n");
	if (pReqUserLoginWithText)
	{
		LOG("TradingDay [%s]", pReqUserLoginWithText->TradingDay);
		LOG("BrokerID [%s]", pReqUserLoginWithText->BrokerID);
		LOG("UserID [%s]", pReqUserLoginWithText->UserID);
		LOG("Password [%s]", pReqUserLoginWithText->Password);
		LOG("UserProductInfo [%s]", pReqUserLoginWithText->UserProductInfo);
		LOG("InterfaceProductInfo [%s]", pReqUserLoginWithText->InterfaceProductInfo);
		LOG("ProtocolInfo [%s]", pReqUserLoginWithText->ProtocolInfo);
		LOG("MacAddress [%s]", pReqUserLoginWithText->MacAddress);
		LOG("reserve1 [%s]", pReqUserLoginWithText->reserve1);
		LOG("LoginRemark [%s]", pReqUserLoginWithText->LoginRemark);
		LOG("Text [%s]", pReqUserLoginWithText->Text);
		LOG("ClientIPAddress [%s]", pReqUserLoginWithText->ClientIPAddress);
		LOG("ClientIPPort [%d]", pReqUserLoginWithText->ClientIPPort);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserLoginWithText>\n");

	return m_pApi->ReqUserLoginWithText(pReqUserLoginWithText, nRequestID);
};


int CTraderApi::ReqUserLoginWithOTP(CThostFtdcReqUserLoginWithOTPField* pReqUserLoginWithOTP, int nRequestID)
{
	LOG("<ReqUserLoginWithOTP>\n");
	if (pReqUserLoginWithOTP)
	{
		LOG("TradingDay [%s]", pReqUserLoginWithOTP->TradingDay);
		LOG("BrokerID [%s]", pReqUserLoginWithOTP->BrokerID);
		LOG("UserID [%s]", pReqUserLoginWithOTP->UserID);
		LOG("Password [%s]", pReqUserLoginWithOTP->Password);
		LOG("UserProductInfo [%s]", pReqUserLoginWithOTP->UserProductInfo);
		LOG("InterfaceProductInfo [%s]", pReqUserLoginWithOTP->InterfaceProductInfo);
		LOG("ProtocolInfo [%s]", pReqUserLoginWithOTP->ProtocolInfo);
		LOG("MacAddress [%s]", pReqUserLoginWithOTP->MacAddress);
		LOG("reserve1 [%s]", pReqUserLoginWithOTP->reserve1);
		LOG("LoginRemark [%s]", pReqUserLoginWithOTP->LoginRemark);
		LOG("OTPPassword [%s]", pReqUserLoginWithOTP->OTPPassword);
		LOG("ClientIPAddress [%s]", pReqUserLoginWithOTP->ClientIPAddress);
		LOG("ClientIPPort [%d]", pReqUserLoginWithOTP->ClientIPPort);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqUserLoginWithOTP>\n");

	return m_pApi->ReqUserLoginWithOTP(pReqUserLoginWithOTP, nRequestID);
};


int CTraderApi::ReqOrderInsert(CThostFtdcInputOrderField* pInputOrder, int nRequestID)
{
	LOG("[%s] <ReqOrderInsert>", time_str);
	if (pInputOrder)
	{
		LOG("BrokerID [%s]", pInputOrder->BrokerID);
		LOG("InvestorID [%s]", pInputOrder->InvestorID);
		LOG("reserve1 [%s]", pInputOrder->reserve1);
		LOG("OrderRef [%s]", pInputOrder->OrderRef);
		LOG("UserID [%s]", pInputOrder->UserID);
		LOG("CombOffsetFlag [%s]", pInputOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s]", pInputOrder->CombHedgeFlag);
		LOG("GTDDate [%s]", pInputOrder->GTDDate);
		LOG("BusinessUnit [%s]", pInputOrder->BusinessUnit);
		LOG("ExchangeID [%s]", pInputOrder->ExchangeID);
		LOG("InvestUnitID [%s]", pInputOrder->InvestUnitID);
		LOG("AccountID [%s]", pInputOrder->AccountID);
		LOG("CurrencyID [%s]", pInputOrder->CurrencyID);
		LOG("ClientID [%s]", pInputOrder->ClientID);
		LOG("reserve2 [%s]", pInputOrder->reserve2);
		LOG("MacAddress [%s]", pInputOrder->MacAddress);
		LOG("InstrumentID [%s]", pInputOrder->InstrumentID);
		LOG("IPAddress [%s]", pInputOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d]", pInputOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d]", pInputOrder->MinVolume);
		LOG("IsAutoSuspend [%d]", pInputOrder->IsAutoSuspend);
		LOG("RequestID [%d]", pInputOrder->RequestID);
		LOG("UserForceClose [%d]", pInputOrder->UserForceClose);
		LOG("IsSwapOrder [%d]", pInputOrder->IsSwapOrder);
		LOG("OrderPriceType [%c]", pInputOrder->OrderPriceType);
		LOG("Direction [%c]", pInputOrder->Direction);
		LOG("TimeCondition [%c]", pInputOrder->TimeCondition);
		LOG("VolumeCondition [%c]", pInputOrder->VolumeCondition);
		LOG("ContingentCondition [%c]", pInputOrder->ContingentCondition);
		LOG("ForceCloseReason [%c]", pInputOrder->ForceCloseReason);
		LOG("LimitPrice [%.8lf]", pInputOrder->LimitPrice);
		LOG("StopPrice [%.8lf]", pInputOrder->StopPrice);
	}
	LOG("nRequestID [%d]", nRequestID);

	return m_pApi->ReqOrderInsert(pInputOrder, nRequestID);
};


int CTraderApi::ReqParkedOrderInsert(CThostFtdcParkedOrderField* pParkedOrder, int nRequestID)
{
	LOG("<ReqParkedOrderInsert>\n");
	if (pParkedOrder)
	{
		LOG("BrokerID [%s]", pParkedOrder->BrokerID);
		LOG("InvestorID [%s]", pParkedOrder->InvestorID);
		LOG("reserve1 [%s]", pParkedOrder->reserve1);
		LOG("OrderRef [%s]", pParkedOrder->OrderRef);
		LOG("UserID [%s]", pParkedOrder->UserID);
		LOG("CombOffsetFlag [%s]", pParkedOrder->CombOffsetFlag);
		LOG("CombHedgeFlag [%s]", pParkedOrder->CombHedgeFlag);
		LOG("GTDDate [%s]", pParkedOrder->GTDDate);
		LOG("BusinessUnit [%s]", pParkedOrder->BusinessUnit);
		LOG("ExchangeID [%s]", pParkedOrder->ExchangeID);
		LOG("ParkedOrderID [%s]", pParkedOrder->ParkedOrderID);
		LOG("ErrorMsg [%s]", pParkedOrder->ErrorMsg);
		LOG("AccountID [%s]", pParkedOrder->AccountID);
		LOG("CurrencyID [%s]", pParkedOrder->CurrencyID);
		LOG("ClientID [%s]", pParkedOrder->ClientID);
		LOG("InvestUnitID [%s]", pParkedOrder->InvestUnitID);
		LOG("reserve2 [%s]", pParkedOrder->reserve2);
		LOG("MacAddress [%s]", pParkedOrder->MacAddress);
		LOG("InstrumentID [%s]", pParkedOrder->InstrumentID);
		LOG("IPAddress [%s]", pParkedOrder->IPAddress);
		LOG("VolumeTotalOriginal [%d]", pParkedOrder->VolumeTotalOriginal);
		LOG("MinVolume [%d]", pParkedOrder->MinVolume);
		LOG("IsAutoSuspend [%d]", pParkedOrder->IsAutoSuspend);
		LOG("RequestID [%d]", pParkedOrder->RequestID);
		LOG("UserForceClose [%d]", pParkedOrder->UserForceClose);
		LOG("ErrorID [%d]", pParkedOrder->ErrorID);
		LOG("IsSwapOrder [%d]", pParkedOrder->IsSwapOrder);
		LOG("OrderPriceType [%c]", pParkedOrder->OrderPriceType);
		LOG("Direction [%c]", pParkedOrder->Direction);
		LOG("TimeCondition [%c]", pParkedOrder->TimeCondition);
		LOG("VolumeCondition [%c]", pParkedOrder->VolumeCondition);
		LOG("ContingentCondition [%c]", pParkedOrder->ContingentCondition);
		LOG("ForceCloseReason [%c]", pParkedOrder->ForceCloseReason);
		LOG("UserType [%c]", pParkedOrder->UserType);
		LOG("Status [%c]", pParkedOrder->Status);
		LOG("LimitPrice [%.8lf]", pParkedOrder->LimitPrice);
		LOG("StopPrice [%.8lf]", pParkedOrder->StopPrice);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqParkedOrderInsert>\n");

	return m_pApi->ReqParkedOrderInsert(pParkedOrder, nRequestID);
};


int CTraderApi::ReqParkedOrderAction(CThostFtdcParkedOrderActionField* pParkedOrderAction, int nRequestID)
{
	LOG("<ReqParkedOrderAction>\n");
	if (pParkedOrderAction)
	{
		LOG("BrokerID [%s]", pParkedOrderAction->BrokerID);
		LOG("InvestorID [%s]", pParkedOrderAction->InvestorID);
		LOG("OrderRef [%s]", pParkedOrderAction->OrderRef);
		LOG("ExchangeID [%s]", pParkedOrderAction->ExchangeID);
		LOG("OrderSysID [%s]", pParkedOrderAction->OrderSysID);
		LOG("UserID [%s]", pParkedOrderAction->UserID);
		LOG("reserve1 [%s]", pParkedOrderAction->reserve1);
		LOG("ParkedOrderActionID [%s]", pParkedOrderAction->ParkedOrderActionID);
		LOG("ErrorMsg [%s]", pParkedOrderAction->ErrorMsg);
		LOG("InvestUnitID [%s]", pParkedOrderAction->InvestUnitID);
		LOG("reserve2 [%s]", pParkedOrderAction->reserve2);
		LOG("MacAddress [%s]", pParkedOrderAction->MacAddress);
		LOG("InstrumentID [%s]", pParkedOrderAction->InstrumentID);
		LOG("IPAddress [%s]", pParkedOrderAction->IPAddress);
		LOG("OrderActionRef [%d]", pParkedOrderAction->OrderActionRef);
		LOG("RequestID [%d]", pParkedOrderAction->RequestID);
		LOG("FrontID [%d]", pParkedOrderAction->FrontID);
		LOG("SessionID [%d]", pParkedOrderAction->SessionID);
		LOG("VolumeChange [%d]", pParkedOrderAction->VolumeChange);
		LOG("ErrorID [%d]", pParkedOrderAction->ErrorID);
		LOG("ActionFlag [%c]", pParkedOrderAction->ActionFlag);
		LOG("UserType [%c]", pParkedOrderAction->UserType);
		LOG("Status [%c]", pParkedOrderAction->Status);
		LOG("LimitPrice [%.8lf]", pParkedOrderAction->LimitPrice);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqParkedOrderAction>\n");

	return m_pApi->ReqParkedOrderAction(pParkedOrderAction, nRequestID);
};


int CTraderApi::ReqOrderAction(CThostFtdcInputOrderActionField* pInputOrderAction, int nRequestID)
{
	LOG("[%s] <ReqOrderAction>", time_str);
	if (pInputOrderAction)
	{
		LOG("BrokerID [%s]", pInputOrderAction->BrokerID);
		LOG("InvestorID [%s]", pInputOrderAction->InvestorID);
		LOG("OrderRef [%s]", pInputOrderAction->OrderRef);
		LOG("ExchangeID [%s]", pInputOrderAction->ExchangeID);
		LOG("OrderSysID [%s]", pInputOrderAction->OrderSysID);
		LOG("UserID [%s]", pInputOrderAction->UserID);
		LOG("reserve1 [%s]", pInputOrderAction->reserve1);
		LOG("InvestUnitID [%s]", pInputOrderAction->InvestUnitID);
		LOG("reserve2 [%s]", pInputOrderAction->reserve2);
		LOG("MacAddress [%s]", pInputOrderAction->MacAddress);
		LOG("InstrumentID [%s]", pInputOrderAction->InstrumentID);
		LOG("IPAddress [%s]", pInputOrderAction->IPAddress);
		LOG("OrderActionRef [%d]", pInputOrderAction->OrderActionRef);
		LOG("RequestID [%d]", pInputOrderAction->RequestID);
		LOG("FrontID [%d]", pInputOrderAction->FrontID);
		LOG("SessionID [%d]", pInputOrderAction->SessionID);
		LOG("VolumeChange [%d]", pInputOrderAction->VolumeChange);
		LOG("ActionFlag [%c]", pInputOrderAction->ActionFlag);
		LOG("LimitPrice [%.8lf]", pInputOrderAction->LimitPrice);
	}
	LOG("nRequestID [%d]", nRequestID);

	return m_pApi->ReqOrderAction(pInputOrderAction, nRequestID);
};


int CTraderApi::ReqQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField* pQryMaxOrderVolume, int nRequestID)
{
	LOG("<ReqQryMaxOrderVolume>\n");
	if (pQryMaxOrderVolume)
	{
		LOG("BrokerID [%s]", pQryMaxOrderVolume->BrokerID);
		LOG("InvestorID [%s]", pQryMaxOrderVolume->InvestorID);
		LOG("reserve1 [%s]", pQryMaxOrderVolume->reserve1);
		LOG("ExchangeID [%s]", pQryMaxOrderVolume->ExchangeID);
		LOG("InvestUnitID [%s]", pQryMaxOrderVolume->InvestUnitID);
		LOG("InstrumentID [%s]", pQryMaxOrderVolume->InstrumentID);
		LOG("MaxVolume [%d]", pQryMaxOrderVolume->MaxVolume);
		LOG("Direction [%c]", pQryMaxOrderVolume->Direction);
		LOG("OffsetFlag [%c]", pQryMaxOrderVolume->OffsetFlag);
		LOG("HedgeFlag [%c]", pQryMaxOrderVolume->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryMaxOrderVolume>\n");

	return m_pApi->ReqQryMaxOrderVolume(pQryMaxOrderVolume, nRequestID);
};


int CTraderApi::ReqSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, int nRequestID)
{
	LOG("[%s] <ReqSettlementInfoConfirm>", time_str);
	if (pSettlementInfoConfirm)
	{
		LOG("BrokerID [%s]", pSettlementInfoConfirm->BrokerID);
		LOG("InvestorID [%s]", pSettlementInfoConfirm->InvestorID);
		LOG("ConfirmDate [%s]", pSettlementInfoConfirm->ConfirmDate);
		LOG("ConfirmTime [%s]", pSettlementInfoConfirm->ConfirmTime);
		LOG("AccountID [%s]", pSettlementInfoConfirm->AccountID);
		LOG("CurrencyID [%s]", pSettlementInfoConfirm->CurrencyID);
		LOG("SettlementID [%d]", pSettlementInfoConfirm->SettlementID);
	}
	LOG("nRequestID [%d]", nRequestID);

	return m_pApi->ReqSettlementInfoConfirm(pSettlementInfoConfirm, nRequestID);
};


int CTraderApi::ReqRemoveParkedOrder(CThostFtdcRemoveParkedOrderField* pRemoveParkedOrder, int nRequestID)
{
	LOG("<ReqRemoveParkedOrder>\n");
	if (pRemoveParkedOrder)
	{
		LOG("BrokerID [%s]", pRemoveParkedOrder->BrokerID);
		LOG("InvestorID [%s]", pRemoveParkedOrder->InvestorID);
		LOG("ParkedOrderID [%s]", pRemoveParkedOrder->ParkedOrderID);
		LOG("InvestUnitID [%s]", pRemoveParkedOrder->InvestUnitID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqRemoveParkedOrder>\n");

	return m_pApi->ReqRemoveParkedOrder(pRemoveParkedOrder, nRequestID);
};


int CTraderApi::ReqRemoveParkedOrderAction(CThostFtdcRemoveParkedOrderActionField* pRemoveParkedOrderAction, int nRequestID)
{
	LOG("<ReqRemoveParkedOrderAction>\n");
	if (pRemoveParkedOrderAction)
	{
		LOG("BrokerID [%s]", pRemoveParkedOrderAction->BrokerID);
		LOG("InvestorID [%s]", pRemoveParkedOrderAction->InvestorID);
		LOG("ParkedOrderActionID [%s]", pRemoveParkedOrderAction->ParkedOrderActionID);
		LOG("InvestUnitID [%s]", pRemoveParkedOrderAction->InvestUnitID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqRemoveParkedOrderAction>\n");

	return m_pApi->ReqRemoveParkedOrderAction(pRemoveParkedOrderAction, nRequestID);
};


int CTraderApi::ReqExecOrderInsert(CThostFtdcInputExecOrderField* pInputExecOrder, int nRequestID)
{
	LOG("<ReqExecOrderInsert>\n");
	if (pInputExecOrder)
	{
		LOG("BrokerID [%s]", pInputExecOrder->BrokerID);
		LOG("InvestorID [%s]", pInputExecOrder->InvestorID);
		LOG("reserve1 [%s]", pInputExecOrder->reserve1);
		LOG("ExecOrderRef [%s]", pInputExecOrder->ExecOrderRef);
		LOG("UserID [%s]", pInputExecOrder->UserID);
		LOG("BusinessUnit [%s]", pInputExecOrder->BusinessUnit);
		LOG("ExchangeID [%s]", pInputExecOrder->ExchangeID);
		LOG("InvestUnitID [%s]", pInputExecOrder->InvestUnitID);
		LOG("AccountID [%s]", pInputExecOrder->AccountID);
		LOG("CurrencyID [%s]", pInputExecOrder->CurrencyID);
		LOG("ClientID [%s]", pInputExecOrder->ClientID);
		LOG("reserve2 [%s]", pInputExecOrder->reserve2);
		LOG("MacAddress [%s]", pInputExecOrder->MacAddress);
		LOG("InstrumentID [%s]", pInputExecOrder->InstrumentID);
		LOG("IPAddress [%s]", pInputExecOrder->IPAddress);
		LOG("Volume [%d]", pInputExecOrder->Volume);
		LOG("RequestID [%d]", pInputExecOrder->RequestID);
		LOG("OffsetFlag [%c]", pInputExecOrder->OffsetFlag);
		LOG("HedgeFlag [%c]", pInputExecOrder->HedgeFlag);
		LOG("ActionType [%c]", pInputExecOrder->ActionType);
		LOG("PosiDirection [%c]", pInputExecOrder->PosiDirection);
		LOG("ReservePositionFlag [%c]", pInputExecOrder->ReservePositionFlag);
		LOG("CloseFlag [%c]", pInputExecOrder->CloseFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqExecOrderInsert>\n");

	return m_pApi->ReqExecOrderInsert(pInputExecOrder, nRequestID);
};


int CTraderApi::ReqExecOrderAction(CThostFtdcInputExecOrderActionField* pInputExecOrderAction, int nRequestID)
{
	LOG("<ReqExecOrderAction>\n");
	if (pInputExecOrderAction)
	{
		LOG("BrokerID [%s]", pInputExecOrderAction->BrokerID);
		LOG("InvestorID [%s]", pInputExecOrderAction->InvestorID);
		LOG("ExecOrderRef [%s]", pInputExecOrderAction->ExecOrderRef);
		LOG("ExchangeID [%s]", pInputExecOrderAction->ExchangeID);
		LOG("ExecOrderSysID [%s]", pInputExecOrderAction->ExecOrderSysID);
		LOG("UserID [%s]", pInputExecOrderAction->UserID);
		LOG("reserve1 [%s]", pInputExecOrderAction->reserve1);
		LOG("InvestUnitID [%s]", pInputExecOrderAction->InvestUnitID);
		LOG("reserve2 [%s]", pInputExecOrderAction->reserve2);
		LOG("MacAddress [%s]", pInputExecOrderAction->MacAddress);
		LOG("InstrumentID [%s]", pInputExecOrderAction->InstrumentID);
		LOG("IPAddress [%s]", pInputExecOrderAction->IPAddress);
		LOG("ExecOrderActionRef [%d]", pInputExecOrderAction->ExecOrderActionRef);
		LOG("RequestID [%d]", pInputExecOrderAction->RequestID);
		LOG("FrontID [%d]", pInputExecOrderAction->FrontID);
		LOG("SessionID [%d]", pInputExecOrderAction->SessionID);
		LOG("ActionFlag [%c]", pInputExecOrderAction->ActionFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqExecOrderAction>\n");

	return m_pApi->ReqExecOrderAction(pInputExecOrderAction, nRequestID);
};


int CTraderApi::ReqForQuoteInsert(CThostFtdcInputForQuoteField* pInputForQuote, int nRequestID)
{
	LOG("<ReqForQuoteInsert>\n");
	if (pInputForQuote)
	{
		LOG("BrokerID [%s]", pInputForQuote->BrokerID);
		LOG("InvestorID [%s]", pInputForQuote->InvestorID);
		LOG("reserve1 [%s]", pInputForQuote->reserve1);
		LOG("ForQuoteRef [%s]", pInputForQuote->ForQuoteRef);
		LOG("UserID [%s]", pInputForQuote->UserID);
		LOG("ExchangeID [%s]", pInputForQuote->ExchangeID);
		LOG("InvestUnitID [%s]", pInputForQuote->InvestUnitID);
		LOG("reserve2 [%s]", pInputForQuote->reserve2);
		LOG("MacAddress [%s]", pInputForQuote->MacAddress);
		LOG("InstrumentID [%s]", pInputForQuote->InstrumentID);
		LOG("IPAddress [%s]", pInputForQuote->IPAddress);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqForQuoteInsert>\n");

	return m_pApi->ReqForQuoteInsert(pInputForQuote, nRequestID);
};


int CTraderApi::ReqQuoteInsert(CThostFtdcInputQuoteField* pInputQuote, int nRequestID)
{
	LOG("<ReqQuoteInsert>\n");
	if (pInputQuote)
	{
		LOG("BrokerID [%s]", pInputQuote->BrokerID);
		LOG("InvestorID [%s]", pInputQuote->InvestorID);
		LOG("reserve1 [%s]", pInputQuote->reserve1);
		LOG("QuoteRef [%s]", pInputQuote->QuoteRef);
		LOG("UserID [%s]", pInputQuote->UserID);
		LOG("BusinessUnit [%s]", pInputQuote->BusinessUnit);
		LOG("AskOrderRef [%s]", pInputQuote->AskOrderRef);
		LOG("BidOrderRef [%s]", pInputQuote->BidOrderRef);
		LOG("ForQuoteSysID [%s]", pInputQuote->ForQuoteSysID);
		LOG("ExchangeID [%s]", pInputQuote->ExchangeID);
		LOG("InvestUnitID [%s]", pInputQuote->InvestUnitID);
		LOG("ClientID [%s]", pInputQuote->ClientID);
		LOG("reserve2 [%s]", pInputQuote->reserve2);
		LOG("MacAddress [%s]", pInputQuote->MacAddress);
		LOG("InstrumentID [%s]", pInputQuote->InstrumentID);
		LOG("IPAddress [%s]", pInputQuote->IPAddress);
		LOG("ReplaceSysID [%s]", pInputQuote->ReplaceSysID);
		LOG("AskVolume [%d]", pInputQuote->AskVolume);
		LOG("BidVolume [%d]", pInputQuote->BidVolume);
		LOG("RequestID [%d]", pInputQuote->RequestID);
		LOG("AskOffsetFlag [%c]", pInputQuote->AskOffsetFlag);
		LOG("BidOffsetFlag [%c]", pInputQuote->BidOffsetFlag);
		LOG("AskHedgeFlag [%c]", pInputQuote->AskHedgeFlag);
		LOG("BidHedgeFlag [%c]", pInputQuote->BidHedgeFlag);
		LOG("AskPrice [%.8lf]", pInputQuote->AskPrice);
		LOG("BidPrice [%.8lf]", pInputQuote->BidPrice);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQuoteInsert>\n");

	return m_pApi->ReqQuoteInsert(pInputQuote, nRequestID);
};


int CTraderApi::ReqQuoteAction(CThostFtdcInputQuoteActionField* pInputQuoteAction, int nRequestID)
{
	LOG("<ReqQuoteAction>\n");
	if (pInputQuoteAction)
	{
		LOG("BrokerID [%s]", pInputQuoteAction->BrokerID);
		LOG("InvestorID [%s]", pInputQuoteAction->InvestorID);
		LOG("QuoteRef [%s]", pInputQuoteAction->QuoteRef);
		LOG("ExchangeID [%s]", pInputQuoteAction->ExchangeID);
		LOG("QuoteSysID [%s]", pInputQuoteAction->QuoteSysID);
		LOG("UserID [%s]", pInputQuoteAction->UserID);
		LOG("reserve1 [%s]", pInputQuoteAction->reserve1);
		LOG("InvestUnitID [%s]", pInputQuoteAction->InvestUnitID);
		LOG("ClientID [%s]", pInputQuoteAction->ClientID);
		LOG("reserve2 [%s]", pInputQuoteAction->reserve2);
		LOG("MacAddress [%s]", pInputQuoteAction->MacAddress);
		LOG("InstrumentID [%s]", pInputQuoteAction->InstrumentID);
		LOG("IPAddress [%s]", pInputQuoteAction->IPAddress);
		LOG("QuoteActionRef [%d]", pInputQuoteAction->QuoteActionRef);
		LOG("RequestID [%d]", pInputQuoteAction->RequestID);
		LOG("FrontID [%d]", pInputQuoteAction->FrontID);
		LOG("SessionID [%d]", pInputQuoteAction->SessionID);
		LOG("ActionFlag [%c]", pInputQuoteAction->ActionFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQuoteAction>\n");

	return m_pApi->ReqQuoteAction(pInputQuoteAction, nRequestID);
};


int CTraderApi::ReqBatchOrderAction(CThostFtdcInputBatchOrderActionField* pInputBatchOrderAction, int nRequestID)
{
	LOG("<ReqBatchOrderAction>\n");
	if (pInputBatchOrderAction)
	{
		LOG("BrokerID [%s]", pInputBatchOrderAction->BrokerID);
		LOG("InvestorID [%s]", pInputBatchOrderAction->InvestorID);
		LOG("ExchangeID [%s]", pInputBatchOrderAction->ExchangeID);
		LOG("UserID [%s]", pInputBatchOrderAction->UserID);
		LOG("InvestUnitID [%s]", pInputBatchOrderAction->InvestUnitID);
		LOG("reserve1 [%s]", pInputBatchOrderAction->reserve1);
		LOG("MacAddress [%s]", pInputBatchOrderAction->MacAddress);
		LOG("IPAddress [%s]", pInputBatchOrderAction->IPAddress);
		LOG("OrderActionRef [%d]", pInputBatchOrderAction->OrderActionRef);
		LOG("RequestID [%d]", pInputBatchOrderAction->RequestID);
		LOG("FrontID [%d]", pInputBatchOrderAction->FrontID);
		LOG("SessionID [%d]", pInputBatchOrderAction->SessionID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqBatchOrderAction>\n");

	return m_pApi->ReqBatchOrderAction(pInputBatchOrderAction, nRequestID);
};


int CTraderApi::ReqOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField* pInputOptionSelfClose, int nRequestID)
{
	LOG("<ReqOptionSelfCloseInsert>\n");
	if (pInputOptionSelfClose)
	{
		LOG("BrokerID [%s]", pInputOptionSelfClose->BrokerID);
		LOG("InvestorID [%s]", pInputOptionSelfClose->InvestorID);
		LOG("reserve1 [%s]", pInputOptionSelfClose->reserve1);
		LOG("OptionSelfCloseRef [%s]", pInputOptionSelfClose->OptionSelfCloseRef);
		LOG("UserID [%s]", pInputOptionSelfClose->UserID);
		LOG("BusinessUnit [%s]", pInputOptionSelfClose->BusinessUnit);
		LOG("ExchangeID [%s]", pInputOptionSelfClose->ExchangeID);
		LOG("InvestUnitID [%s]", pInputOptionSelfClose->InvestUnitID);
		LOG("AccountID [%s]", pInputOptionSelfClose->AccountID);
		LOG("CurrencyID [%s]", pInputOptionSelfClose->CurrencyID);
		LOG("ClientID [%s]", pInputOptionSelfClose->ClientID);
		LOG("reserve2 [%s]", pInputOptionSelfClose->reserve2);
		LOG("MacAddress [%s]", pInputOptionSelfClose->MacAddress);
		LOG("InstrumentID [%s]", pInputOptionSelfClose->InstrumentID);
		LOG("IPAddress [%s]", pInputOptionSelfClose->IPAddress);
		LOG("Volume [%d]", pInputOptionSelfClose->Volume);
		LOG("RequestID [%d]", pInputOptionSelfClose->RequestID);
		LOG("HedgeFlag [%c]", pInputOptionSelfClose->HedgeFlag);
		LOG("OptSelfCloseFlag [%c]", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqOptionSelfCloseInsert>\n");

	return m_pApi->ReqOptionSelfCloseInsert(pInputOptionSelfClose, nRequestID);
};


int CTraderApi::ReqOptionSelfCloseAction(CThostFtdcInputOptionSelfCloseActionField* pInputOptionSelfCloseAction, int nRequestID)
{
	LOG("<ReqOptionSelfCloseAction>\n");
	if (pInputOptionSelfCloseAction)
	{
		LOG("BrokerID [%s]", pInputOptionSelfCloseAction->BrokerID);
		LOG("InvestorID [%s]", pInputOptionSelfCloseAction->InvestorID);
		LOG("OptionSelfCloseRef [%s]", pInputOptionSelfCloseAction->OptionSelfCloseRef);
		LOG("ExchangeID [%s]", pInputOptionSelfCloseAction->ExchangeID);
		LOG("OptionSelfCloseSysID [%s]", pInputOptionSelfCloseAction->OptionSelfCloseSysID);
		LOG("UserID [%s]", pInputOptionSelfCloseAction->UserID);
		LOG("reserve1 [%s]", pInputOptionSelfCloseAction->reserve1);
		LOG("InvestUnitID [%s]", pInputOptionSelfCloseAction->InvestUnitID);
		LOG("reserve2 [%s]", pInputOptionSelfCloseAction->reserve2);
		LOG("MacAddress [%s]", pInputOptionSelfCloseAction->MacAddress);
		LOG("InstrumentID [%s]", pInputOptionSelfCloseAction->InstrumentID);
		LOG("IPAddress [%s]", pInputOptionSelfCloseAction->IPAddress);
		LOG("OptionSelfCloseActionRef [%d]", pInputOptionSelfCloseAction->OptionSelfCloseActionRef);
		LOG("RequestID [%d]", pInputOptionSelfCloseAction->RequestID);
		LOG("FrontID [%d]", pInputOptionSelfCloseAction->FrontID);
		LOG("SessionID [%d]", pInputOptionSelfCloseAction->SessionID);
		LOG("ActionFlag [%c]", pInputOptionSelfCloseAction->ActionFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqOptionSelfCloseAction>\n");

	return m_pApi->ReqOptionSelfCloseAction(pInputOptionSelfCloseAction, nRequestID);
};


int CTraderApi::ReqCombActionInsert(CThostFtdcInputCombActionField* pInputCombAction, int nRequestID)
{
	LOG("<ReqCombActionInsert>\n");
	if (pInputCombAction)
	{
		LOG("BrokerID [%s]", pInputCombAction->BrokerID);
		LOG("InvestorID [%s]", pInputCombAction->InvestorID);
		LOG("reserve1 [%s]", pInputCombAction->reserve1);
		LOG("CombActionRef [%s]", pInputCombAction->CombActionRef);
		LOG("UserID [%s]", pInputCombAction->UserID);
		LOG("ExchangeID [%s]", pInputCombAction->ExchangeID);
		LOG("reserve2 [%s]", pInputCombAction->reserve2);
		LOG("MacAddress [%s]", pInputCombAction->MacAddress);
		LOG("InvestUnitID [%s]", pInputCombAction->InvestUnitID);
		LOG("InstrumentID [%s]", pInputCombAction->InstrumentID);
		LOG("IPAddress [%s]", pInputCombAction->IPAddress);
		LOG("Volume [%d]", pInputCombAction->Volume);
		LOG("FrontID [%d]", pInputCombAction->FrontID);
		LOG("SessionID [%d]", pInputCombAction->SessionID);
		LOG("Direction [%c]", pInputCombAction->Direction);
		LOG("CombDirection [%c]", pInputCombAction->CombDirection);
		LOG("HedgeFlag [%c]", pInputCombAction->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqCombActionInsert>\n");

	return m_pApi->ReqCombActionInsert(pInputCombAction, nRequestID);
};


int CTraderApi::ReqQryOrder(CThostFtdcQryOrderField* pQryOrder, int nRequestID)
{
	LOG("<ReqQryOrder>\n");
	if (pQryOrder)
	{
		LOG("BrokerID [%s]", pQryOrder->BrokerID);
		LOG("InvestorID [%s]", pQryOrder->InvestorID);
		LOG("reserve1 [%s]", pQryOrder->reserve1);
		LOG("ExchangeID [%s]", pQryOrder->ExchangeID);
		LOG("OrderSysID [%s]", pQryOrder->OrderSysID);
		LOG("InsertTimeStart [%s]", pQryOrder->InsertTimeStart);
		LOG("InsertTimeEnd [%s]", pQryOrder->InsertTimeEnd);
		LOG("InvestUnitID [%s]", pQryOrder->InvestUnitID);
		LOG("InstrumentID [%s]", pQryOrder->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryOrder>\n");

	return m_pApi->ReqQryOrder(pQryOrder, nRequestID);
};


int CTraderApi::ReqQryTrade(CThostFtdcQryTradeField* pQryTrade, int nRequestID)
{
	LOG("<ReqQryTrade>\n");
	if (pQryTrade)
	{
		LOG("BrokerID [%s]", pQryTrade->BrokerID);
		LOG("InvestorID [%s]", pQryTrade->InvestorID);
		LOG("reserve1 [%s]", pQryTrade->reserve1);
		LOG("ExchangeID [%s]", pQryTrade->ExchangeID);
		LOG("TradeID [%s]", pQryTrade->TradeID);
		LOG("TradeTimeStart [%s]", pQryTrade->TradeTimeStart);
		LOG("TradeTimeEnd [%s]", pQryTrade->TradeTimeEnd);
		LOG("InvestUnitID [%s]", pQryTrade->InvestUnitID);
		LOG("InstrumentID [%s]", pQryTrade->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTrade>\n");

	return m_pApi->ReqQryTrade(pQryTrade, nRequestID);
};


int CTraderApi::ReqQryInvestorPosition(CThostFtdcQryInvestorPositionField* pQryInvestorPosition, int nRequestID)
{
	LOG("<ReqQryInvestorPosition>\n");
	if (pQryInvestorPosition)
	{
		LOG("BrokerID [%s]", pQryInvestorPosition->BrokerID);
		LOG("InvestorID [%s]", pQryInvestorPosition->InvestorID);
		LOG("reserve1 [%s]", pQryInvestorPosition->reserve1);
		LOG("ExchangeID [%s]", pQryInvestorPosition->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInvestorPosition->InvestUnitID);
		LOG("InstrumentID [%s]", pQryInvestorPosition->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestorPosition>\n");

	return m_pApi->ReqQryInvestorPosition(pQryInvestorPosition, nRequestID);
};


int CTraderApi::ReqQryTradingAccount(CThostFtdcQryTradingAccountField* pQryTradingAccount, int nRequestID)
{
	LOG("<ReqQryTradingAccount>\n");
	if (pQryTradingAccount)
	{
		LOG("BrokerID [%s]", pQryTradingAccount->BrokerID);
		LOG("InvestorID [%s]", pQryTradingAccount->InvestorID);
		LOG("CurrencyID [%s]", pQryTradingAccount->CurrencyID);
		LOG("AccountID [%s]", pQryTradingAccount->AccountID);
		LOG("BizType [%c]", pQryTradingAccount->BizType);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTradingAccount>\n");

	return m_pApi->ReqQryTradingAccount(pQryTradingAccount, nRequestID);
};


int CTraderApi::ReqQryInvestor(CThostFtdcQryInvestorField* pQryInvestor, int nRequestID)
{
	LOG("<ReqQryInvestor>\n");
	if (pQryInvestor)
	{
		LOG("BrokerID [%s]", pQryInvestor->BrokerID);
		LOG("InvestorID [%s]", pQryInvestor->InvestorID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestor>\n");

	return m_pApi->ReqQryInvestor(pQryInvestor, nRequestID);
};


int CTraderApi::ReqQryTradingCode(CThostFtdcQryTradingCodeField* pQryTradingCode, int nRequestID)
{
	LOG("<ReqQryTradingCode>\n");
	if (pQryTradingCode)
	{
		LOG("BrokerID [%s]", pQryTradingCode->BrokerID);
		LOG("InvestorID [%s]", pQryTradingCode->InvestorID);
		LOG("ExchangeID [%s]", pQryTradingCode->ExchangeID);
		LOG("ClientID [%s]", pQryTradingCode->ClientID);
		LOG("InvestUnitID [%s]", pQryTradingCode->InvestUnitID);
		LOG("ClientIDType [%c]", pQryTradingCode->ClientIDType);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTradingCode>\n");

	return m_pApi->ReqQryTradingCode(pQryTradingCode, nRequestID);
};


int CTraderApi::ReqQryInstrumentMarginRate(CThostFtdcQryInstrumentMarginRateField* pQryInstrumentMarginRate, int nRequestID)
{
	LOG("<ReqQryInstrumentMarginRate>\n");
	if (pQryInstrumentMarginRate)
	{
		LOG("BrokerID [%s]", pQryInstrumentMarginRate->BrokerID);
		LOG("InvestorID [%s]", pQryInstrumentMarginRate->InvestorID);
		LOG("reserve1 [%s]", pQryInstrumentMarginRate->reserve1);
		LOG("ExchangeID [%s]", pQryInstrumentMarginRate->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInstrumentMarginRate->InvestUnitID);
		LOG("InstrumentID [%s]", pQryInstrumentMarginRate->InstrumentID);
		LOG("HedgeFlag [%c]", pQryInstrumentMarginRate->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInstrumentMarginRate>\n");

	return m_pApi->ReqQryInstrumentMarginRate(pQryInstrumentMarginRate, nRequestID);
};


int CTraderApi::ReqQryInstrumentCommissionRate(CThostFtdcQryInstrumentCommissionRateField* pQryInstrumentCommissionRate, int nRequestID)
{
	LOG("<ReqQryInstrumentCommissionRate>\n");
	if (pQryInstrumentCommissionRate)
	{
		LOG("BrokerID [%s]", pQryInstrumentCommissionRate->BrokerID);
		LOG("InvestorID [%s]", pQryInstrumentCommissionRate->InvestorID);
		LOG("reserve1 [%s]", pQryInstrumentCommissionRate->reserve1);
		LOG("ExchangeID [%s]", pQryInstrumentCommissionRate->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInstrumentCommissionRate->InvestUnitID);
		LOG("InstrumentID [%s]", pQryInstrumentCommissionRate->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInstrumentCommissionRate>\n");

	return m_pApi->ReqQryInstrumentCommissionRate(pQryInstrumentCommissionRate, nRequestID);
};


int CTraderApi::ReqQryExchange(CThostFtdcQryExchangeField* pQryExchange, int nRequestID)
{
	LOG("<ReqQryExchange>\n");
	if (pQryExchange)
	{
		LOG("ExchangeID [%s]", pQryExchange->ExchangeID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryExchange>\n");

	return m_pApi->ReqQryExchange(pQryExchange, nRequestID);
};


int CTraderApi::ReqQryProduct(CThostFtdcQryProductField* pQryProduct, int nRequestID)
{
	LOG("<ReqQryProduct>\n");
	if (pQryProduct)
	{
		LOG("reserve1 [%s]", pQryProduct->reserve1);
		LOG("ExchangeID [%s]", pQryProduct->ExchangeID);
		LOG("ProductID [%s]", pQryProduct->ProductID);
		LOG("ProductClass [%c]", pQryProduct->ProductClass);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryProduct>\n");

	return m_pApi->ReqQryProduct(pQryProduct, nRequestID);
};


int CTraderApi::ReqQryInstrument(CThostFtdcQryInstrumentField* pQryInstrument, int nRequestID)
{
	LOG("<ReqQryInstrument>\n");
	if (pQryInstrument)
	{
		LOG("reserve1 [%s]", pQryInstrument->reserve1);
		LOG("ExchangeID [%s]", pQryInstrument->ExchangeID);
		LOG("reserve2 [%s]", pQryInstrument->reserve2);
		LOG("reserve3 [%s]", pQryInstrument->reserve3);
		LOG("InstrumentID [%s]", pQryInstrument->InstrumentID);
		LOG("ExchangeInstID [%s]", pQryInstrument->ExchangeInstID);
		LOG("ProductID [%s]", pQryInstrument->ProductID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInstrument>\n");

	return m_pApi->ReqQryInstrument(pQryInstrument, nRequestID);
};


int CTraderApi::ReqQryDepthMarketData(CThostFtdcQryDepthMarketDataField* pQryDepthMarketData, int nRequestID)
{
	LOG("<ReqQryDepthMarketData>\n");
	if (pQryDepthMarketData)
	{
		LOG("reserve1 [%s]", pQryDepthMarketData->reserve1);
		LOG("ExchangeID [%s]", pQryDepthMarketData->ExchangeID);
		LOG("InstrumentID [%s]", pQryDepthMarketData->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryDepthMarketData>\n");

	return m_pApi->ReqQryDepthMarketData(pQryDepthMarketData, nRequestID);
};


int CTraderApi::ReqQryTraderOffer(CThostFtdcQryTraderOfferField* pQryTraderOffer, int nRequestID)
{
	LOG("<ReqQryTraderOffer>\n");
	if (pQryTraderOffer)
	{
		LOG("ExchangeID [%s]", pQryTraderOffer->ExchangeID);
		LOG("ParticipantID [%s]", pQryTraderOffer->ParticipantID);
		LOG("TraderID [%s]", pQryTraderOffer->TraderID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTraderOffer>\n");

	return m_pApi->ReqQryTraderOffer(pQryTraderOffer, nRequestID);
};


int CTraderApi::ReqQrySettlementInfo(CThostFtdcQrySettlementInfoField* pQrySettlementInfo, int nRequestID)
{
	LOG("<ReqQrySettlementInfo>\n");
	if (pQrySettlementInfo)
	{
		LOG("BrokerID [%s]", pQrySettlementInfo->BrokerID);
		LOG("InvestorID [%s]", pQrySettlementInfo->InvestorID);
		LOG("TradingDay [%s]", pQrySettlementInfo->TradingDay);
		LOG("AccountID [%s]", pQrySettlementInfo->AccountID);
		LOG("CurrencyID [%s]", pQrySettlementInfo->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySettlementInfo>\n");

	return m_pApi->ReqQrySettlementInfo(pQrySettlementInfo, nRequestID);
};


int CTraderApi::ReqQryTransferBank(CThostFtdcQryTransferBankField* pQryTransferBank, int nRequestID)
{
	LOG("<ReqQryTransferBank>\n");
	if (pQryTransferBank)
	{
		LOG("BankID [%s]", pQryTransferBank->BankID);
		LOG("BankBrchID [%s]", pQryTransferBank->BankBrchID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTransferBank>\n");

	return m_pApi->ReqQryTransferBank(pQryTransferBank, nRequestID);
};


int CTraderApi::ReqQryInvestorPositionDetail(CThostFtdcQryInvestorPositionDetailField* pQryInvestorPositionDetail, int nRequestID)
{
	LOG("<ReqQryInvestorPositionDetail>\n");
	if (pQryInvestorPositionDetail)
	{
		LOG("BrokerID [%s]", pQryInvestorPositionDetail->BrokerID);
		LOG("InvestorID [%s]", pQryInvestorPositionDetail->InvestorID);
		LOG("reserve1 [%s]", pQryInvestorPositionDetail->reserve1);
		LOG("ExchangeID [%s]", pQryInvestorPositionDetail->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInvestorPositionDetail->InvestUnitID);
		LOG("InstrumentID [%s]", pQryInvestorPositionDetail->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestorPositionDetail>\n");

	return m_pApi->ReqQryInvestorPositionDetail(pQryInvestorPositionDetail, nRequestID);
};


int CTraderApi::ReqQryNotice(CThostFtdcQryNoticeField* pQryNotice, int nRequestID)
{
	LOG("<ReqQryNotice>\n");
	if (pQryNotice)
	{
		LOG("BrokerID [%s]", pQryNotice->BrokerID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryNotice>\n");

	return m_pApi->ReqQryNotice(pQryNotice, nRequestID);
};


int CTraderApi::ReqQrySettlementInfoConfirm(CThostFtdcQrySettlementInfoConfirmField* pQrySettlementInfoConfirm, int nRequestID)
{
	LOG("<ReqQrySettlementInfoConfirm>\n");
	if (pQrySettlementInfoConfirm)
	{
		LOG("BrokerID [%s]", pQrySettlementInfoConfirm->BrokerID);
		LOG("InvestorID [%s]", pQrySettlementInfoConfirm->InvestorID);
		LOG("AccountID [%s]", pQrySettlementInfoConfirm->AccountID);
		LOG("CurrencyID [%s]", pQrySettlementInfoConfirm->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySettlementInfoConfirm>\n");

	return m_pApi->ReqQrySettlementInfoConfirm(pQrySettlementInfoConfirm, nRequestID);
};


int CTraderApi::ReqQryInvestorPositionCombineDetail(CThostFtdcQryInvestorPositionCombineDetailField* pQryInvestorPositionCombineDetail, int nRequestID)
{
	LOG("<ReqQryInvestorPositionCombineDetail>\n");
	if (pQryInvestorPositionCombineDetail)
	{
		LOG("BrokerID [%s]", pQryInvestorPositionCombineDetail->BrokerID);
		LOG("InvestorID [%s]", pQryInvestorPositionCombineDetail->InvestorID);
		LOG("reserve1 [%s]", pQryInvestorPositionCombineDetail->reserve1);
		LOG("ExchangeID [%s]", pQryInvestorPositionCombineDetail->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInvestorPositionCombineDetail->InvestUnitID);
		LOG("CombInstrumentID [%s]", pQryInvestorPositionCombineDetail->CombInstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestorPositionCombineDetail>\n");

	return m_pApi->ReqQryInvestorPositionCombineDetail(pQryInvestorPositionCombineDetail, nRequestID);
};


int CTraderApi::ReqQryCFMMCTradingAccountKey(CThostFtdcQryCFMMCTradingAccountKeyField* pQryCFMMCTradingAccountKey, int nRequestID)
{
	LOG("<ReqQryCFMMCTradingAccountKey>\n");
	if (pQryCFMMCTradingAccountKey)
	{
		LOG("BrokerID [%s]", pQryCFMMCTradingAccountKey->BrokerID);
		LOG("InvestorID [%s]", pQryCFMMCTradingAccountKey->InvestorID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryCFMMCTradingAccountKey>\n");

	return m_pApi->ReqQryCFMMCTradingAccountKey(pQryCFMMCTradingAccountKey, nRequestID);
};


int CTraderApi::ReqQryEWarrantOffset(CThostFtdcQryEWarrantOffsetField* pQryEWarrantOffset, int nRequestID)
{
	LOG("<ReqQryEWarrantOffset>\n");
	if (pQryEWarrantOffset)
	{
		LOG("BrokerID [%s]", pQryEWarrantOffset->BrokerID);
		LOG("InvestorID [%s]", pQryEWarrantOffset->InvestorID);
		LOG("ExchangeID [%s]", pQryEWarrantOffset->ExchangeID);
		LOG("reserve1 [%s]", pQryEWarrantOffset->reserve1);
		LOG("InvestUnitID [%s]", pQryEWarrantOffset->InvestUnitID);
		LOG("InstrumentID [%s]", pQryEWarrantOffset->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryEWarrantOffset>\n");

	return m_pApi->ReqQryEWarrantOffset(pQryEWarrantOffset, nRequestID);
};


int CTraderApi::ReqQryInvestorProductGroupMargin(CThostFtdcQryInvestorProductGroupMarginField* pQryInvestorProductGroupMargin, int nRequestID)
{
	LOG("<ReqQryInvestorProductGroupMargin>\n");
	if (pQryInvestorProductGroupMargin)
	{
		LOG("BrokerID [%s]", pQryInvestorProductGroupMargin->BrokerID);
		LOG("InvestorID [%s]", pQryInvestorProductGroupMargin->InvestorID);
		LOG("reserve1 [%s]", pQryInvestorProductGroupMargin->reserve1);
		LOG("ExchangeID [%s]", pQryInvestorProductGroupMargin->ExchangeID);
		LOG("InvestUnitID [%s]", pQryInvestorProductGroupMargin->InvestUnitID);
		LOG("ProductGroupID [%s]", pQryInvestorProductGroupMargin->ProductGroupID);
		LOG("HedgeFlag [%c]", pQryInvestorProductGroupMargin->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestorProductGroupMargin>\n");

	return m_pApi->ReqQryInvestorProductGroupMargin(pQryInvestorProductGroupMargin, nRequestID);
};


int CTraderApi::ReqQryExchangeMarginRate(CThostFtdcQryExchangeMarginRateField* pQryExchangeMarginRate, int nRequestID)
{
	LOG("<ReqQryExchangeMarginRate>\n");
	if (pQryExchangeMarginRate)
	{
		LOG("BrokerID [%s]", pQryExchangeMarginRate->BrokerID);
		LOG("reserve1 [%s]", pQryExchangeMarginRate->reserve1);
		LOG("ExchangeID [%s]", pQryExchangeMarginRate->ExchangeID);
		LOG("InstrumentID [%s]", pQryExchangeMarginRate->InstrumentID);
		LOG("HedgeFlag [%c]", pQryExchangeMarginRate->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryExchangeMarginRate>\n");

	return m_pApi->ReqQryExchangeMarginRate(pQryExchangeMarginRate, nRequestID);
};


int CTraderApi::ReqQryExchangeMarginRateAdjust(CThostFtdcQryExchangeMarginRateAdjustField* pQryExchangeMarginRateAdjust, int nRequestID)
{
	LOG("<ReqQryExchangeMarginRateAdjust>\n");
	if (pQryExchangeMarginRateAdjust)
	{
		LOG("BrokerID [%s]", pQryExchangeMarginRateAdjust->BrokerID);
		LOG("reserve1 [%s]", pQryExchangeMarginRateAdjust->reserve1);
		LOG("InstrumentID [%s]", pQryExchangeMarginRateAdjust->InstrumentID);
		LOG("HedgeFlag [%c]", pQryExchangeMarginRateAdjust->HedgeFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryExchangeMarginRateAdjust>\n");

	return m_pApi->ReqQryExchangeMarginRateAdjust(pQryExchangeMarginRateAdjust, nRequestID);
};


int CTraderApi::ReqQryExchangeRate(CThostFtdcQryExchangeRateField* pQryExchangeRate, int nRequestID)
{
	LOG("<ReqQryExchangeRate>\n");
	if (pQryExchangeRate)
	{
		LOG("BrokerID [%s]", pQryExchangeRate->BrokerID);
		LOG("FromCurrencyID [%s]", pQryExchangeRate->FromCurrencyID);
		LOG("ToCurrencyID [%s]", pQryExchangeRate->ToCurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryExchangeRate>\n");

	return m_pApi->ReqQryExchangeRate(pQryExchangeRate, nRequestID);
};


int CTraderApi::ReqQrySecAgentACIDMap(CThostFtdcQrySecAgentACIDMapField* pQrySecAgentACIDMap, int nRequestID)
{
	LOG("<ReqQrySecAgentACIDMap>\n");
	if (pQrySecAgentACIDMap)
	{
		LOG("BrokerID [%s]", pQrySecAgentACIDMap->BrokerID);
		LOG("UserID [%s]", pQrySecAgentACIDMap->UserID);
		LOG("AccountID [%s]", pQrySecAgentACIDMap->AccountID);
		LOG("CurrencyID [%s]", pQrySecAgentACIDMap->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySecAgentACIDMap>\n");

	return m_pApi->ReqQrySecAgentACIDMap(pQrySecAgentACIDMap, nRequestID);
};


int CTraderApi::ReqQryProductExchRate(CThostFtdcQryProductExchRateField* pQryProductExchRate, int nRequestID)
{
	LOG("<ReqQryProductExchRate>\n");
	if (pQryProductExchRate)
	{
		LOG("reserve1 [%s]", pQryProductExchRate->reserve1);
		LOG("ExchangeID [%s]", pQryProductExchRate->ExchangeID);
		LOG("ProductID [%s]", pQryProductExchRate->ProductID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryProductExchRate>\n");

	return m_pApi->ReqQryProductExchRate(pQryProductExchRate, nRequestID);
};


int CTraderApi::ReqQryProductGroup(CThostFtdcQryProductGroupField* pQryProductGroup, int nRequestID)
{
	LOG("<ReqQryProductGroup>\n");
	if (pQryProductGroup)
	{
		LOG("reserve1 [%s]", pQryProductGroup->reserve1);
		LOG("ExchangeID [%s]", pQryProductGroup->ExchangeID);
		LOG("ProductID [%s]", pQryProductGroup->ProductID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryProductGroup>\n");

	return m_pApi->ReqQryProductGroup(pQryProductGroup, nRequestID);
};


int CTraderApi::ReqQryMMInstrumentCommissionRate(CThostFtdcQryMMInstrumentCommissionRateField* pQryMMInstrumentCommissionRate, int nRequestID)
{
	LOG("<ReqQryMMInstrumentCommissionRate>\n");
	if (pQryMMInstrumentCommissionRate)
	{
		LOG("BrokerID [%s]", pQryMMInstrumentCommissionRate->BrokerID);
		LOG("InvestorID [%s]", pQryMMInstrumentCommissionRate->InvestorID);
		LOG("reserve1 [%s]", pQryMMInstrumentCommissionRate->reserve1);
		LOG("InstrumentID [%s]", pQryMMInstrumentCommissionRate->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryMMInstrumentCommissionRate>\n");

	return m_pApi->ReqQryMMInstrumentCommissionRate(pQryMMInstrumentCommissionRate, nRequestID);
};


int CTraderApi::ReqQryMMOptionInstrCommRate(CThostFtdcQryMMOptionInstrCommRateField* pQryMMOptionInstrCommRate, int nRequestID)
{
	LOG("<ReqQryMMOptionInstrCommRate>\n");
	if (pQryMMOptionInstrCommRate)
	{
		LOG("BrokerID [%s]", pQryMMOptionInstrCommRate->BrokerID);
		LOG("InvestorID [%s]", pQryMMOptionInstrCommRate->InvestorID);
		LOG("reserve1 [%s]", pQryMMOptionInstrCommRate->reserve1);
		LOG("InstrumentID [%s]", pQryMMOptionInstrCommRate->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryMMOptionInstrCommRate>\n");

	return m_pApi->ReqQryMMOptionInstrCommRate(pQryMMOptionInstrCommRate, nRequestID);
};


int CTraderApi::ReqQryInstrumentOrderCommRate(CThostFtdcQryInstrumentOrderCommRateField* pQryInstrumentOrderCommRate, int nRequestID)
{
	LOG("<ReqQryInstrumentOrderCommRate>\n");
	if (pQryInstrumentOrderCommRate)
	{
		LOG("BrokerID [%s]", pQryInstrumentOrderCommRate->BrokerID);
		LOG("InvestorID [%s]", pQryInstrumentOrderCommRate->InvestorID);
		LOG("reserve1 [%s]", pQryInstrumentOrderCommRate->reserve1);
		LOG("InstrumentID [%s]", pQryInstrumentOrderCommRate->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInstrumentOrderCommRate>\n");

	return m_pApi->ReqQryInstrumentOrderCommRate(pQryInstrumentOrderCommRate, nRequestID);
};


int CTraderApi::ReqQrySecAgentTradingAccount(CThostFtdcQryTradingAccountField* pQryTradingAccount, int nRequestID)
{
	LOG("<ReqQrySecAgentTradingAccount>\n");
	if (pQryTradingAccount)
	{
		LOG("BrokerID [%s]", pQryTradingAccount->BrokerID);
		LOG("InvestorID [%s]", pQryTradingAccount->InvestorID);
		LOG("CurrencyID [%s]", pQryTradingAccount->CurrencyID);
		LOG("AccountID [%s]", pQryTradingAccount->AccountID);
		LOG("BizType [%c]", pQryTradingAccount->BizType);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySecAgentTradingAccount>\n");

	return m_pApi->ReqQrySecAgentTradingAccount(pQryTradingAccount, nRequestID);
};


int CTraderApi::ReqQrySecAgentCheckMode(CThostFtdcQrySecAgentCheckModeField* pQrySecAgentCheckMode, int nRequestID)
{
	LOG("<ReqQrySecAgentCheckMode>\n");
	if (pQrySecAgentCheckMode)
	{
		LOG("BrokerID [%s]", pQrySecAgentCheckMode->BrokerID);
		LOG("InvestorID [%s]", pQrySecAgentCheckMode->InvestorID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySecAgentCheckMode>\n");

	return m_pApi->ReqQrySecAgentCheckMode(pQrySecAgentCheckMode, nRequestID);
};


int CTraderApi::ReqQrySecAgentTradeInfo(CThostFtdcQrySecAgentTradeInfoField* pQrySecAgentTradeInfo, int nRequestID)
{
	LOG("<ReqQrySecAgentTradeInfo>\n");
	if (pQrySecAgentTradeInfo)
	{
		LOG("BrokerID [%s]", pQrySecAgentTradeInfo->BrokerID);
		LOG("BrokerSecAgentID [%s]", pQrySecAgentTradeInfo->BrokerSecAgentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQrySecAgentTradeInfo>\n");

	return m_pApi->ReqQrySecAgentTradeInfo(pQrySecAgentTradeInfo, nRequestID);
};


int CTraderApi::ReqQryOptionInstrTradeCost(CThostFtdcQryOptionInstrTradeCostField* pQryOptionInstrTradeCost, int nRequestID)
{
	LOG("<ReqQryOptionInstrTradeCost>\n");
	if (pQryOptionInstrTradeCost)
	{
		LOG("BrokerID [%s]", pQryOptionInstrTradeCost->BrokerID);
		LOG("InvestorID [%s]", pQryOptionInstrTradeCost->InvestorID);
		LOG("reserve1 [%s]", pQryOptionInstrTradeCost->reserve1);
		LOG("ExchangeID [%s]", pQryOptionInstrTradeCost->ExchangeID);
		LOG("InvestUnitID [%s]", pQryOptionInstrTradeCost->InvestUnitID);
		LOG("InstrumentID [%s]", pQryOptionInstrTradeCost->InstrumentID);
		LOG("HedgeFlag [%c]", pQryOptionInstrTradeCost->HedgeFlag);
		LOG("InputPrice [%.8lf]", pQryOptionInstrTradeCost->InputPrice);
		LOG("UnderlyingPrice [%.8lf]", pQryOptionInstrTradeCost->UnderlyingPrice);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryOptionInstrTradeCost>\n");

	return m_pApi->ReqQryOptionInstrTradeCost(pQryOptionInstrTradeCost, nRequestID);
};


int CTraderApi::ReqQryOptionInstrCommRate(CThostFtdcQryOptionInstrCommRateField* pQryOptionInstrCommRate, int nRequestID)
{
	LOG("<ReqQryOptionInstrCommRate>\n");
	if (pQryOptionInstrCommRate)
	{
		LOG("BrokerID [%s]", pQryOptionInstrCommRate->BrokerID);
		LOG("InvestorID [%s]", pQryOptionInstrCommRate->InvestorID);
		LOG("reserve1 [%s]", pQryOptionInstrCommRate->reserve1);
		LOG("ExchangeID [%s]", pQryOptionInstrCommRate->ExchangeID);
		LOG("InvestUnitID [%s]", pQryOptionInstrCommRate->InvestUnitID);
		LOG("InstrumentID [%s]", pQryOptionInstrCommRate->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryOptionInstrCommRate>\n");

	return m_pApi->ReqQryOptionInstrCommRate(pQryOptionInstrCommRate, nRequestID);
};


int CTraderApi::ReqQryExecOrder(CThostFtdcQryExecOrderField* pQryExecOrder, int nRequestID)
{
	LOG("<ReqQryExecOrder>\n");
	if (pQryExecOrder)
	{
		LOG("BrokerID [%s]", pQryExecOrder->BrokerID);
		LOG("InvestorID [%s]", pQryExecOrder->InvestorID);
		LOG("reserve1 [%s]", pQryExecOrder->reserve1);
		LOG("ExchangeID [%s]", pQryExecOrder->ExchangeID);
		LOG("ExecOrderSysID [%s]", pQryExecOrder->ExecOrderSysID);
		LOG("InsertTimeStart [%s]", pQryExecOrder->InsertTimeStart);
		LOG("InsertTimeEnd [%s]", pQryExecOrder->InsertTimeEnd);
		LOG("InstrumentID [%s]", pQryExecOrder->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryExecOrder>\n");

	return m_pApi->ReqQryExecOrder(pQryExecOrder, nRequestID);
};


int CTraderApi::ReqQryForQuote(CThostFtdcQryForQuoteField* pQryForQuote, int nRequestID)
{
	LOG("<ReqQryForQuote>\n");
	if (pQryForQuote)
	{
		LOG("BrokerID [%s]", pQryForQuote->BrokerID);
		LOG("InvestorID [%s]", pQryForQuote->InvestorID);
		LOG("reserve1 [%s]", pQryForQuote->reserve1);
		LOG("ExchangeID [%s]", pQryForQuote->ExchangeID);
		LOG("InsertTimeStart [%s]", pQryForQuote->InsertTimeStart);
		LOG("InsertTimeEnd [%s]", pQryForQuote->InsertTimeEnd);
		LOG("InvestUnitID [%s]", pQryForQuote->InvestUnitID);
		LOG("InstrumentID [%s]", pQryForQuote->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryForQuote>\n");

	return m_pApi->ReqQryForQuote(pQryForQuote, nRequestID);
};


int CTraderApi::ReqQryQuote(CThostFtdcQryQuoteField* pQryQuote, int nRequestID)
{
	LOG("<ReqQryQuote>\n");
	if (pQryQuote)
	{
		LOG("BrokerID [%s]", pQryQuote->BrokerID);
		LOG("InvestorID [%s]", pQryQuote->InvestorID);
		LOG("reserve1 [%s]", pQryQuote->reserve1);
		LOG("ExchangeID [%s]", pQryQuote->ExchangeID);
		LOG("QuoteSysID [%s]", pQryQuote->QuoteSysID);
		LOG("InsertTimeStart [%s]", pQryQuote->InsertTimeStart);
		LOG("InsertTimeEnd [%s]", pQryQuote->InsertTimeEnd);
		LOG("InvestUnitID [%s]", pQryQuote->InvestUnitID);
		LOG("InstrumentID [%s]", pQryQuote->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryQuote>\n");

	return m_pApi->ReqQryQuote(pQryQuote, nRequestID);
};


int CTraderApi::ReqQryOptionSelfClose(CThostFtdcQryOptionSelfCloseField* pQryOptionSelfClose, int nRequestID)
{
	LOG("<ReqQryOptionSelfClose>\n");
	if (pQryOptionSelfClose)
	{
		LOG("BrokerID [%s]", pQryOptionSelfClose->BrokerID);
		LOG("InvestorID [%s]", pQryOptionSelfClose->InvestorID);
		LOG("reserve1 [%s]", pQryOptionSelfClose->reserve1);
		LOG("ExchangeID [%s]", pQryOptionSelfClose->ExchangeID);
		LOG("OptionSelfCloseSysID [%s]", pQryOptionSelfClose->OptionSelfCloseSysID);
		LOG("InsertTimeStart [%s]", pQryOptionSelfClose->InsertTimeStart);
		LOG("InsertTimeEnd [%s]", pQryOptionSelfClose->InsertTimeEnd);
		LOG("InstrumentID [%s]", pQryOptionSelfClose->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryOptionSelfClose>\n");

	return m_pApi->ReqQryOptionSelfClose(pQryOptionSelfClose, nRequestID);
};


int CTraderApi::ReqQryInvestUnit(CThostFtdcQryInvestUnitField* pQryInvestUnit, int nRequestID)
{
	LOG("<ReqQryInvestUnit>\n");
	if (pQryInvestUnit)
	{
		LOG("BrokerID [%s]", pQryInvestUnit->BrokerID);
		LOG("InvestorID [%s]", pQryInvestUnit->InvestorID);
		LOG("InvestUnitID [%s]", pQryInvestUnit->InvestUnitID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryInvestUnit>\n");

	return m_pApi->ReqQryInvestUnit(pQryInvestUnit, nRequestID);
};


int CTraderApi::ReqQryCombInstrumentGuard(CThostFtdcQryCombInstrumentGuardField* pQryCombInstrumentGuard, int nRequestID)
{
	LOG("<ReqQryCombInstrumentGuard>\n");
	if (pQryCombInstrumentGuard)
	{
		LOG("BrokerID [%s]", pQryCombInstrumentGuard->BrokerID);
		LOG("reserve1 [%s]", pQryCombInstrumentGuard->reserve1);
		LOG("ExchangeID [%s]", pQryCombInstrumentGuard->ExchangeID);
		LOG("InstrumentID [%s]", pQryCombInstrumentGuard->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryCombInstrumentGuard>\n");

	return m_pApi->ReqQryCombInstrumentGuard(pQryCombInstrumentGuard, nRequestID);
};


int CTraderApi::ReqQryCombAction(CThostFtdcQryCombActionField* pQryCombAction, int nRequestID)
{
	LOG("<ReqQryCombAction>\n");
	if (pQryCombAction)
	{
		LOG("BrokerID [%s]", pQryCombAction->BrokerID);
		LOG("InvestorID [%s]", pQryCombAction->InvestorID);
		LOG("reserve1 [%s]", pQryCombAction->reserve1);
		LOG("ExchangeID [%s]", pQryCombAction->ExchangeID);
		LOG("InvestUnitID [%s]", pQryCombAction->InvestUnitID);
		LOG("InstrumentID [%s]", pQryCombAction->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryCombAction>\n");

	return m_pApi->ReqQryCombAction(pQryCombAction, nRequestID);
};


int CTraderApi::ReqQryTransferSerial(CThostFtdcQryTransferSerialField* pQryTransferSerial, int nRequestID)
{
	LOG("<ReqQryTransferSerial>\n");
	if (pQryTransferSerial)
	{
		LOG("BrokerID [%s]", pQryTransferSerial->BrokerID);
		LOG("AccountID [%s]", pQryTransferSerial->AccountID);
		LOG("BankID [%s]", pQryTransferSerial->BankID);
		LOG("CurrencyID [%s]", pQryTransferSerial->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTransferSerial>\n");

	return m_pApi->ReqQryTransferSerial(pQryTransferSerial, nRequestID);
};


int CTraderApi::ReqQryAccountregister(CThostFtdcQryAccountregisterField* pQryAccountregister, int nRequestID)
{
	LOG("<ReqQryAccountregister>\n");
	if (pQryAccountregister)
	{
		LOG("BrokerID [%s]", pQryAccountregister->BrokerID);
		LOG("AccountID [%s]", pQryAccountregister->AccountID);
		LOG("BankID [%s]", pQryAccountregister->BankID);
		LOG("BankBranchID [%s]", pQryAccountregister->BankBranchID);
		LOG("CurrencyID [%s]", pQryAccountregister->CurrencyID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryAccountregister>\n");

	return m_pApi->ReqQryAccountregister(pQryAccountregister, nRequestID);
};


int CTraderApi::ReqQryContractBank(CThostFtdcQryContractBankField* pQryContractBank, int nRequestID)
{
	LOG("<ReqQryContractBank>\n");
	if (pQryContractBank)
	{
		LOG("BrokerID [%s]", pQryContractBank->BrokerID);
		LOG("BankID [%s]", pQryContractBank->BankID);
		LOG("BankBrchID [%s]", pQryContractBank->BankBrchID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryContractBank>\n");

	return m_pApi->ReqQryContractBank(pQryContractBank, nRequestID);
};


int CTraderApi::ReqQryParkedOrder(CThostFtdcQryParkedOrderField* pQryParkedOrder, int nRequestID)
{
	LOG("<ReqQryParkedOrder>\n");
	if (pQryParkedOrder)
	{
		LOG("BrokerID [%s]", pQryParkedOrder->BrokerID);
		LOG("InvestorID [%s]", pQryParkedOrder->InvestorID);
		LOG("reserve1 [%s]", pQryParkedOrder->reserve1);
		LOG("ExchangeID [%s]", pQryParkedOrder->ExchangeID);
		LOG("InvestUnitID [%s]", pQryParkedOrder->InvestUnitID);
		LOG("InstrumentID [%s]", pQryParkedOrder->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryParkedOrder>\n");

	return m_pApi->ReqQryParkedOrder(pQryParkedOrder, nRequestID);
};


int CTraderApi::ReqQryParkedOrderAction(CThostFtdcQryParkedOrderActionField* pQryParkedOrderAction, int nRequestID)
{
	LOG("<ReqQryParkedOrderAction>\n");
	if (pQryParkedOrderAction)
	{
		LOG("BrokerID [%s]", pQryParkedOrderAction->BrokerID);
		LOG("InvestorID [%s]", pQryParkedOrderAction->InvestorID);
		LOG("reserve1 [%s]", pQryParkedOrderAction->reserve1);
		LOG("ExchangeID [%s]", pQryParkedOrderAction->ExchangeID);
		LOG("InvestUnitID [%s]", pQryParkedOrderAction->InvestUnitID);
		LOG("InstrumentID [%s]", pQryParkedOrderAction->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryParkedOrderAction>\n");

	return m_pApi->ReqQryParkedOrderAction(pQryParkedOrderAction, nRequestID);
};


int CTraderApi::ReqQryTradingNotice(CThostFtdcQryTradingNoticeField* pQryTradingNotice, int nRequestID)
{
	LOG("<ReqQryTradingNotice>\n");
	if (pQryTradingNotice)
	{
		LOG("BrokerID [%s]", pQryTradingNotice->BrokerID);
		LOG("InvestorID [%s]", pQryTradingNotice->InvestorID);
		LOG("InvestUnitID [%s]", pQryTradingNotice->InvestUnitID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryTradingNotice>\n");

	return m_pApi->ReqQryTradingNotice(pQryTradingNotice, nRequestID);
};


int CTraderApi::ReqQryBrokerTradingParams(CThostFtdcQryBrokerTradingParamsField* pQryBrokerTradingParams, int nRequestID)
{
	LOG("<ReqQryBrokerTradingParams>\n");
	if (pQryBrokerTradingParams)
	{
		LOG("BrokerID [%s]", pQryBrokerTradingParams->BrokerID);
		LOG("InvestorID [%s]", pQryBrokerTradingParams->InvestorID);
		LOG("CurrencyID [%s]", pQryBrokerTradingParams->CurrencyID);
		LOG("AccountID [%s]", pQryBrokerTradingParams->AccountID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryBrokerTradingParams>\n");

	return m_pApi->ReqQryBrokerTradingParams(pQryBrokerTradingParams, nRequestID);
};


int CTraderApi::ReqQryBrokerTradingAlgos(CThostFtdcQryBrokerTradingAlgosField* pQryBrokerTradingAlgos, int nRequestID)
{
	LOG("<ReqQryBrokerTradingAlgos>\n");
	if (pQryBrokerTradingAlgos)
	{
		LOG("BrokerID [%s]", pQryBrokerTradingAlgos->BrokerID);
		LOG("ExchangeID [%s]", pQryBrokerTradingAlgos->ExchangeID);
		LOG("reserve1 [%s]", pQryBrokerTradingAlgos->reserve1);
		LOG("InstrumentID [%s]", pQryBrokerTradingAlgos->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryBrokerTradingAlgos>\n");

	return m_pApi->ReqQryBrokerTradingAlgos(pQryBrokerTradingAlgos, nRequestID);
};


int CTraderApi::ReqQueryCFMMCTradingAccountToken(CThostFtdcQueryCFMMCTradingAccountTokenField* pQueryCFMMCTradingAccountToken, int nRequestID)
{
	LOG("<ReqQueryCFMMCTradingAccountToken>\n");
	if (pQueryCFMMCTradingAccountToken)
	{
		LOG("BrokerID [%s]", pQueryCFMMCTradingAccountToken->BrokerID);
		LOG("InvestorID [%s]", pQueryCFMMCTradingAccountToken->InvestorID);
		LOG("InvestUnitID [%s]", pQueryCFMMCTradingAccountToken->InvestUnitID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQueryCFMMCTradingAccountToken>\n");

	return m_pApi->ReqQueryCFMMCTradingAccountToken(pQueryCFMMCTradingAccountToken, nRequestID);
};


int CTraderApi::ReqFromBankToFutureByFuture(CThostFtdcReqTransferField* pReqTransfer, int nRequestID)
{
	LOG("<ReqFromBankToFutureByFuture>\n");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s]", pReqTransfer->TradeCode);
		LOG("BankID [%s]", pReqTransfer->BankID);
		LOG("BankBranchID [%s]", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s]", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s]", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s]", pReqTransfer->TradeDate);
		LOG("TradeTime [%s]", pReqTransfer->TradeTime);
		LOG("BankSerial [%s]", pReqTransfer->BankSerial);
		LOG("TradingDay [%s]", pReqTransfer->TradingDay);
		LOG("CustomerName [%s]", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s]", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s]", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s]", pReqTransfer->BankPassWord);
		LOG("AccountID [%s]", pReqTransfer->AccountID);
		LOG("Password [%s]", pReqTransfer->Password);
		LOG("UserID [%s]", pReqTransfer->UserID);
		LOG("CurrencyID [%s]", pReqTransfer->CurrencyID);
		LOG("Message [%s]", pReqTransfer->Message);
		LOG("Digest [%s]", pReqTransfer->Digest);
		LOG("DeviceID [%s]", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s]", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s]", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s]", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s]", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d]", pReqTransfer->PlateSerial);
		LOG("SessionID [%d]", pReqTransfer->SessionID);
		LOG("InstallID [%d]", pReqTransfer->InstallID);
		LOG("FutureSerial [%d]", pReqTransfer->FutureSerial);
		LOG("RequestID [%d]", pReqTransfer->RequestID);
		LOG("TID [%d]", pReqTransfer->TID);
		LOG("LastFragment [%c]", pReqTransfer->LastFragment);
		LOG("IdCardType [%c]", pReqTransfer->IdCardType);
		LOG("CustType [%c]", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c]", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c]", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c]", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c]", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c]", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c]", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c]", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf]", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf]", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf]", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf]", pReqTransfer->BrokerFee);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqFromBankToFutureByFuture>\n");

	return m_pApi->ReqFromBankToFutureByFuture(pReqTransfer, nRequestID);
};


int CTraderApi::ReqFromFutureToBankByFuture(CThostFtdcReqTransferField* pReqTransfer, int nRequestID)
{
	LOG("<ReqFromFutureToBankByFuture>\n");
	if (pReqTransfer)
	{
		LOG("TradeCode [%s]", pReqTransfer->TradeCode);
		LOG("BankID [%s]", pReqTransfer->BankID);
		LOG("BankBranchID [%s]", pReqTransfer->BankBranchID);
		LOG("BrokerID [%s]", pReqTransfer->BrokerID);
		LOG("BrokerBranchID [%s]", pReqTransfer->BrokerBranchID);
		LOG("TradeDate [%s]", pReqTransfer->TradeDate);
		LOG("TradeTime [%s]", pReqTransfer->TradeTime);
		LOG("BankSerial [%s]", pReqTransfer->BankSerial);
		LOG("TradingDay [%s]", pReqTransfer->TradingDay);
		LOG("CustomerName [%s]", pReqTransfer->CustomerName);
		LOG("IdentifiedCardNo [%s]", pReqTransfer->IdentifiedCardNo);
		LOG("BankAccount [%s]", pReqTransfer->BankAccount);
		LOG("BankPassWord [%s]", pReqTransfer->BankPassWord);
		LOG("AccountID [%s]", pReqTransfer->AccountID);
		LOG("Password [%s]", pReqTransfer->Password);
		LOG("UserID [%s]", pReqTransfer->UserID);
		LOG("CurrencyID [%s]", pReqTransfer->CurrencyID);
		LOG("Message [%s]", pReqTransfer->Message);
		LOG("Digest [%s]", pReqTransfer->Digest);
		LOG("DeviceID [%s]", pReqTransfer->DeviceID);
		LOG("BrokerIDByBank [%s]", pReqTransfer->BrokerIDByBank);
		LOG("BankSecuAcc [%s]", pReqTransfer->BankSecuAcc);
		LOG("OperNo [%s]", pReqTransfer->OperNo);
		LOG("LongCustomerName [%s]", pReqTransfer->LongCustomerName);
		LOG("PlateSerial [%d]", pReqTransfer->PlateSerial);
		LOG("SessionID [%d]", pReqTransfer->SessionID);
		LOG("InstallID [%d]", pReqTransfer->InstallID);
		LOG("FutureSerial [%d]", pReqTransfer->FutureSerial);
		LOG("RequestID [%d]", pReqTransfer->RequestID);
		LOG("TID [%d]", pReqTransfer->TID);
		LOG("LastFragment [%c]", pReqTransfer->LastFragment);
		LOG("IdCardType [%c]", pReqTransfer->IdCardType);
		LOG("CustType [%c]", pReqTransfer->CustType);
		LOG("VerifyCertNoFlag [%c]", pReqTransfer->VerifyCertNoFlag);
		LOG("FeePayFlag [%c]", pReqTransfer->FeePayFlag);
		LOG("BankAccType [%c]", pReqTransfer->BankAccType);
		LOG("BankSecuAccType [%c]", pReqTransfer->BankSecuAccType);
		LOG("BankPwdFlag [%c]", pReqTransfer->BankPwdFlag);
		LOG("SecuPwdFlag [%c]", pReqTransfer->SecuPwdFlag);
		LOG("TransferStatus [%c]", pReqTransfer->TransferStatus);
		LOG("TradeAmount [%.8lf]", pReqTransfer->TradeAmount);
		LOG("FutureFetchAmount [%.8lf]", pReqTransfer->FutureFetchAmount);
		LOG("CustFee [%.8lf]", pReqTransfer->CustFee);
		LOG("BrokerFee [%.8lf]", pReqTransfer->BrokerFee);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqFromFutureToBankByFuture>\n");

	return m_pApi->ReqFromFutureToBankByFuture(pReqTransfer, nRequestID);
};


int CTraderApi::ReqQueryBankAccountMoneyByFuture(CThostFtdcReqQueryAccountField* pReqQueryAccount, int nRequestID)
{
	LOG("<ReqQueryBankAccountMoneyByFuture>\n");
	if (pReqQueryAccount)
	{
		LOG("TradeCode [%s]", pReqQueryAccount->TradeCode);
		LOG("BankID [%s]", pReqQueryAccount->BankID);
		LOG("BankBranchID [%s]", pReqQueryAccount->BankBranchID);
		LOG("BrokerID [%s]", pReqQueryAccount->BrokerID);
		LOG("BrokerBranchID [%s]", pReqQueryAccount->BrokerBranchID);
		LOG("TradeDate [%s]", pReqQueryAccount->TradeDate);
		LOG("TradeTime [%s]", pReqQueryAccount->TradeTime);
		LOG("BankSerial [%s]", pReqQueryAccount->BankSerial);
		LOG("TradingDay [%s]", pReqQueryAccount->TradingDay);
		LOG("CustomerName [%s]", pReqQueryAccount->CustomerName);
		LOG("IdentifiedCardNo [%s]", pReqQueryAccount->IdentifiedCardNo);
		LOG("BankAccount [%s]", pReqQueryAccount->BankAccount);
		LOG("BankPassWord [%s]", pReqQueryAccount->BankPassWord);
		LOG("AccountID [%s]", pReqQueryAccount->AccountID);
		LOG("Password [%s]", pReqQueryAccount->Password);
		LOG("UserID [%s]", pReqQueryAccount->UserID);
		LOG("CurrencyID [%s]", pReqQueryAccount->CurrencyID);
		LOG("Digest [%s]", pReqQueryAccount->Digest);
		LOG("DeviceID [%s]", pReqQueryAccount->DeviceID);
		LOG("BrokerIDByBank [%s]", pReqQueryAccount->BrokerIDByBank);
		LOG("BankSecuAcc [%s]", pReqQueryAccount->BankSecuAcc);
		LOG("OperNo [%s]", pReqQueryAccount->OperNo);
		LOG("LongCustomerName [%s]", pReqQueryAccount->LongCustomerName);
		LOG("PlateSerial [%d]", pReqQueryAccount->PlateSerial);
		LOG("SessionID [%d]", pReqQueryAccount->SessionID);
		LOG("FutureSerial [%d]", pReqQueryAccount->FutureSerial);
		LOG("InstallID [%d]", pReqQueryAccount->InstallID);
		LOG("RequestID [%d]", pReqQueryAccount->RequestID);
		LOG("TID [%d]", pReqQueryAccount->TID);
		LOG("LastFragment [%c]", pReqQueryAccount->LastFragment);
		LOG("IdCardType [%c]", pReqQueryAccount->IdCardType);
		LOG("CustType [%c]", pReqQueryAccount->CustType);
		LOG("VerifyCertNoFlag [%c]", pReqQueryAccount->VerifyCertNoFlag);
		LOG("BankAccType [%c]", pReqQueryAccount->BankAccType);
		LOG("BankSecuAccType [%c]", pReqQueryAccount->BankSecuAccType);
		LOG("BankPwdFlag [%c]", pReqQueryAccount->BankPwdFlag);
		LOG("SecuPwdFlag [%c]", pReqQueryAccount->SecuPwdFlag);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQueryBankAccountMoneyByFuture>\n");

	return m_pApi->ReqQueryBankAccountMoneyByFuture(pReqQueryAccount, nRequestID);
};


int CTraderApi::ReqQryClassifiedInstrument(CThostFtdcQryClassifiedInstrumentField* pQryClassifiedInstrument, int nRequestID)
{
	LOG("<ReqQryClassifiedInstrument>\n");
	if (pQryClassifiedInstrument)
	{
		LOG("InstrumentID [%s]", pQryClassifiedInstrument->InstrumentID);
		LOG("ExchangeID [%s]", pQryClassifiedInstrument->ExchangeID);
		LOG("ExchangeInstID [%s]", pQryClassifiedInstrument->ExchangeInstID);
		LOG("ProductID [%s]", pQryClassifiedInstrument->ProductID);
		LOG("TradingType [%c]", pQryClassifiedInstrument->TradingType);
		LOG("ClassType [%c]", pQryClassifiedInstrument->ClassType);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryClassifiedInstrument>\n");

	return m_pApi->ReqQryClassifiedInstrument(pQryClassifiedInstrument, nRequestID);
};


int CTraderApi::ReqQryCombPromotionParam(CThostFtdcQryCombPromotionParamField* pQryCombPromotionParam, int nRequestID)
{
	LOG("<ReqQryCombPromotionParam>\n");
	if (pQryCombPromotionParam)
	{
		LOG("ExchangeID [%s]", pQryCombPromotionParam->ExchangeID);
		LOG("InstrumentID [%s]", pQryCombPromotionParam->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryCombPromotionParam>\n");

	return m_pApi->ReqQryCombPromotionParam(pQryCombPromotionParam, nRequestID);
};


int CTraderApi::ReqQryRiskSettleInvstPosition(CThostFtdcQryRiskSettleInvstPositionField* pQryRiskSettleInvstPosition, int nRequestID)
{
	LOG("<ReqQryRiskSettleInvstPosition>\n");
	if (pQryRiskSettleInvstPosition)
	{
		LOG("BrokerID [%s]", pQryRiskSettleInvstPosition->BrokerID);
		LOG("InvestorID [%s]", pQryRiskSettleInvstPosition->InvestorID);
		LOG("InstrumentID [%s]", pQryRiskSettleInvstPosition->InstrumentID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryRiskSettleInvstPosition>\n");

	return m_pApi->ReqQryRiskSettleInvstPosition(pQryRiskSettleInvstPosition, nRequestID);
};


int CTraderApi::ReqQryRiskSettleProductStatus(CThostFtdcQryRiskSettleProductStatusField* pQryRiskSettleProductStatus, int nRequestID)
{
	LOG("<ReqQryRiskSettleProductStatus>\n");
	if (pQryRiskSettleProductStatus)
	{
		LOG("ProductID [%s]", pQryRiskSettleProductStatus->ProductID);
	}
	LOG("nRequestID [%d]", nRequestID);
	LOG("</ReqQryRiskSettleProductStatus>\n");

	return m_pApi->ReqQryRiskSettleProductStatus(pQryRiskSettleProductStatus, nRequestID);
};

int CTraderApi::ReqQrySPBMFutureParameter(CThostFtdcQrySPBMFutureParameterField *pQrySPBMFutureParameter, int nRequestID) 
{
	return 0;
}

int CTraderApi::ReqQrySPBMOptionParameter(CThostFtdcQrySPBMOptionParameterField *pQrySPBMOptionParameter, int nRequestID) 
{
	return 0;
}
int CTraderApi::ReqQrySPBMIntraParameter(CThostFtdcQrySPBMIntraParameterField *pQrySPBMIntraParameter, int nRequestID)
{
	return 0;
}

int CTraderApi::ReqQrySPBMInterParameter(CThostFtdcQrySPBMInterParameterField *pQrySPBMInterParameter, int nRequestID)
{
	return 0;
}

int CTraderApi::ReqQrySPBMPortfDefinition(CThostFtdcQrySPBMPortfDefinitionField *pQrySPBMPortfDefinition, int nRequestID)
{
	return 0;
}

int CTraderApi::ReqQrySPBMInvestorPortfDef(CThostFtdcQrySPBMInvestorPortfDefField *pQrySPBMInvestorPortfDef, int nRequestID)
{
	return 0;
}
	
int CTraderApi::ReqQryInvestorPortfMarginRatio(CThostFtdcQryInvestorPortfMarginRatioField *pQryInvestorPortfMarginRatio, int nRequestID)
{
	return 0;
}

int CTraderApi::ReqQryInvestorProdSPBMDetail(CThostFtdcQryInvestorProdSPBMDetailField *pQryInvestorProdSPBMDetail, int nRequestID) 
{
	return 0;
}