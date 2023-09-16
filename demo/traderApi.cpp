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
	XLOG_INFO("<Release>\n");
	XLOG_INFO("</Release>\n");

	m_pApi->Release();
};

void CTraderApi::Init()
{
	XLOG_INFO("[{}] <Init>", time_str);
	XLOG_INFO("</Init>\n");

	m_pApi->Init();
};

int CTraderApi::Join()
{
	XLOG_INFO("[{}] <Join>", time_str);
	XLOG_INFO("</Join>\n");

	return m_pApi->Join();
};
const char* CTraderApi::GetTradingDay()
{
	XLOG_INFO("<GetTradingDay>\n");
	XLOG_INFO("</GetTradingDay>\n");

	return m_pApi->GetTradingDay();
};

void CTraderApi::RegisterFront(char* pszFrontAddress)
{
	XLOG_INFO("[{}] <RegisterFront>", time_str);
	XLOG_INFO("pszFrontAddress [{}]", pszFrontAddress);
	XLOG_INFO("</RegisterFront>\n");

	m_pApi->RegisterFront(pszFrontAddress);
}

void CTraderApi::RegisterNameServer(char* pszNsAddress)
{
	XLOG_INFO("<RegisterNameServer>\n");
	XLOG_INFO("pszNsAddress [{}]", pszNsAddress);
	XLOG_INFO("</RegisterNameServer>\n");

	m_pApi->RegisterNameServer(pszNsAddress);
}

void CTraderApi::RegisterFensUserInfo(CThostFtdcFensUserInfoField* pFensUserInfo)
{
	XLOG_INFO("<RegisterFensUserInfo>\n");
	if (pFensUserInfo)
	{
		XLOG_INFO("BrokerID [{}]", pFensUserInfo->BrokerID);
		XLOG_INFO("UserID [{}]", pFensUserInfo->UserID);
		XLOG_INFO("LoginMode [%c]", pFensUserInfo->LoginMode);
	}
	XLOG_INFO("</RegisterFensUserInfo>\n");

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
	XLOG_INFO("[{}] <ReqAuthenticate>", time_str);
	if (pReqAuthenticateField)
	{
		XLOG_INFO("BrokerID [{}]", pReqAuthenticateField->BrokerID);
		XLOG_INFO("UserID [{}]", pReqAuthenticateField->UserID);
		XLOG_INFO("UserProductInfo [{}]", pReqAuthenticateField->UserProductInfo);
		XLOG_INFO("AuthCode [{}]", pReqAuthenticateField->AuthCode);
		XLOG_INFO("AppID [{}]", pReqAuthenticateField->AppID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	return m_pApi->ReqAuthenticate(pReqAuthenticateField, nRequestID);
};


int CTraderApi::RegisterUserSystemInfo(CThostFtdcUserSystemInfoField* pUserSystemInfo)
{
	XLOG_INFO("<RegisterUserSystemInfo>\n");
	if (pUserSystemInfo)
	{
		XLOG_INFO("BrokerID [{}]", pUserSystemInfo->BrokerID);
		XLOG_INFO("UserID [{}]", pUserSystemInfo->UserID);
		XLOG_INFO("ClientSystemInfo [{}]", pUserSystemInfo->ClientSystemInfo);
		XLOG_INFO("reserve1 [{}]", pUserSystemInfo->reserve1);
		XLOG_INFO("ClientLoginTime [{}]", pUserSystemInfo->ClientLoginTime);
		XLOG_INFO("ClientAppID [{}]", pUserSystemInfo->ClientAppID);
		XLOG_INFO("ClientPublicIP [{}]", pUserSystemInfo->ClientPublicIP);
		XLOG_INFO("ClientLoginRemark [{}]", pUserSystemInfo->ClientLoginRemark);
		XLOG_INFO("ClientSystemInfoLen [{}]", pUserSystemInfo->ClientSystemInfoLen);
		XLOG_INFO("ClientIPPort [{}]", pUserSystemInfo->ClientIPPort);
	}
	XLOG_INFO("</RegisterUserSystemInfo>\n");

	return m_pApi->RegisterUserSystemInfo(pUserSystemInfo);
};

int CTraderApi::SubmitUserSystemInfo(CThostFtdcUserSystemInfoField* pUserSystemInfo)
{
	XLOG_INFO("<SubmitUserSystemInfo>\n");
	if (pUserSystemInfo)
	{
		XLOG_INFO("BrokerID [{}]", pUserSystemInfo->BrokerID);
		XLOG_INFO("UserID [{}]", pUserSystemInfo->UserID);
		XLOG_INFO("ClientSystemInfo [{}]", pUserSystemInfo->ClientSystemInfo);
		XLOG_INFO("reserve1 [{}]", pUserSystemInfo->reserve1);
		XLOG_INFO("ClientLoginTime [{}]", pUserSystemInfo->ClientLoginTime);
		XLOG_INFO("ClientAppID [{}]", pUserSystemInfo->ClientAppID);
		XLOG_INFO("ClientPublicIP [{}]", pUserSystemInfo->ClientPublicIP);
		XLOG_INFO("ClientLoginRemark [{}]", pUserSystemInfo->ClientLoginRemark);
		XLOG_INFO("ClientSystemInfoLen [{}]", pUserSystemInfo->ClientSystemInfoLen);
		XLOG_INFO("ClientIPPort [{}]", pUserSystemInfo->ClientIPPort);
	}
	XLOG_INFO("</SubmitUserSystemInfo>\n");

	return m_pApi->SubmitUserSystemInfo(pUserSystemInfo);
};

int CTraderApi::ReqUserLogin(CThostFtdcReqUserLoginField* pReqUserLoginField, int nRequestID)
{
	XLOG_INFO("[{}] <ReqUserLogin>", time_str);
	if (pReqUserLoginField)
	{
		XLOG_INFO("TradingDay [{}]", pReqUserLoginField->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqUserLoginField->BrokerID);
		XLOG_INFO("UserID [{}]", pReqUserLoginField->UserID);
		XLOG_INFO("Password [{}]", pReqUserLoginField->Password);
		XLOG_INFO("UserProductInfo [{}]", pReqUserLoginField->UserProductInfo);
		XLOG_INFO("InterfaceProductInfo [{}]", pReqUserLoginField->InterfaceProductInfo);
		XLOG_INFO("ProtocolInfo [{}]", pReqUserLoginField->ProtocolInfo);
		XLOG_INFO("MacAddress [{}]", pReqUserLoginField->MacAddress);
		XLOG_INFO("OneTimePassword [{}]", pReqUserLoginField->OneTimePassword);
		XLOG_INFO("reserve1 [{}]", pReqUserLoginField->reserve1);
		XLOG_INFO("LoginRemark [{}]", pReqUserLoginField->LoginRemark);
		XLOG_INFO("ClientIPAddress [{}]", pReqUserLoginField->ClientIPAddress);
		XLOG_INFO("ClientIPPort [{}]", pReqUserLoginField->ClientIPPort);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserLogin>\n");

	return m_pApi->ReqUserLogin(pReqUserLoginField, nRequestID);
};


int CTraderApi::ReqUserLogout(CThostFtdcUserLogoutField* pUserLogout, int nRequestID)
{
	XLOG_INFO("<ReqUserLogout>\n");
	if (pUserLogout)
	{
		XLOG_INFO("BrokerID [{}]", pUserLogout->BrokerID);
		XLOG_INFO("UserID [{}]", pUserLogout->UserID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserLogout>\n");

	return m_pApi->ReqUserLogout(pUserLogout, nRequestID);
};


int CTraderApi::ReqUserPasswordUpdate(CThostFtdcUserPasswordUpdateField* pUserPasswordUpdate, int nRequestID)
{
	XLOG_INFO("<ReqUserPasswordUpdate>\n");
	if (pUserPasswordUpdate)
	{
		XLOG_INFO("BrokerID [{}]", pUserPasswordUpdate->BrokerID);
		XLOG_INFO("UserID [{}]", pUserPasswordUpdate->UserID);
		XLOG_INFO("OldPassword [{}]", pUserPasswordUpdate->OldPassword);
		XLOG_INFO("NewPassword [{}]", pUserPasswordUpdate->NewPassword);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserPasswordUpdate>\n");

	return m_pApi->ReqUserPasswordUpdate(pUserPasswordUpdate, nRequestID);
};


int CTraderApi::ReqTradingAccountPasswordUpdate(CThostFtdcTradingAccountPasswordUpdateField* pTradingAccountPasswordUpdate, int nRequestID)
{
	XLOG_INFO("<ReqTradingAccountPasswordUpdate>\n");
	if (pTradingAccountPasswordUpdate)
	{
		XLOG_INFO("BrokerID [{}]", pTradingAccountPasswordUpdate->BrokerID);
		XLOG_INFO("AccountID [{}]", pTradingAccountPasswordUpdate->AccountID);
		XLOG_INFO("OldPassword [{}]", pTradingAccountPasswordUpdate->OldPassword);
		XLOG_INFO("NewPassword [{}]", pTradingAccountPasswordUpdate->NewPassword);
		XLOG_INFO("CurrencyID [{}]", pTradingAccountPasswordUpdate->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqTradingAccountPasswordUpdate>\n");

	return m_pApi->ReqTradingAccountPasswordUpdate(pTradingAccountPasswordUpdate, nRequestID);
};


int CTraderApi::ReqUserAuthMethod(CThostFtdcReqUserAuthMethodField* pReqUserAuthMethod, int nRequestID)
{
	XLOG_INFO("<ReqUserAuthMethod>\n");
	if (pReqUserAuthMethod)
	{
		XLOG_INFO("TradingDay [{}]", pReqUserAuthMethod->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqUserAuthMethod->BrokerID);
		XLOG_INFO("UserID [{}]", pReqUserAuthMethod->UserID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserAuthMethod>\n");

	return m_pApi->ReqUserAuthMethod(pReqUserAuthMethod, nRequestID);
};


int CTraderApi::ReqGenUserCaptcha(CThostFtdcReqGenUserCaptchaField* pReqGenUserCaptcha, int nRequestID)
{
	XLOG_INFO("<ReqGenUserCaptcha>\n");
	if (pReqGenUserCaptcha)
	{
		XLOG_INFO("TradingDay [{}]", pReqGenUserCaptcha->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqGenUserCaptcha->BrokerID);
		XLOG_INFO("UserID [{}]", pReqGenUserCaptcha->UserID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqGenUserCaptcha>\n");

	return m_pApi->ReqGenUserCaptcha(pReqGenUserCaptcha, nRequestID);
};


int CTraderApi::ReqGenUserText(CThostFtdcReqGenUserTextField* pReqGenUserText, int nRequestID)
{
	XLOG_INFO("<ReqGenUserText>\n");
	if (pReqGenUserText)
	{
		XLOG_INFO("TradingDay [{}]", pReqGenUserText->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqGenUserText->BrokerID);
		XLOG_INFO("UserID [{}]", pReqGenUserText->UserID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqGenUserText>\n");

	return m_pApi->ReqGenUserText(pReqGenUserText, nRequestID);
};


int CTraderApi::ReqUserLoginWithCaptcha(CThostFtdcReqUserLoginWithCaptchaField* pReqUserLoginWithCaptcha, int nRequestID)
{
	XLOG_INFO("<ReqUserLoginWithCaptcha>\n");
	if (pReqUserLoginWithCaptcha)
	{
		XLOG_INFO("TradingDay [{}]", pReqUserLoginWithCaptcha->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqUserLoginWithCaptcha->BrokerID);
		XLOG_INFO("UserID [{}]", pReqUserLoginWithCaptcha->UserID);
		XLOG_INFO("Password [{}]", pReqUserLoginWithCaptcha->Password);
		XLOG_INFO("UserProductInfo [{}]", pReqUserLoginWithCaptcha->UserProductInfo);
		XLOG_INFO("InterfaceProductInfo [{}]", pReqUserLoginWithCaptcha->InterfaceProductInfo);
		XLOG_INFO("ProtocolInfo [{}]", pReqUserLoginWithCaptcha->ProtocolInfo);
		XLOG_INFO("MacAddress [{}]", pReqUserLoginWithCaptcha->MacAddress);
		XLOG_INFO("reserve1 [{}]", pReqUserLoginWithCaptcha->reserve1);
		XLOG_INFO("LoginRemark [{}]", pReqUserLoginWithCaptcha->LoginRemark);
		XLOG_INFO("Captcha [{}]", pReqUserLoginWithCaptcha->Captcha);
		XLOG_INFO("ClientIPAddress [{}]", pReqUserLoginWithCaptcha->ClientIPAddress);
		XLOG_INFO("ClientIPPort [{}]", pReqUserLoginWithCaptcha->ClientIPPort);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserLoginWithCaptcha>\n");

	return m_pApi->ReqUserLoginWithCaptcha(pReqUserLoginWithCaptcha, nRequestID);
};


int CTraderApi::ReqUserLoginWithText(CThostFtdcReqUserLoginWithTextField* pReqUserLoginWithText, int nRequestID)
{
	XLOG_INFO("<ReqUserLoginWithText>\n");
	if (pReqUserLoginWithText)
	{
		XLOG_INFO("TradingDay [{}]", pReqUserLoginWithText->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqUserLoginWithText->BrokerID);
		XLOG_INFO("UserID [{}]", pReqUserLoginWithText->UserID);
		XLOG_INFO("Password [{}]", pReqUserLoginWithText->Password);
		XLOG_INFO("UserProductInfo [{}]", pReqUserLoginWithText->UserProductInfo);
		XLOG_INFO("InterfaceProductInfo [{}]", pReqUserLoginWithText->InterfaceProductInfo);
		XLOG_INFO("ProtocolInfo [{}]", pReqUserLoginWithText->ProtocolInfo);
		XLOG_INFO("MacAddress [{}]", pReqUserLoginWithText->MacAddress);
		XLOG_INFO("reserve1 [{}]", pReqUserLoginWithText->reserve1);
		XLOG_INFO("LoginRemark [{}]", pReqUserLoginWithText->LoginRemark);
		XLOG_INFO("Text [{}]", pReqUserLoginWithText->Text);
		XLOG_INFO("ClientIPAddress [{}]", pReqUserLoginWithText->ClientIPAddress);
		XLOG_INFO("ClientIPPort [{}]", pReqUserLoginWithText->ClientIPPort);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserLoginWithText>\n");

	return m_pApi->ReqUserLoginWithText(pReqUserLoginWithText, nRequestID);
};


int CTraderApi::ReqUserLoginWithOTP(CThostFtdcReqUserLoginWithOTPField* pReqUserLoginWithOTP, int nRequestID)
{
	XLOG_INFO("<ReqUserLoginWithOTP>\n");
	if (pReqUserLoginWithOTP)
	{
		XLOG_INFO("TradingDay [{}]", pReqUserLoginWithOTP->TradingDay);
		XLOG_INFO("BrokerID [{}]", pReqUserLoginWithOTP->BrokerID);
		XLOG_INFO("UserID [{}]", pReqUserLoginWithOTP->UserID);
		XLOG_INFO("Password [{}]", pReqUserLoginWithOTP->Password);
		XLOG_INFO("UserProductInfo [{}]", pReqUserLoginWithOTP->UserProductInfo);
		XLOG_INFO("InterfaceProductInfo [{}]", pReqUserLoginWithOTP->InterfaceProductInfo);
		XLOG_INFO("ProtocolInfo [{}]", pReqUserLoginWithOTP->ProtocolInfo);
		XLOG_INFO("MacAddress [{}]", pReqUserLoginWithOTP->MacAddress);
		XLOG_INFO("reserve1 [{}]", pReqUserLoginWithOTP->reserve1);
		XLOG_INFO("LoginRemark [{}]", pReqUserLoginWithOTP->LoginRemark);
		XLOG_INFO("OTPPassword [{}]", pReqUserLoginWithOTP->OTPPassword);
		XLOG_INFO("ClientIPAddress [{}]", pReqUserLoginWithOTP->ClientIPAddress);
		XLOG_INFO("ClientIPPort [{}]", pReqUserLoginWithOTP->ClientIPPort);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqUserLoginWithOTP>\n");

	return m_pApi->ReqUserLoginWithOTP(pReqUserLoginWithOTP, nRequestID);
};


int CTraderApi::ReqOrderInsert(CThostFtdcInputOrderField* pInputOrder, int nRequestID)
{
	XLOG_INFO("[{}] <ReqOrderInsert>", time_str);
	if (pInputOrder)
	{
		XLOG_INFO("BrokerID [{}]", pInputOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputOrder->reserve1);
		XLOG_INFO("OrderRef [{}]", pInputOrder->OrderRef);
		XLOG_INFO("UserID [{}]", pInputOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}]", pInputOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}]", pInputOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}]", pInputOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}]", pInputOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}]", pInputOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pInputOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}]", pInputOrder->AccountID);
		XLOG_INFO("CurrencyID [{}]", pInputOrder->CurrencyID);
		XLOG_INFO("ClientID [{}]", pInputOrder->ClientID);
		XLOG_INFO("reserve2 [{}]", pInputOrder->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}]", pInputOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}]", pInputOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}]", pInputOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}]", pInputOrder->RequestID);
		XLOG_INFO("UserForceClose [{}]", pInputOrder->UserForceClose);
		XLOG_INFO("IsSwapOrder [{}]", pInputOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c]", pInputOrder->OrderPriceType);
		XLOG_INFO("Direction [%c]", pInputOrder->Direction);
		XLOG_INFO("TimeCondition [%c]", pInputOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c]", pInputOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c]", pInputOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c]", pInputOrder->ForceCloseReason);
		XLOG_INFO("LimitPrice [%.8lf]", pInputOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf]", pInputOrder->StopPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);

	return m_pApi->ReqOrderInsert(pInputOrder, nRequestID);
};


int CTraderApi::ReqParkedOrderInsert(CThostFtdcParkedOrderField* pParkedOrder, int nRequestID)
{
	XLOG_INFO("<ReqParkedOrderInsert>\n");
	if (pParkedOrder)
	{
		XLOG_INFO("BrokerID [{}]", pParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pParkedOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pParkedOrder->reserve1);
		XLOG_INFO("OrderRef [{}]", pParkedOrder->OrderRef);
		XLOG_INFO("UserID [{}]", pParkedOrder->UserID);
		XLOG_INFO("CombOffsetFlag [{}]", pParkedOrder->CombOffsetFlag);
		XLOG_INFO("CombHedgeFlag [{}]", pParkedOrder->CombHedgeFlag);
		XLOG_INFO("GTDDate [{}]", pParkedOrder->GTDDate);
		XLOG_INFO("BusinessUnit [{}]", pParkedOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}]", pParkedOrder->ExchangeID);
		XLOG_INFO("ParkedOrderID [{}]", pParkedOrder->ParkedOrderID);
		XLOG_INFO("ErrorMsg [{}]", pParkedOrder->ErrorMsg);
		XLOG_INFO("AccountID [{}]", pParkedOrder->AccountID);
		XLOG_INFO("CurrencyID [{}]", pParkedOrder->CurrencyID);
		XLOG_INFO("ClientID [{}]", pParkedOrder->ClientID);
		XLOG_INFO("InvestUnitID [{}]", pParkedOrder->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pParkedOrder->reserve2);
		XLOG_INFO("MacAddress [{}]", pParkedOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pParkedOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pParkedOrder->IPAddress);
		XLOG_INFO("VolumeTotalOriginal [{}]", pParkedOrder->VolumeTotalOriginal);
		XLOG_INFO("MinVolume [{}]", pParkedOrder->MinVolume);
		XLOG_INFO("IsAutoSuspend [{}]", pParkedOrder->IsAutoSuspend);
		XLOG_INFO("RequestID [{}]", pParkedOrder->RequestID);
		XLOG_INFO("UserForceClose [{}]", pParkedOrder->UserForceClose);
		XLOG_INFO("ErrorID [{}]", pParkedOrder->ErrorID);
		XLOG_INFO("IsSwapOrder [{}]", pParkedOrder->IsSwapOrder);
		XLOG_INFO("OrderPriceType [%c]", pParkedOrder->OrderPriceType);
		XLOG_INFO("Direction [%c]", pParkedOrder->Direction);
		XLOG_INFO("TimeCondition [%c]", pParkedOrder->TimeCondition);
		XLOG_INFO("VolumeCondition [%c]", pParkedOrder->VolumeCondition);
		XLOG_INFO("ContingentCondition [%c]", pParkedOrder->ContingentCondition);
		XLOG_INFO("ForceCloseReason [%c]", pParkedOrder->ForceCloseReason);
		XLOG_INFO("UserType [%c]", pParkedOrder->UserType);
		XLOG_INFO("Status [%c]", pParkedOrder->Status);
		XLOG_INFO("LimitPrice [%.8lf]", pParkedOrder->LimitPrice);
		XLOG_INFO("StopPrice [%.8lf]", pParkedOrder->StopPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqParkedOrderInsert>\n");

	return m_pApi->ReqParkedOrderInsert(pParkedOrder, nRequestID);
};


int CTraderApi::ReqParkedOrderAction(CThostFtdcParkedOrderActionField* pParkedOrderAction, int nRequestID)
{
	XLOG_INFO("<ReqParkedOrderAction>\n");
	if (pParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pParkedOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}]", pParkedOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}]", pParkedOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}]", pParkedOrderAction->OrderSysID);
		XLOG_INFO("UserID [{}]", pParkedOrderAction->UserID);
		XLOG_INFO("reserve1 [{}]", pParkedOrderAction->reserve1);
		XLOG_INFO("ParkedOrderActionID [{}]", pParkedOrderAction->ParkedOrderActionID);
		XLOG_INFO("ErrorMsg [{}]", pParkedOrderAction->ErrorMsg);
		XLOG_INFO("InvestUnitID [{}]", pParkedOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pParkedOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pParkedOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pParkedOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pParkedOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}]", pParkedOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}]", pParkedOrderAction->RequestID);
		XLOG_INFO("FrontID [{}]", pParkedOrderAction->FrontID);
		XLOG_INFO("SessionID [{}]", pParkedOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}]", pParkedOrderAction->VolumeChange);
		XLOG_INFO("ErrorID [{}]", pParkedOrderAction->ErrorID);
		XLOG_INFO("ActionFlag [%c]", pParkedOrderAction->ActionFlag);
		XLOG_INFO("UserType [%c]", pParkedOrderAction->UserType);
		XLOG_INFO("Status [%c]", pParkedOrderAction->Status);
		XLOG_INFO("LimitPrice [%.8lf]", pParkedOrderAction->LimitPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqParkedOrderAction>\n");

	return m_pApi->ReqParkedOrderAction(pParkedOrderAction, nRequestID);
};


int CTraderApi::ReqOrderAction(CThostFtdcInputOrderActionField* pInputOrderAction, int nRequestID)
{
	XLOG_INFO("[{}] <ReqOrderAction>", time_str);
	if (pInputOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputOrderAction->InvestorID);
		XLOG_INFO("OrderRef [{}]", pInputOrderAction->OrderRef);
		XLOG_INFO("ExchangeID [{}]", pInputOrderAction->ExchangeID);
		XLOG_INFO("OrderSysID [{}]", pInputOrderAction->OrderSysID);
		XLOG_INFO("UserID [{}]", pInputOrderAction->UserID);
		XLOG_INFO("reserve1 [{}]", pInputOrderAction->reserve1);
		XLOG_INFO("InvestUnitID [{}]", pInputOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pInputOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}]", pInputOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}]", pInputOrderAction->RequestID);
		XLOG_INFO("FrontID [{}]", pInputOrderAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputOrderAction->SessionID);
		XLOG_INFO("VolumeChange [{}]", pInputOrderAction->VolumeChange);
		XLOG_INFO("ActionFlag [%c]", pInputOrderAction->ActionFlag);
		XLOG_INFO("LimitPrice [%.8lf]", pInputOrderAction->LimitPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);

	return m_pApi->ReqOrderAction(pInputOrderAction, nRequestID);
};


int CTraderApi::ReqQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField* pQryMaxOrderVolume, int nRequestID)
{
	XLOG_INFO("<ReqQryMaxOrderVolume>\n");
	if (pQryMaxOrderVolume)
	{
		XLOG_INFO("BrokerID [{}]", pQryMaxOrderVolume->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryMaxOrderVolume->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryMaxOrderVolume->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryMaxOrderVolume->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryMaxOrderVolume->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryMaxOrderVolume->InstrumentID);
		XLOG_INFO("MaxVolume [{}]", pQryMaxOrderVolume->MaxVolume);
		XLOG_INFO("Direction [%c]", pQryMaxOrderVolume->Direction);
		XLOG_INFO("OffsetFlag [%c]", pQryMaxOrderVolume->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c]", pQryMaxOrderVolume->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryMaxOrderVolume>\n");

	return m_pApi->ReqQryMaxOrderVolume(pQryMaxOrderVolume, nRequestID);
};


int CTraderApi::ReqSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* pSettlementInfoConfirm, int nRequestID)
{
	XLOG_INFO("[{}] <ReqSettlementInfoConfirm>", time_str);
	if (pSettlementInfoConfirm)
	{
		XLOG_INFO("BrokerID [{}]", pSettlementInfoConfirm->BrokerID);
		XLOG_INFO("InvestorID [{}]", pSettlementInfoConfirm->InvestorID);
		XLOG_INFO("ConfirmDate [{}]", pSettlementInfoConfirm->ConfirmDate);
		XLOG_INFO("ConfirmTime [{}]", pSettlementInfoConfirm->ConfirmTime);
		XLOG_INFO("AccountID [{}]", pSettlementInfoConfirm->AccountID);
		XLOG_INFO("CurrencyID [{}]", pSettlementInfoConfirm->CurrencyID);
		XLOG_INFO("SettlementID [{}]", pSettlementInfoConfirm->SettlementID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);

	return m_pApi->ReqSettlementInfoConfirm(pSettlementInfoConfirm, nRequestID);
};


int CTraderApi::ReqRemoveParkedOrder(CThostFtdcRemoveParkedOrderField* pRemoveParkedOrder, int nRequestID)
{
	XLOG_INFO("<ReqRemoveParkedOrder>\n");
	if (pRemoveParkedOrder)
	{
		XLOG_INFO("BrokerID [{}]", pRemoveParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pRemoveParkedOrder->InvestorID);
		XLOG_INFO("ParkedOrderID [{}]", pRemoveParkedOrder->ParkedOrderID);
		XLOG_INFO("InvestUnitID [{}]", pRemoveParkedOrder->InvestUnitID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqRemoveParkedOrder>\n");

	return m_pApi->ReqRemoveParkedOrder(pRemoveParkedOrder, nRequestID);
};


int CTraderApi::ReqRemoveParkedOrderAction(CThostFtdcRemoveParkedOrderActionField* pRemoveParkedOrderAction, int nRequestID)
{
	XLOG_INFO("<ReqRemoveParkedOrderAction>\n");
	if (pRemoveParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pRemoveParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pRemoveParkedOrderAction->InvestorID);
		XLOG_INFO("ParkedOrderActionID [{}]", pRemoveParkedOrderAction->ParkedOrderActionID);
		XLOG_INFO("InvestUnitID [{}]", pRemoveParkedOrderAction->InvestUnitID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqRemoveParkedOrderAction>\n");

	return m_pApi->ReqRemoveParkedOrderAction(pRemoveParkedOrderAction, nRequestID);
};


int CTraderApi::ReqExecOrderInsert(CThostFtdcInputExecOrderField* pInputExecOrder, int nRequestID)
{
	XLOG_INFO("<ReqExecOrderInsert>\n");
	if (pInputExecOrder)
	{
		XLOG_INFO("BrokerID [{}]", pInputExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputExecOrder->reserve1);
		XLOG_INFO("ExecOrderRef [{}]", pInputExecOrder->ExecOrderRef);
		XLOG_INFO("UserID [{}]", pInputExecOrder->UserID);
		XLOG_INFO("BusinessUnit [{}]", pInputExecOrder->BusinessUnit);
		XLOG_INFO("ExchangeID [{}]", pInputExecOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pInputExecOrder->InvestUnitID);
		XLOG_INFO("AccountID [{}]", pInputExecOrder->AccountID);
		XLOG_INFO("CurrencyID [{}]", pInputExecOrder->CurrencyID);
		XLOG_INFO("ClientID [{}]", pInputExecOrder->ClientID);
		XLOG_INFO("reserve2 [{}]", pInputExecOrder->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputExecOrder->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputExecOrder->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputExecOrder->IPAddress);
		XLOG_INFO("Volume [{}]", pInputExecOrder->Volume);
		XLOG_INFO("RequestID [{}]", pInputExecOrder->RequestID);
		XLOG_INFO("OffsetFlag [%c]", pInputExecOrder->OffsetFlag);
		XLOG_INFO("HedgeFlag [%c]", pInputExecOrder->HedgeFlag);
		XLOG_INFO("ActionType [%c]", pInputExecOrder->ActionType);
		XLOG_INFO("PosiDirection [%c]", pInputExecOrder->PosiDirection);
		XLOG_INFO("ReservePositionFlag [%c]", pInputExecOrder->ReservePositionFlag);
		XLOG_INFO("CloseFlag [%c]", pInputExecOrder->CloseFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqExecOrderInsert>\n");

	return m_pApi->ReqExecOrderInsert(pInputExecOrder, nRequestID);
};


int CTraderApi::ReqExecOrderAction(CThostFtdcInputExecOrderActionField* pInputExecOrderAction, int nRequestID)
{
	XLOG_INFO("<ReqExecOrderAction>\n");
	if (pInputExecOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputExecOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputExecOrderAction->InvestorID);
		XLOG_INFO("ExecOrderRef [{}]", pInputExecOrderAction->ExecOrderRef);
		XLOG_INFO("ExchangeID [{}]", pInputExecOrderAction->ExchangeID);
		XLOG_INFO("ExecOrderSysID [{}]", pInputExecOrderAction->ExecOrderSysID);
		XLOG_INFO("UserID [{}]", pInputExecOrderAction->UserID);
		XLOG_INFO("reserve1 [{}]", pInputExecOrderAction->reserve1);
		XLOG_INFO("InvestUnitID [{}]", pInputExecOrderAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pInputExecOrderAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputExecOrderAction->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputExecOrderAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputExecOrderAction->IPAddress);
		XLOG_INFO("ExecOrderActionRef [{}]", pInputExecOrderAction->ExecOrderActionRef);
		XLOG_INFO("RequestID [{}]", pInputExecOrderAction->RequestID);
		XLOG_INFO("FrontID [{}]", pInputExecOrderAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputExecOrderAction->SessionID);
		XLOG_INFO("ActionFlag [%c]", pInputExecOrderAction->ActionFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqExecOrderAction>\n");

	return m_pApi->ReqExecOrderAction(pInputExecOrderAction, nRequestID);
};


int CTraderApi::ReqForQuoteInsert(CThostFtdcInputForQuoteField* pInputForQuote, int nRequestID)
{
	XLOG_INFO("<ReqForQuoteInsert>\n");
	if (pInputForQuote)
	{
		XLOG_INFO("BrokerID [{}]", pInputForQuote->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputForQuote->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputForQuote->reserve1);
		XLOG_INFO("ForQuoteRef [{}]", pInputForQuote->ForQuoteRef);
		XLOG_INFO("UserID [{}]", pInputForQuote->UserID);
		XLOG_INFO("ExchangeID [{}]", pInputForQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pInputForQuote->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pInputForQuote->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputForQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputForQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputForQuote->IPAddress);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqForQuoteInsert>\n");

	return m_pApi->ReqForQuoteInsert(pInputForQuote, nRequestID);
};


int CTraderApi::ReqQuoteInsert(CThostFtdcInputQuoteField* pInputQuote, int nRequestID)
{
	XLOG_INFO("<ReqQuoteInsert>\n");
	if (pInputQuote)
	{
		XLOG_INFO("BrokerID [{}]", pInputQuote->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputQuote->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputQuote->reserve1);
		XLOG_INFO("QuoteRef [{}]", pInputQuote->QuoteRef);
		XLOG_INFO("UserID [{}]", pInputQuote->UserID);
		XLOG_INFO("BusinessUnit [{}]", pInputQuote->BusinessUnit);
		XLOG_INFO("AskOrderRef [{}]", pInputQuote->AskOrderRef);
		XLOG_INFO("BidOrderRef [{}]", pInputQuote->BidOrderRef);
		XLOG_INFO("ForQuoteSysID [{}]", pInputQuote->ForQuoteSysID);
		XLOG_INFO("ExchangeID [{}]", pInputQuote->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pInputQuote->InvestUnitID);
		XLOG_INFO("ClientID [{}]", pInputQuote->ClientID);
		XLOG_INFO("reserve2 [{}]", pInputQuote->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputQuote->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputQuote->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputQuote->IPAddress);
		XLOG_INFO("ReplaceSysID [{}]", pInputQuote->ReplaceSysID);
		XLOG_INFO("AskVolume [{}]", pInputQuote->AskVolume);
		XLOG_INFO("BidVolume [{}]", pInputQuote->BidVolume);
		XLOG_INFO("RequestID [{}]", pInputQuote->RequestID);
		XLOG_INFO("AskOffsetFlag [%c]", pInputQuote->AskOffsetFlag);
		XLOG_INFO("BidOffsetFlag [%c]", pInputQuote->BidOffsetFlag);
		XLOG_INFO("AskHedgeFlag [%c]", pInputQuote->AskHedgeFlag);
		XLOG_INFO("BidHedgeFlag [%c]", pInputQuote->BidHedgeFlag);
		XLOG_INFO("AskPrice [%.8lf]", pInputQuote->AskPrice);
		XLOG_INFO("BidPrice [%.8lf]", pInputQuote->BidPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQuoteInsert>\n");

	return m_pApi->ReqQuoteInsert(pInputQuote, nRequestID);
};


int CTraderApi::ReqQuoteAction(CThostFtdcInputQuoteActionField* pInputQuoteAction, int nRequestID)
{
	XLOG_INFO("<ReqQuoteAction>\n");
	if (pInputQuoteAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputQuoteAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputQuoteAction->InvestorID);
		XLOG_INFO("QuoteRef [{}]", pInputQuoteAction->QuoteRef);
		XLOG_INFO("ExchangeID [{}]", pInputQuoteAction->ExchangeID);
		XLOG_INFO("QuoteSysID [{}]", pInputQuoteAction->QuoteSysID);
		XLOG_INFO("UserID [{}]", pInputQuoteAction->UserID);
		XLOG_INFO("reserve1 [{}]", pInputQuoteAction->reserve1);
		XLOG_INFO("InvestUnitID [{}]", pInputQuoteAction->InvestUnitID);
		XLOG_INFO("ClientID [{}]", pInputQuoteAction->ClientID);
		XLOG_INFO("reserve2 [{}]", pInputQuoteAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputQuoteAction->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputQuoteAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputQuoteAction->IPAddress);
		XLOG_INFO("QuoteActionRef [{}]", pInputQuoteAction->QuoteActionRef);
		XLOG_INFO("RequestID [{}]", pInputQuoteAction->RequestID);
		XLOG_INFO("FrontID [{}]", pInputQuoteAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputQuoteAction->SessionID);
		XLOG_INFO("ActionFlag [%c]", pInputQuoteAction->ActionFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQuoteAction>\n");

	return m_pApi->ReqQuoteAction(pInputQuoteAction, nRequestID);
};


int CTraderApi::ReqBatchOrderAction(CThostFtdcInputBatchOrderActionField* pInputBatchOrderAction, int nRequestID)
{
	XLOG_INFO("<ReqBatchOrderAction>\n");
	if (pInputBatchOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputBatchOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputBatchOrderAction->InvestorID);
		XLOG_INFO("ExchangeID [{}]", pInputBatchOrderAction->ExchangeID);
		XLOG_INFO("UserID [{}]", pInputBatchOrderAction->UserID);
		XLOG_INFO("InvestUnitID [{}]", pInputBatchOrderAction->InvestUnitID);
		XLOG_INFO("reserve1 [{}]", pInputBatchOrderAction->reserve1);
		XLOG_INFO("MacAddress [{}]", pInputBatchOrderAction->MacAddress);
		XLOG_INFO("IPAddress [{}]", pInputBatchOrderAction->IPAddress);
		XLOG_INFO("OrderActionRef [{}]", pInputBatchOrderAction->OrderActionRef);
		XLOG_INFO("RequestID [{}]", pInputBatchOrderAction->RequestID);
		XLOG_INFO("FrontID [{}]", pInputBatchOrderAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputBatchOrderAction->SessionID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqBatchOrderAction>\n");

	return m_pApi->ReqBatchOrderAction(pInputBatchOrderAction, nRequestID);
};


int CTraderApi::ReqOptionSelfCloseInsert(CThostFtdcInputOptionSelfCloseField* pInputOptionSelfClose, int nRequestID)
{
	XLOG_INFO("<ReqOptionSelfCloseInsert>\n");
	if (pInputOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}]", pInputOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputOptionSelfClose->reserve1);
		XLOG_INFO("OptionSelfCloseRef [{}]", pInputOptionSelfClose->OptionSelfCloseRef);
		XLOG_INFO("UserID [{}]", pInputOptionSelfClose->UserID);
		XLOG_INFO("BusinessUnit [{}]", pInputOptionSelfClose->BusinessUnit);
		XLOG_INFO("ExchangeID [{}]", pInputOptionSelfClose->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pInputOptionSelfClose->InvestUnitID);
		XLOG_INFO("AccountID [{}]", pInputOptionSelfClose->AccountID);
		XLOG_INFO("CurrencyID [{}]", pInputOptionSelfClose->CurrencyID);
		XLOG_INFO("ClientID [{}]", pInputOptionSelfClose->ClientID);
		XLOG_INFO("reserve2 [{}]", pInputOptionSelfClose->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputOptionSelfClose->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputOptionSelfClose->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputOptionSelfClose->IPAddress);
		XLOG_INFO("Volume [{}]", pInputOptionSelfClose->Volume);
		XLOG_INFO("RequestID [{}]", pInputOptionSelfClose->RequestID);
		XLOG_INFO("HedgeFlag [%c]", pInputOptionSelfClose->HedgeFlag);
		XLOG_INFO("OptSelfCloseFlag [%c]", pInputOptionSelfClose->OptSelfCloseFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqOptionSelfCloseInsert>\n");

	return m_pApi->ReqOptionSelfCloseInsert(pInputOptionSelfClose, nRequestID);
};


int CTraderApi::ReqOptionSelfCloseAction(CThostFtdcInputOptionSelfCloseActionField* pInputOptionSelfCloseAction, int nRequestID)
{
	XLOG_INFO("<ReqOptionSelfCloseAction>\n");
	if (pInputOptionSelfCloseAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputOptionSelfCloseAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputOptionSelfCloseAction->InvestorID);
		XLOG_INFO("OptionSelfCloseRef [{}]", pInputOptionSelfCloseAction->OptionSelfCloseRef);
		XLOG_INFO("ExchangeID [{}]", pInputOptionSelfCloseAction->ExchangeID);
		XLOG_INFO("OptionSelfCloseSysID [{}]", pInputOptionSelfCloseAction->OptionSelfCloseSysID);
		XLOG_INFO("UserID [{}]", pInputOptionSelfCloseAction->UserID);
		XLOG_INFO("reserve1 [{}]", pInputOptionSelfCloseAction->reserve1);
		XLOG_INFO("InvestUnitID [{}]", pInputOptionSelfCloseAction->InvestUnitID);
		XLOG_INFO("reserve2 [{}]", pInputOptionSelfCloseAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputOptionSelfCloseAction->MacAddress);
		XLOG_INFO("InstrumentID [{}]", pInputOptionSelfCloseAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputOptionSelfCloseAction->IPAddress);
		XLOG_INFO("OptionSelfCloseActionRef [{}]", pInputOptionSelfCloseAction->OptionSelfCloseActionRef);
		XLOG_INFO("RequestID [{}]", pInputOptionSelfCloseAction->RequestID);
		XLOG_INFO("FrontID [{}]", pInputOptionSelfCloseAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputOptionSelfCloseAction->SessionID);
		XLOG_INFO("ActionFlag [%c]", pInputOptionSelfCloseAction->ActionFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqOptionSelfCloseAction>\n");

	return m_pApi->ReqOptionSelfCloseAction(pInputOptionSelfCloseAction, nRequestID);
};


int CTraderApi::ReqCombActionInsert(CThostFtdcInputCombActionField* pInputCombAction, int nRequestID)
{
	XLOG_INFO("<ReqCombActionInsert>\n");
	if (pInputCombAction)
	{
		XLOG_INFO("BrokerID [{}]", pInputCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pInputCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}]", pInputCombAction->reserve1);
		XLOG_INFO("CombActionRef [{}]", pInputCombAction->CombActionRef);
		XLOG_INFO("UserID [{}]", pInputCombAction->UserID);
		XLOG_INFO("ExchangeID [{}]", pInputCombAction->ExchangeID);
		XLOG_INFO("reserve2 [{}]", pInputCombAction->reserve2);
		XLOG_INFO("MacAddress [{}]", pInputCombAction->MacAddress);
		XLOG_INFO("InvestUnitID [{}]", pInputCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pInputCombAction->InstrumentID);
		XLOG_INFO("IPAddress [{}]", pInputCombAction->IPAddress);
		XLOG_INFO("Volume [{}]", pInputCombAction->Volume);
		XLOG_INFO("FrontID [{}]", pInputCombAction->FrontID);
		XLOG_INFO("SessionID [{}]", pInputCombAction->SessionID);
		XLOG_INFO("Direction [%c]", pInputCombAction->Direction);
		XLOG_INFO("CombDirection [%c]", pInputCombAction->CombDirection);
		XLOG_INFO("HedgeFlag [%c]", pInputCombAction->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqCombActionInsert>\n");

	return m_pApi->ReqCombActionInsert(pInputCombAction, nRequestID);
};


int CTraderApi::ReqQryOrder(CThostFtdcQryOrderField* pQryOrder, int nRequestID)
{
	XLOG_INFO("<ReqQryOrder>\n");
	if (pQryOrder)
	{
		XLOG_INFO("BrokerID [{}]", pQryOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryOrder->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryOrder->ExchangeID);
		XLOG_INFO("OrderSysID [{}]", pQryOrder->OrderSysID);
		XLOG_INFO("InsertTimeStart [{}]", pQryOrder->InsertTimeStart);
		XLOG_INFO("InsertTimeEnd [{}]", pQryOrder->InsertTimeEnd);
		XLOG_INFO("InvestUnitID [{}]", pQryOrder->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryOrder->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryOrder>\n");

	return m_pApi->ReqQryOrder(pQryOrder, nRequestID);
};


int CTraderApi::ReqQryTrade(CThostFtdcQryTradeField* pQryTrade, int nRequestID)
{
	XLOG_INFO("<ReqQryTrade>\n");
	if (pQryTrade)
	{
		XLOG_INFO("BrokerID [{}]", pQryTrade->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryTrade->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryTrade->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryTrade->ExchangeID);
		XLOG_INFO("TradeID [{}]", pQryTrade->TradeID);
		XLOG_INFO("TradeTimeStart [{}]", pQryTrade->TradeTimeStart);
		XLOG_INFO("TradeTimeEnd [{}]", pQryTrade->TradeTimeEnd);
		XLOG_INFO("InvestUnitID [{}]", pQryTrade->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryTrade->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTrade>\n");

	return m_pApi->ReqQryTrade(pQryTrade, nRequestID);
};


int CTraderApi::ReqQryInvestorPosition(CThostFtdcQryInvestorPositionField* pQryInvestorPosition, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestorPosition>\n");
	if (pQryInvestorPosition)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestorPosition->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestorPosition->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInvestorPosition->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInvestorPosition->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInvestorPosition->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryInvestorPosition->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestorPosition>\n");

	return m_pApi->ReqQryInvestorPosition(pQryInvestorPosition, nRequestID);
};


int CTraderApi::ReqQryTradingAccount(CThostFtdcQryTradingAccountField* pQryTradingAccount, int nRequestID)
{
	XLOG_INFO("<ReqQryTradingAccount>\n");
	if (pQryTradingAccount)
	{
		XLOG_INFO("BrokerID [{}]", pQryTradingAccount->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryTradingAccount->InvestorID);
		XLOG_INFO("CurrencyID [{}]", pQryTradingAccount->CurrencyID);
		XLOG_INFO("AccountID [{}]", pQryTradingAccount->AccountID);
		XLOG_INFO("BizType [%c]", pQryTradingAccount->BizType);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTradingAccount>\n");

	return m_pApi->ReqQryTradingAccount(pQryTradingAccount, nRequestID);
};


int CTraderApi::ReqQryInvestor(CThostFtdcQryInvestorField* pQryInvestor, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestor>\n");
	if (pQryInvestor)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestor->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestor->InvestorID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestor>\n");

	return m_pApi->ReqQryInvestor(pQryInvestor, nRequestID);
};


int CTraderApi::ReqQryTradingCode(CThostFtdcQryTradingCodeField* pQryTradingCode, int nRequestID)
{
	XLOG_INFO("<ReqQryTradingCode>\n");
	if (pQryTradingCode)
	{
		XLOG_INFO("BrokerID [{}]", pQryTradingCode->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryTradingCode->InvestorID);
		XLOG_INFO("ExchangeID [{}]", pQryTradingCode->ExchangeID);
		XLOG_INFO("ClientID [{}]", pQryTradingCode->ClientID);
		XLOG_INFO("InvestUnitID [{}]", pQryTradingCode->InvestUnitID);
		XLOG_INFO("ClientIDType [%c]", pQryTradingCode->ClientIDType);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTradingCode>\n");

	return m_pApi->ReqQryTradingCode(pQryTradingCode, nRequestID);
};


int CTraderApi::ReqQryInstrumentMarginRate(CThostFtdcQryInstrumentMarginRateField* pQryInstrumentMarginRate, int nRequestID)
{
	XLOG_INFO("<ReqQryInstrumentMarginRate>\n");
	if (pQryInstrumentMarginRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryInstrumentMarginRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInstrumentMarginRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInstrumentMarginRate->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInstrumentMarginRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInstrumentMarginRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryInstrumentMarginRate->InstrumentID);
		XLOG_INFO("HedgeFlag [%c]", pQryInstrumentMarginRate->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInstrumentMarginRate>\n");

	return m_pApi->ReqQryInstrumentMarginRate(pQryInstrumentMarginRate, nRequestID);
};


int CTraderApi::ReqQryInstrumentCommissionRate(CThostFtdcQryInstrumentCommissionRateField* pQryInstrumentCommissionRate, int nRequestID)
{
	XLOG_INFO("<ReqQryInstrumentCommissionRate>\n");
	if (pQryInstrumentCommissionRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryInstrumentCommissionRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInstrumentCommissionRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInstrumentCommissionRate->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInstrumentCommissionRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInstrumentCommissionRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryInstrumentCommissionRate->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInstrumentCommissionRate>\n");

	return m_pApi->ReqQryInstrumentCommissionRate(pQryInstrumentCommissionRate, nRequestID);
};


int CTraderApi::ReqQryExchange(CThostFtdcQryExchangeField* pQryExchange, int nRequestID)
{
	XLOG_INFO("<ReqQryExchange>\n");
	if (pQryExchange)
	{
		XLOG_INFO("ExchangeID [{}]", pQryExchange->ExchangeID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryExchange>\n");

	return m_pApi->ReqQryExchange(pQryExchange, nRequestID);
};


int CTraderApi::ReqQryProduct(CThostFtdcQryProductField* pQryProduct, int nRequestID)
{
	XLOG_INFO("<ReqQryProduct>\n");
	if (pQryProduct)
	{
		XLOG_INFO("reserve1 [{}]", pQryProduct->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryProduct->ExchangeID);
		XLOG_INFO("ProductID [{}]", pQryProduct->ProductID);
		XLOG_INFO("ProductClass [%c]", pQryProduct->ProductClass);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryProduct>\n");

	return m_pApi->ReqQryProduct(pQryProduct, nRequestID);
};


int CTraderApi::ReqQryInstrument(CThostFtdcQryInstrumentField* pQryInstrument, int nRequestID)
{
	XLOG_INFO("<ReqQryInstrument>\n");
	if (pQryInstrument)
	{
		XLOG_INFO("reserve1 [{}]", pQryInstrument->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInstrument->ExchangeID);
		XLOG_INFO("reserve2 [{}]", pQryInstrument->reserve2);
		XLOG_INFO("reserve3 [{}]", pQryInstrument->reserve3);
		XLOG_INFO("InstrumentID [{}]", pQryInstrument->InstrumentID);
		XLOG_INFO("ExchangeInstID [{}]", pQryInstrument->ExchangeInstID);
		XLOG_INFO("ProductID [{}]", pQryInstrument->ProductID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInstrument>\n");

	return m_pApi->ReqQryInstrument(pQryInstrument, nRequestID);
};


int CTraderApi::ReqQryDepthMarketData(CThostFtdcQryDepthMarketDataField* pQryDepthMarketData, int nRequestID)
{
	XLOG_INFO("<ReqQryDepthMarketData>\n");
	if (pQryDepthMarketData)
	{
		XLOG_INFO("reserve1 [{}]", pQryDepthMarketData->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryDepthMarketData->ExchangeID);
		XLOG_INFO("InstrumentID [{}]", pQryDepthMarketData->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryDepthMarketData>\n");

	return m_pApi->ReqQryDepthMarketData(pQryDepthMarketData, nRequestID);
};


int CTraderApi::ReqQryTraderOffer(CThostFtdcQryTraderOfferField* pQryTraderOffer, int nRequestID)
{
	XLOG_INFO("<ReqQryTraderOffer>\n");
	if (pQryTraderOffer)
	{
		XLOG_INFO("ExchangeID [{}]", pQryTraderOffer->ExchangeID);
		XLOG_INFO("ParticipantID [{}]", pQryTraderOffer->ParticipantID);
		XLOG_INFO("TraderID [{}]", pQryTraderOffer->TraderID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTraderOffer>\n");

	return m_pApi->ReqQryTraderOffer(pQryTraderOffer, nRequestID);
};


int CTraderApi::ReqQrySettlementInfo(CThostFtdcQrySettlementInfoField* pQrySettlementInfo, int nRequestID)
{
	XLOG_INFO("<ReqQrySettlementInfo>\n");
	if (pQrySettlementInfo)
	{
		XLOG_INFO("BrokerID [{}]", pQrySettlementInfo->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQrySettlementInfo->InvestorID);
		XLOG_INFO("TradingDay [{}]", pQrySettlementInfo->TradingDay);
		XLOG_INFO("AccountID [{}]", pQrySettlementInfo->AccountID);
		XLOG_INFO("CurrencyID [{}]", pQrySettlementInfo->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySettlementInfo>\n");

	return m_pApi->ReqQrySettlementInfo(pQrySettlementInfo, nRequestID);
};


int CTraderApi::ReqQryTransferBank(CThostFtdcQryTransferBankField* pQryTransferBank, int nRequestID)
{
	XLOG_INFO("<ReqQryTransferBank>\n");
	if (pQryTransferBank)
	{
		XLOG_INFO("BankID [{}]", pQryTransferBank->BankID);
		XLOG_INFO("BankBrchID [{}]", pQryTransferBank->BankBrchID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTransferBank>\n");

	return m_pApi->ReqQryTransferBank(pQryTransferBank, nRequestID);
};


int CTraderApi::ReqQryInvestorPositionDetail(CThostFtdcQryInvestorPositionDetailField* pQryInvestorPositionDetail, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestorPositionDetail>\n");
	if (pQryInvestorPositionDetail)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestorPositionDetail->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestorPositionDetail->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInvestorPositionDetail->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInvestorPositionDetail->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInvestorPositionDetail->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryInvestorPositionDetail->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestorPositionDetail>\n");

	return m_pApi->ReqQryInvestorPositionDetail(pQryInvestorPositionDetail, nRequestID);
};


int CTraderApi::ReqQryNotice(CThostFtdcQryNoticeField* pQryNotice, int nRequestID)
{
	XLOG_INFO("<ReqQryNotice>\n");
	if (pQryNotice)
	{
		XLOG_INFO("BrokerID [{}]", pQryNotice->BrokerID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryNotice>\n");

	return m_pApi->ReqQryNotice(pQryNotice, nRequestID);
};


int CTraderApi::ReqQrySettlementInfoConfirm(CThostFtdcQrySettlementInfoConfirmField* pQrySettlementInfoConfirm, int nRequestID)
{
	XLOG_INFO("<ReqQrySettlementInfoConfirm>\n");
	if (pQrySettlementInfoConfirm)
	{
		XLOG_INFO("BrokerID [{}]", pQrySettlementInfoConfirm->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQrySettlementInfoConfirm->InvestorID);
		XLOG_INFO("AccountID [{}]", pQrySettlementInfoConfirm->AccountID);
		XLOG_INFO("CurrencyID [{}]", pQrySettlementInfoConfirm->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySettlementInfoConfirm>\n");

	return m_pApi->ReqQrySettlementInfoConfirm(pQrySettlementInfoConfirm, nRequestID);
};


int CTraderApi::ReqQryInvestorPositionCombineDetail(CThostFtdcQryInvestorPositionCombineDetailField* pQryInvestorPositionCombineDetail, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestorPositionCombineDetail>\n");
	if (pQryInvestorPositionCombineDetail)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestorPositionCombineDetail->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestorPositionCombineDetail->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInvestorPositionCombineDetail->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInvestorPositionCombineDetail->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInvestorPositionCombineDetail->InvestUnitID);
		XLOG_INFO("CombInstrumentID [{}]", pQryInvestorPositionCombineDetail->CombInstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestorPositionCombineDetail>\n");

	return m_pApi->ReqQryInvestorPositionCombineDetail(pQryInvestorPositionCombineDetail, nRequestID);
};


int CTraderApi::ReqQryCFMMCTradingAccountKey(CThostFtdcQryCFMMCTradingAccountKeyField* pQryCFMMCTradingAccountKey, int nRequestID)
{
	XLOG_INFO("<ReqQryCFMMCTradingAccountKey>\n");
	if (pQryCFMMCTradingAccountKey)
	{
		XLOG_INFO("BrokerID [{}]", pQryCFMMCTradingAccountKey->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryCFMMCTradingAccountKey->InvestorID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryCFMMCTradingAccountKey>\n");

	return m_pApi->ReqQryCFMMCTradingAccountKey(pQryCFMMCTradingAccountKey, nRequestID);
};


int CTraderApi::ReqQryEWarrantOffset(CThostFtdcQryEWarrantOffsetField* pQryEWarrantOffset, int nRequestID)
{
	XLOG_INFO("<ReqQryEWarrantOffset>\n");
	if (pQryEWarrantOffset)
	{
		XLOG_INFO("BrokerID [{}]", pQryEWarrantOffset->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryEWarrantOffset->InvestorID);
		XLOG_INFO("ExchangeID [{}]", pQryEWarrantOffset->ExchangeID);
		XLOG_INFO("reserve1 [{}]", pQryEWarrantOffset->reserve1);
		XLOG_INFO("InvestUnitID [{}]", pQryEWarrantOffset->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryEWarrantOffset->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryEWarrantOffset>\n");

	return m_pApi->ReqQryEWarrantOffset(pQryEWarrantOffset, nRequestID);
};


int CTraderApi::ReqQryInvestorProductGroupMargin(CThostFtdcQryInvestorProductGroupMarginField* pQryInvestorProductGroupMargin, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestorProductGroupMargin>\n");
	if (pQryInvestorProductGroupMargin)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestorProductGroupMargin->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestorProductGroupMargin->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInvestorProductGroupMargin->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryInvestorProductGroupMargin->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryInvestorProductGroupMargin->InvestUnitID);
		XLOG_INFO("ProductGroupID [{}]", pQryInvestorProductGroupMargin->ProductGroupID);
		XLOG_INFO("HedgeFlag [%c]", pQryInvestorProductGroupMargin->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestorProductGroupMargin>\n");

	return m_pApi->ReqQryInvestorProductGroupMargin(pQryInvestorProductGroupMargin, nRequestID);
};


int CTraderApi::ReqQryExchangeMarginRate(CThostFtdcQryExchangeMarginRateField* pQryExchangeMarginRate, int nRequestID)
{
	XLOG_INFO("<ReqQryExchangeMarginRate>\n");
	if (pQryExchangeMarginRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryExchangeMarginRate->BrokerID);
		XLOG_INFO("reserve1 [{}]", pQryExchangeMarginRate->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryExchangeMarginRate->ExchangeID);
		XLOG_INFO("InstrumentID [{}]", pQryExchangeMarginRate->InstrumentID);
		XLOG_INFO("HedgeFlag [%c]", pQryExchangeMarginRate->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryExchangeMarginRate>\n");

	return m_pApi->ReqQryExchangeMarginRate(pQryExchangeMarginRate, nRequestID);
};


int CTraderApi::ReqQryExchangeMarginRateAdjust(CThostFtdcQryExchangeMarginRateAdjustField* pQryExchangeMarginRateAdjust, int nRequestID)
{
	XLOG_INFO("<ReqQryExchangeMarginRateAdjust>\n");
	if (pQryExchangeMarginRateAdjust)
	{
		XLOG_INFO("BrokerID [{}]", pQryExchangeMarginRateAdjust->BrokerID);
		XLOG_INFO("reserve1 [{}]", pQryExchangeMarginRateAdjust->reserve1);
		XLOG_INFO("InstrumentID [{}]", pQryExchangeMarginRateAdjust->InstrumentID);
		XLOG_INFO("HedgeFlag [%c]", pQryExchangeMarginRateAdjust->HedgeFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryExchangeMarginRateAdjust>\n");

	return m_pApi->ReqQryExchangeMarginRateAdjust(pQryExchangeMarginRateAdjust, nRequestID);
};


int CTraderApi::ReqQryExchangeRate(CThostFtdcQryExchangeRateField* pQryExchangeRate, int nRequestID)
{
	XLOG_INFO("<ReqQryExchangeRate>\n");
	if (pQryExchangeRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryExchangeRate->BrokerID);
		XLOG_INFO("FromCurrencyID [{}]", pQryExchangeRate->FromCurrencyID);
		XLOG_INFO("ToCurrencyID [{}]", pQryExchangeRate->ToCurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryExchangeRate>\n");

	return m_pApi->ReqQryExchangeRate(pQryExchangeRate, nRequestID);
};


int CTraderApi::ReqQrySecAgentACIDMap(CThostFtdcQrySecAgentACIDMapField* pQrySecAgentACIDMap, int nRequestID)
{
	XLOG_INFO("<ReqQrySecAgentACIDMap>\n");
	if (pQrySecAgentACIDMap)
	{
		XLOG_INFO("BrokerID [{}]", pQrySecAgentACIDMap->BrokerID);
		XLOG_INFO("UserID [{}]", pQrySecAgentACIDMap->UserID);
		XLOG_INFO("AccountID [{}]", pQrySecAgentACIDMap->AccountID);
		XLOG_INFO("CurrencyID [{}]", pQrySecAgentACIDMap->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySecAgentACIDMap>\n");

	return m_pApi->ReqQrySecAgentACIDMap(pQrySecAgentACIDMap, nRequestID);
};


int CTraderApi::ReqQryProductExchRate(CThostFtdcQryProductExchRateField* pQryProductExchRate, int nRequestID)
{
	XLOG_INFO("<ReqQryProductExchRate>\n");
	if (pQryProductExchRate)
	{
		XLOG_INFO("reserve1 [{}]", pQryProductExchRate->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryProductExchRate->ExchangeID);
		XLOG_INFO("ProductID [{}]", pQryProductExchRate->ProductID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryProductExchRate>\n");

	return m_pApi->ReqQryProductExchRate(pQryProductExchRate, nRequestID);
};


int CTraderApi::ReqQryProductGroup(CThostFtdcQryProductGroupField* pQryProductGroup, int nRequestID)
{
	XLOG_INFO("<ReqQryProductGroup>\n");
	if (pQryProductGroup)
	{
		XLOG_INFO("reserve1 [{}]", pQryProductGroup->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryProductGroup->ExchangeID);
		XLOG_INFO("ProductID [{}]", pQryProductGroup->ProductID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryProductGroup>\n");

	return m_pApi->ReqQryProductGroup(pQryProductGroup, nRequestID);
};


int CTraderApi::ReqQryMMInstrumentCommissionRate(CThostFtdcQryMMInstrumentCommissionRateField* pQryMMInstrumentCommissionRate, int nRequestID)
{
	XLOG_INFO("<ReqQryMMInstrumentCommissionRate>\n");
	if (pQryMMInstrumentCommissionRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryMMInstrumentCommissionRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryMMInstrumentCommissionRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryMMInstrumentCommissionRate->reserve1);
		XLOG_INFO("InstrumentID [{}]", pQryMMInstrumentCommissionRate->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryMMInstrumentCommissionRate>\n");

	return m_pApi->ReqQryMMInstrumentCommissionRate(pQryMMInstrumentCommissionRate, nRequestID);
};


int CTraderApi::ReqQryMMOptionInstrCommRate(CThostFtdcQryMMOptionInstrCommRateField* pQryMMOptionInstrCommRate, int nRequestID)
{
	XLOG_INFO("<ReqQryMMOptionInstrCommRate>\n");
	if (pQryMMOptionInstrCommRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryMMOptionInstrCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryMMOptionInstrCommRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryMMOptionInstrCommRate->reserve1);
		XLOG_INFO("InstrumentID [{}]", pQryMMOptionInstrCommRate->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryMMOptionInstrCommRate>\n");

	return m_pApi->ReqQryMMOptionInstrCommRate(pQryMMOptionInstrCommRate, nRequestID);
};


int CTraderApi::ReqQryInstrumentOrderCommRate(CThostFtdcQryInstrumentOrderCommRateField* pQryInstrumentOrderCommRate, int nRequestID)
{
	XLOG_INFO("<ReqQryInstrumentOrderCommRate>\n");
	if (pQryInstrumentOrderCommRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryInstrumentOrderCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInstrumentOrderCommRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryInstrumentOrderCommRate->reserve1);
		XLOG_INFO("InstrumentID [{}]", pQryInstrumentOrderCommRate->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInstrumentOrderCommRate>\n");

	return m_pApi->ReqQryInstrumentOrderCommRate(pQryInstrumentOrderCommRate, nRequestID);
};


int CTraderApi::ReqQrySecAgentTradingAccount(CThostFtdcQryTradingAccountField* pQryTradingAccount, int nRequestID)
{
	XLOG_INFO("<ReqQrySecAgentTradingAccount>\n");
	if (pQryTradingAccount)
	{
		XLOG_INFO("BrokerID [{}]", pQryTradingAccount->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryTradingAccount->InvestorID);
		XLOG_INFO("CurrencyID [{}]", pQryTradingAccount->CurrencyID);
		XLOG_INFO("AccountID [{}]", pQryTradingAccount->AccountID);
		XLOG_INFO("BizType [%c]", pQryTradingAccount->BizType);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySecAgentTradingAccount>\n");

	return m_pApi->ReqQrySecAgentTradingAccount(pQryTradingAccount, nRequestID);
};


int CTraderApi::ReqQrySecAgentCheckMode(CThostFtdcQrySecAgentCheckModeField* pQrySecAgentCheckMode, int nRequestID)
{
	XLOG_INFO("<ReqQrySecAgentCheckMode>\n");
	if (pQrySecAgentCheckMode)
	{
		XLOG_INFO("BrokerID [{}]", pQrySecAgentCheckMode->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQrySecAgentCheckMode->InvestorID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySecAgentCheckMode>\n");

	return m_pApi->ReqQrySecAgentCheckMode(pQrySecAgentCheckMode, nRequestID);
};


int CTraderApi::ReqQrySecAgentTradeInfo(CThostFtdcQrySecAgentTradeInfoField* pQrySecAgentTradeInfo, int nRequestID)
{
	XLOG_INFO("<ReqQrySecAgentTradeInfo>\n");
	if (pQrySecAgentTradeInfo)
	{
		XLOG_INFO("BrokerID [{}]", pQrySecAgentTradeInfo->BrokerID);
		XLOG_INFO("BrokerSecAgentID [{}]", pQrySecAgentTradeInfo->BrokerSecAgentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQrySecAgentTradeInfo>\n");

	return m_pApi->ReqQrySecAgentTradeInfo(pQrySecAgentTradeInfo, nRequestID);
};


int CTraderApi::ReqQryOptionInstrTradeCost(CThostFtdcQryOptionInstrTradeCostField* pQryOptionInstrTradeCost, int nRequestID)
{
	XLOG_INFO("<ReqQryOptionInstrTradeCost>\n");
	if (pQryOptionInstrTradeCost)
	{
		XLOG_INFO("BrokerID [{}]", pQryOptionInstrTradeCost->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryOptionInstrTradeCost->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryOptionInstrTradeCost->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryOptionInstrTradeCost->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryOptionInstrTradeCost->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryOptionInstrTradeCost->InstrumentID);
		XLOG_INFO("HedgeFlag [%c]", pQryOptionInstrTradeCost->HedgeFlag);
		XLOG_INFO("InputPrice [%.8lf]", pQryOptionInstrTradeCost->InputPrice);
		XLOG_INFO("UnderlyingPrice [%.8lf]", pQryOptionInstrTradeCost->UnderlyingPrice);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryOptionInstrTradeCost>\n");

	return m_pApi->ReqQryOptionInstrTradeCost(pQryOptionInstrTradeCost, nRequestID);
};


int CTraderApi::ReqQryOptionInstrCommRate(CThostFtdcQryOptionInstrCommRateField* pQryOptionInstrCommRate, int nRequestID)
{
	XLOG_INFO("<ReqQryOptionInstrCommRate>\n");
	if (pQryOptionInstrCommRate)
	{
		XLOG_INFO("BrokerID [{}]", pQryOptionInstrCommRate->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryOptionInstrCommRate->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryOptionInstrCommRate->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryOptionInstrCommRate->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryOptionInstrCommRate->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryOptionInstrCommRate->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryOptionInstrCommRate>\n");

	return m_pApi->ReqQryOptionInstrCommRate(pQryOptionInstrCommRate, nRequestID);
};


int CTraderApi::ReqQryExecOrder(CThostFtdcQryExecOrderField* pQryExecOrder, int nRequestID)
{
	XLOG_INFO("<ReqQryExecOrder>\n");
	if (pQryExecOrder)
	{
		XLOG_INFO("BrokerID [{}]", pQryExecOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryExecOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryExecOrder->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryExecOrder->ExchangeID);
		XLOG_INFO("ExecOrderSysID [{}]", pQryExecOrder->ExecOrderSysID);
		XLOG_INFO("InsertTimeStart [{}]", pQryExecOrder->InsertTimeStart);
		XLOG_INFO("InsertTimeEnd [{}]", pQryExecOrder->InsertTimeEnd);
		XLOG_INFO("InstrumentID [{}]", pQryExecOrder->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryExecOrder>\n");

	return m_pApi->ReqQryExecOrder(pQryExecOrder, nRequestID);
};


int CTraderApi::ReqQryForQuote(CThostFtdcQryForQuoteField* pQryForQuote, int nRequestID)
{
	XLOG_INFO("<ReqQryForQuote>\n");
	if (pQryForQuote)
	{
		XLOG_INFO("BrokerID [{}]", pQryForQuote->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryForQuote->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryForQuote->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryForQuote->ExchangeID);
		XLOG_INFO("InsertTimeStart [{}]", pQryForQuote->InsertTimeStart);
		XLOG_INFO("InsertTimeEnd [{}]", pQryForQuote->InsertTimeEnd);
		XLOG_INFO("InvestUnitID [{}]", pQryForQuote->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryForQuote->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryForQuote>\n");

	return m_pApi->ReqQryForQuote(pQryForQuote, nRequestID);
};


int CTraderApi::ReqQryQuote(CThostFtdcQryQuoteField* pQryQuote, int nRequestID)
{
	XLOG_INFO("<ReqQryQuote>\n");
	if (pQryQuote)
	{
		XLOG_INFO("BrokerID [{}]", pQryQuote->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryQuote->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryQuote->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryQuote->ExchangeID);
		XLOG_INFO("QuoteSysID [{}]", pQryQuote->QuoteSysID);
		XLOG_INFO("InsertTimeStart [{}]", pQryQuote->InsertTimeStart);
		XLOG_INFO("InsertTimeEnd [{}]", pQryQuote->InsertTimeEnd);
		XLOG_INFO("InvestUnitID [{}]", pQryQuote->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryQuote->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryQuote>\n");

	return m_pApi->ReqQryQuote(pQryQuote, nRequestID);
};


int CTraderApi::ReqQryOptionSelfClose(CThostFtdcQryOptionSelfCloseField* pQryOptionSelfClose, int nRequestID)
{
	XLOG_INFO("<ReqQryOptionSelfClose>\n");
	if (pQryOptionSelfClose)
	{
		XLOG_INFO("BrokerID [{}]", pQryOptionSelfClose->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryOptionSelfClose->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryOptionSelfClose->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryOptionSelfClose->ExchangeID);
		XLOG_INFO("OptionSelfCloseSysID [{}]", pQryOptionSelfClose->OptionSelfCloseSysID);
		XLOG_INFO("InsertTimeStart [{}]", pQryOptionSelfClose->InsertTimeStart);
		XLOG_INFO("InsertTimeEnd [{}]", pQryOptionSelfClose->InsertTimeEnd);
		XLOG_INFO("InstrumentID [{}]", pQryOptionSelfClose->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryOptionSelfClose>\n");

	return m_pApi->ReqQryOptionSelfClose(pQryOptionSelfClose, nRequestID);
};


int CTraderApi::ReqQryInvestUnit(CThostFtdcQryInvestUnitField* pQryInvestUnit, int nRequestID)
{
	XLOG_INFO("<ReqQryInvestUnit>\n");
	if (pQryInvestUnit)
	{
		XLOG_INFO("BrokerID [{}]", pQryInvestUnit->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryInvestUnit->InvestorID);
		XLOG_INFO("InvestUnitID [{}]", pQryInvestUnit->InvestUnitID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryInvestUnit>\n");

	return m_pApi->ReqQryInvestUnit(pQryInvestUnit, nRequestID);
};


int CTraderApi::ReqQryCombInstrumentGuard(CThostFtdcQryCombInstrumentGuardField* pQryCombInstrumentGuard, int nRequestID)
{
	XLOG_INFO("<ReqQryCombInstrumentGuard>\n");
	if (pQryCombInstrumentGuard)
	{
		XLOG_INFO("BrokerID [{}]", pQryCombInstrumentGuard->BrokerID);
		XLOG_INFO("reserve1 [{}]", pQryCombInstrumentGuard->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryCombInstrumentGuard->ExchangeID);
		XLOG_INFO("InstrumentID [{}]", pQryCombInstrumentGuard->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryCombInstrumentGuard>\n");

	return m_pApi->ReqQryCombInstrumentGuard(pQryCombInstrumentGuard, nRequestID);
};


int CTraderApi::ReqQryCombAction(CThostFtdcQryCombActionField* pQryCombAction, int nRequestID)
{
	XLOG_INFO("<ReqQryCombAction>\n");
	if (pQryCombAction)
	{
		XLOG_INFO("BrokerID [{}]", pQryCombAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryCombAction->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryCombAction->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryCombAction->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryCombAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryCombAction->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryCombAction>\n");

	return m_pApi->ReqQryCombAction(pQryCombAction, nRequestID);
};


int CTraderApi::ReqQryTransferSerial(CThostFtdcQryTransferSerialField* pQryTransferSerial, int nRequestID)
{
	XLOG_INFO("<ReqQryTransferSerial>\n");
	if (pQryTransferSerial)
	{
		XLOG_INFO("BrokerID [{}]", pQryTransferSerial->BrokerID);
		XLOG_INFO("AccountID [{}]", pQryTransferSerial->AccountID);
		XLOG_INFO("BankID [{}]", pQryTransferSerial->BankID);
		XLOG_INFO("CurrencyID [{}]", pQryTransferSerial->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTransferSerial>\n");

	return m_pApi->ReqQryTransferSerial(pQryTransferSerial, nRequestID);
};


int CTraderApi::ReqQryAccountregister(CThostFtdcQryAccountregisterField* pQryAccountregister, int nRequestID)
{
	XLOG_INFO("<ReqQryAccountregister>\n");
	if (pQryAccountregister)
	{
		XLOG_INFO("BrokerID [{}]", pQryAccountregister->BrokerID);
		XLOG_INFO("AccountID [{}]", pQryAccountregister->AccountID);
		XLOG_INFO("BankID [{}]", pQryAccountregister->BankID);
		XLOG_INFO("BankBranchID [{}]", pQryAccountregister->BankBranchID);
		XLOG_INFO("CurrencyID [{}]", pQryAccountregister->CurrencyID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryAccountregister>\n");

	return m_pApi->ReqQryAccountregister(pQryAccountregister, nRequestID);
};


int CTraderApi::ReqQryContractBank(CThostFtdcQryContractBankField* pQryContractBank, int nRequestID)
{
	XLOG_INFO("<ReqQryContractBank>\n");
	if (pQryContractBank)
	{
		XLOG_INFO("BrokerID [{}]", pQryContractBank->BrokerID);
		XLOG_INFO("BankID [{}]", pQryContractBank->BankID);
		XLOG_INFO("BankBrchID [{}]", pQryContractBank->BankBrchID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryContractBank>\n");

	return m_pApi->ReqQryContractBank(pQryContractBank, nRequestID);
};


int CTraderApi::ReqQryParkedOrder(CThostFtdcQryParkedOrderField* pQryParkedOrder, int nRequestID)
{
	XLOG_INFO("<ReqQryParkedOrder>\n");
	if (pQryParkedOrder)
	{
		XLOG_INFO("BrokerID [{}]", pQryParkedOrder->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryParkedOrder->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryParkedOrder->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryParkedOrder->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryParkedOrder->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryParkedOrder->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryParkedOrder>\n");

	return m_pApi->ReqQryParkedOrder(pQryParkedOrder, nRequestID);
};


int CTraderApi::ReqQryParkedOrderAction(CThostFtdcQryParkedOrderActionField* pQryParkedOrderAction, int nRequestID)
{
	XLOG_INFO("<ReqQryParkedOrderAction>\n");
	if (pQryParkedOrderAction)
	{
		XLOG_INFO("BrokerID [{}]", pQryParkedOrderAction->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryParkedOrderAction->InvestorID);
		XLOG_INFO("reserve1 [{}]", pQryParkedOrderAction->reserve1);
		XLOG_INFO("ExchangeID [{}]", pQryParkedOrderAction->ExchangeID);
		XLOG_INFO("InvestUnitID [{}]", pQryParkedOrderAction->InvestUnitID);
		XLOG_INFO("InstrumentID [{}]", pQryParkedOrderAction->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryParkedOrderAction>\n");

	return m_pApi->ReqQryParkedOrderAction(pQryParkedOrderAction, nRequestID);
};


int CTraderApi::ReqQryTradingNotice(CThostFtdcQryTradingNoticeField* pQryTradingNotice, int nRequestID)
{
	XLOG_INFO("<ReqQryTradingNotice>\n");
	if (pQryTradingNotice)
	{
		XLOG_INFO("BrokerID [{}]", pQryTradingNotice->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryTradingNotice->InvestorID);
		XLOG_INFO("InvestUnitID [{}]", pQryTradingNotice->InvestUnitID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryTradingNotice>\n");

	return m_pApi->ReqQryTradingNotice(pQryTradingNotice, nRequestID);
};


int CTraderApi::ReqQryBrokerTradingParams(CThostFtdcQryBrokerTradingParamsField* pQryBrokerTradingParams, int nRequestID)
{
	XLOG_INFO("<ReqQryBrokerTradingParams>\n");
	if (pQryBrokerTradingParams)
	{
		XLOG_INFO("BrokerID [{}]", pQryBrokerTradingParams->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryBrokerTradingParams->InvestorID);
		XLOG_INFO("CurrencyID [{}]", pQryBrokerTradingParams->CurrencyID);
		XLOG_INFO("AccountID [{}]", pQryBrokerTradingParams->AccountID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryBrokerTradingParams>\n");

	return m_pApi->ReqQryBrokerTradingParams(pQryBrokerTradingParams, nRequestID);
};


int CTraderApi::ReqQryBrokerTradingAlgos(CThostFtdcQryBrokerTradingAlgosField* pQryBrokerTradingAlgos, int nRequestID)
{
	XLOG_INFO("<ReqQryBrokerTradingAlgos>\n");
	if (pQryBrokerTradingAlgos)
	{
		XLOG_INFO("BrokerID [{}]", pQryBrokerTradingAlgos->BrokerID);
		XLOG_INFO("ExchangeID [{}]", pQryBrokerTradingAlgos->ExchangeID);
		XLOG_INFO("reserve1 [{}]", pQryBrokerTradingAlgos->reserve1);
		XLOG_INFO("InstrumentID [{}]", pQryBrokerTradingAlgos->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryBrokerTradingAlgos>\n");

	return m_pApi->ReqQryBrokerTradingAlgos(pQryBrokerTradingAlgos, nRequestID);
};


int CTraderApi::ReqQueryCFMMCTradingAccountToken(CThostFtdcQueryCFMMCTradingAccountTokenField* pQueryCFMMCTradingAccountToken, int nRequestID)
{
	XLOG_INFO("<ReqQueryCFMMCTradingAccountToken>\n");
	if (pQueryCFMMCTradingAccountToken)
	{
		XLOG_INFO("BrokerID [{}]", pQueryCFMMCTradingAccountToken->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQueryCFMMCTradingAccountToken->InvestorID);
		XLOG_INFO("InvestUnitID [{}]", pQueryCFMMCTradingAccountToken->InvestUnitID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQueryCFMMCTradingAccountToken>\n");

	return m_pApi->ReqQueryCFMMCTradingAccountToken(pQueryCFMMCTradingAccountToken, nRequestID);
};


int CTraderApi::ReqFromBankToFutureByFuture(CThostFtdcReqTransferField* pReqTransfer, int nRequestID)
{
	XLOG_INFO("<ReqFromBankToFutureByFuture>\n");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}]", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}]", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}]", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}]", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}]", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}]", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}]", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}]", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}]", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}]", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}]", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}]", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}]", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}]", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}]", pReqTransfer->Password);
		XLOG_INFO("UserID [{}]", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}]", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}]", pReqTransfer->Message);
		XLOG_INFO("Digest [{}]", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}]", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}]", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}]", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}]", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}]", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}]", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}]", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}]", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}]", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}]", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}]", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c]", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c]", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c]", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c]", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c]", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c]", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c]", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c]", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c]", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c]", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf]", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf]", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf]", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf]", pReqTransfer->BrokerFee);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqFromBankToFutureByFuture>\n");

	return m_pApi->ReqFromBankToFutureByFuture(pReqTransfer, nRequestID);
};


int CTraderApi::ReqFromFutureToBankByFuture(CThostFtdcReqTransferField* pReqTransfer, int nRequestID)
{
	XLOG_INFO("<ReqFromFutureToBankByFuture>\n");
	if (pReqTransfer)
	{
		XLOG_INFO("TradeCode [{}]", pReqTransfer->TradeCode);
		XLOG_INFO("BankID [{}]", pReqTransfer->BankID);
		XLOG_INFO("BankBranchID [{}]", pReqTransfer->BankBranchID);
		XLOG_INFO("BrokerID [{}]", pReqTransfer->BrokerID);
		XLOG_INFO("BrokerBranchID [{}]", pReqTransfer->BrokerBranchID);
		XLOG_INFO("TradeDate [{}]", pReqTransfer->TradeDate);
		XLOG_INFO("TradeTime [{}]", pReqTransfer->TradeTime);
		XLOG_INFO("BankSerial [{}]", pReqTransfer->BankSerial);
		XLOG_INFO("TradingDay [{}]", pReqTransfer->TradingDay);
		XLOG_INFO("CustomerName [{}]", pReqTransfer->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}]", pReqTransfer->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}]", pReqTransfer->BankAccount);
		XLOG_INFO("BankPassWord [{}]", pReqTransfer->BankPassWord);
		XLOG_INFO("AccountID [{}]", pReqTransfer->AccountID);
		XLOG_INFO("Password [{}]", pReqTransfer->Password);
		XLOG_INFO("UserID [{}]", pReqTransfer->UserID);
		XLOG_INFO("CurrencyID [{}]", pReqTransfer->CurrencyID);
		XLOG_INFO("Message [{}]", pReqTransfer->Message);
		XLOG_INFO("Digest [{}]", pReqTransfer->Digest);
		XLOG_INFO("DeviceID [{}]", pReqTransfer->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}]", pReqTransfer->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}]", pReqTransfer->BankSecuAcc);
		XLOG_INFO("OperNo [{}]", pReqTransfer->OperNo);
		XLOG_INFO("LongCustomerName [{}]", pReqTransfer->LongCustomerName);
		XLOG_INFO("PlateSerial [{}]", pReqTransfer->PlateSerial);
		XLOG_INFO("SessionID [{}]", pReqTransfer->SessionID);
		XLOG_INFO("InstallID [{}]", pReqTransfer->InstallID);
		XLOG_INFO("FutureSerial [{}]", pReqTransfer->FutureSerial);
		XLOG_INFO("RequestID [{}]", pReqTransfer->RequestID);
		XLOG_INFO("TID [{}]", pReqTransfer->TID);
		XLOG_INFO("LastFragment [%c]", pReqTransfer->LastFragment);
		XLOG_INFO("IdCardType [%c]", pReqTransfer->IdCardType);
		XLOG_INFO("CustType [%c]", pReqTransfer->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c]", pReqTransfer->VerifyCertNoFlag);
		XLOG_INFO("FeePayFlag [%c]", pReqTransfer->FeePayFlag);
		XLOG_INFO("BankAccType [%c]", pReqTransfer->BankAccType);
		XLOG_INFO("BankSecuAccType [%c]", pReqTransfer->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c]", pReqTransfer->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c]", pReqTransfer->SecuPwdFlag);
		XLOG_INFO("TransferStatus [%c]", pReqTransfer->TransferStatus);
		XLOG_INFO("TradeAmount [%.8lf]", pReqTransfer->TradeAmount);
		XLOG_INFO("FutureFetchAmount [%.8lf]", pReqTransfer->FutureFetchAmount);
		XLOG_INFO("CustFee [%.8lf]", pReqTransfer->CustFee);
		XLOG_INFO("BrokerFee [%.8lf]", pReqTransfer->BrokerFee);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqFromFutureToBankByFuture>\n");

	return m_pApi->ReqFromFutureToBankByFuture(pReqTransfer, nRequestID);
};


int CTraderApi::ReqQueryBankAccountMoneyByFuture(CThostFtdcReqQueryAccountField* pReqQueryAccount, int nRequestID)
{
	XLOG_INFO("<ReqQueryBankAccountMoneyByFuture>\n");
	if (pReqQueryAccount)
	{
		XLOG_INFO("TradeCode [{}]", pReqQueryAccount->TradeCode);
		XLOG_INFO("BankID [{}]", pReqQueryAccount->BankID);
		XLOG_INFO("BankBranchID [{}]", pReqQueryAccount->BankBranchID);
		XLOG_INFO("BrokerID [{}]", pReqQueryAccount->BrokerID);
		XLOG_INFO("BrokerBranchID [{}]", pReqQueryAccount->BrokerBranchID);
		XLOG_INFO("TradeDate [{}]", pReqQueryAccount->TradeDate);
		XLOG_INFO("TradeTime [{}]", pReqQueryAccount->TradeTime);
		XLOG_INFO("BankSerial [{}]", pReqQueryAccount->BankSerial);
		XLOG_INFO("TradingDay [{}]", pReqQueryAccount->TradingDay);
		XLOG_INFO("CustomerName [{}]", pReqQueryAccount->CustomerName);
		XLOG_INFO("IdentifiedCardNo [{}]", pReqQueryAccount->IdentifiedCardNo);
		XLOG_INFO("BankAccount [{}]", pReqQueryAccount->BankAccount);
		XLOG_INFO("BankPassWord [{}]", pReqQueryAccount->BankPassWord);
		XLOG_INFO("AccountID [{}]", pReqQueryAccount->AccountID);
		XLOG_INFO("Password [{}]", pReqQueryAccount->Password);
		XLOG_INFO("UserID [{}]", pReqQueryAccount->UserID);
		XLOG_INFO("CurrencyID [{}]", pReqQueryAccount->CurrencyID);
		XLOG_INFO("Digest [{}]", pReqQueryAccount->Digest);
		XLOG_INFO("DeviceID [{}]", pReqQueryAccount->DeviceID);
		XLOG_INFO("BrokerIDByBank [{}]", pReqQueryAccount->BrokerIDByBank);
		XLOG_INFO("BankSecuAcc [{}]", pReqQueryAccount->BankSecuAcc);
		XLOG_INFO("OperNo [{}]", pReqQueryAccount->OperNo);
		XLOG_INFO("LongCustomerName [{}]", pReqQueryAccount->LongCustomerName);
		XLOG_INFO("PlateSerial [{}]", pReqQueryAccount->PlateSerial);
		XLOG_INFO("SessionID [{}]", pReqQueryAccount->SessionID);
		XLOG_INFO("FutureSerial [{}]", pReqQueryAccount->FutureSerial);
		XLOG_INFO("InstallID [{}]", pReqQueryAccount->InstallID);
		XLOG_INFO("RequestID [{}]", pReqQueryAccount->RequestID);
		XLOG_INFO("TID [{}]", pReqQueryAccount->TID);
		XLOG_INFO("LastFragment [%c]", pReqQueryAccount->LastFragment);
		XLOG_INFO("IdCardType [%c]", pReqQueryAccount->IdCardType);
		XLOG_INFO("CustType [%c]", pReqQueryAccount->CustType);
		XLOG_INFO("VerifyCertNoFlag [%c]", pReqQueryAccount->VerifyCertNoFlag);
		XLOG_INFO("BankAccType [%c]", pReqQueryAccount->BankAccType);
		XLOG_INFO("BankSecuAccType [%c]", pReqQueryAccount->BankSecuAccType);
		XLOG_INFO("BankPwdFlag [%c]", pReqQueryAccount->BankPwdFlag);
		XLOG_INFO("SecuPwdFlag [%c]", pReqQueryAccount->SecuPwdFlag);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQueryBankAccountMoneyByFuture>\n");

	return m_pApi->ReqQueryBankAccountMoneyByFuture(pReqQueryAccount, nRequestID);
};


int CTraderApi::ReqQryClassifiedInstrument(CThostFtdcQryClassifiedInstrumentField* pQryClassifiedInstrument, int nRequestID)
{
	XLOG_INFO("<ReqQryClassifiedInstrument>\n");
	if (pQryClassifiedInstrument)
	{
		XLOG_INFO("InstrumentID [{}]", pQryClassifiedInstrument->InstrumentID);
		XLOG_INFO("ExchangeID [{}]", pQryClassifiedInstrument->ExchangeID);
		XLOG_INFO("ExchangeInstID [{}]", pQryClassifiedInstrument->ExchangeInstID);
		XLOG_INFO("ProductID [{}]", pQryClassifiedInstrument->ProductID);
		XLOG_INFO("TradingType [%c]", pQryClassifiedInstrument->TradingType);
		XLOG_INFO("ClassType [%c]", pQryClassifiedInstrument->ClassType);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryClassifiedInstrument>\n");

	return m_pApi->ReqQryClassifiedInstrument(pQryClassifiedInstrument, nRequestID);
};


int CTraderApi::ReqQryCombPromotionParam(CThostFtdcQryCombPromotionParamField* pQryCombPromotionParam, int nRequestID)
{
	XLOG_INFO("<ReqQryCombPromotionParam>\n");
	if (pQryCombPromotionParam)
	{
		XLOG_INFO("ExchangeID [{}]", pQryCombPromotionParam->ExchangeID);
		XLOG_INFO("InstrumentID [{}]", pQryCombPromotionParam->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryCombPromotionParam>\n");

	return m_pApi->ReqQryCombPromotionParam(pQryCombPromotionParam, nRequestID);
};


int CTraderApi::ReqQryRiskSettleInvstPosition(CThostFtdcQryRiskSettleInvstPositionField* pQryRiskSettleInvstPosition, int nRequestID)
{
	XLOG_INFO("<ReqQryRiskSettleInvstPosition>\n");
	if (pQryRiskSettleInvstPosition)
	{
		XLOG_INFO("BrokerID [{}]", pQryRiskSettleInvstPosition->BrokerID);
		XLOG_INFO("InvestorID [{}]", pQryRiskSettleInvstPosition->InvestorID);
		XLOG_INFO("InstrumentID [{}]", pQryRiskSettleInvstPosition->InstrumentID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryRiskSettleInvstPosition>\n");

	return m_pApi->ReqQryRiskSettleInvstPosition(pQryRiskSettleInvstPosition, nRequestID);
};


int CTraderApi::ReqQryRiskSettleProductStatus(CThostFtdcQryRiskSettleProductStatusField* pQryRiskSettleProductStatus, int nRequestID)
{
	XLOG_INFO("<ReqQryRiskSettleProductStatus>\n");
	if (pQryRiskSettleProductStatus)
	{
		XLOG_INFO("ProductID [{}]", pQryRiskSettleProductStatus->ProductID);
	}
	XLOG_INFO("nRequestID [{}]", nRequestID);
	XLOG_INFO("</ReqQryRiskSettleProductStatus>\n");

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