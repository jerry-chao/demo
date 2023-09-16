#include <thread>
#include <cstring>
#include "traderSpi.h"
#include "define.h"

void CTraderSpi::ReqAuthenticate()
{
    strcpy(g_chAuthCode, getConfig("config", "AuthCode").c_str());
    strcpy(g_chAppID, getConfig("config", "AppID").c_str());

    CThostFtdcReqAuthenticateField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.UserID, g_chUserID);
    strcpy(a.AuthCode, g_chAuthCode);
    strcpy(a.AppID, g_chAppID);
    int b = m_pUserApi->ReqAuthenticate(&a, nRequestID++);
    XLOG_INFO("ReqAuthenticate = [{}]", b);
    XLOG_INFO("</ReqAuthenticate>\n");
}

void CTraderSpi::ReqUserLogin()
{
    CThostFtdcReqUserLoginField reqUserLogin = { 0 };
    strcpy(reqUserLogin.BrokerID, g_chBrokerID);
    strcpy(reqUserLogin.UserID, g_chUserID);
    strcpy(reqUserLogin.Password, g_chPassword);
    strcpy(reqUserLogin.LoginRemark, "test");
    m_pUserApi->ReqUserLogin(&reqUserLogin, nRequestID++);
}

void CTraderSpi::ReqUserLogout()
{
    CThostFtdcUserLogoutField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.UserID, g_chUserID);
    m_pUserApi->ReqUserLogout(&a, nRequestID++);
}

void CTraderSpi::ReqSettlementInfoConfirm()
{
    CThostFtdcSettlementInfoConfirmField Confirm = { 0 };
    strcpy(Confirm.BrokerID, g_chBrokerID);
    strcpy(Confirm.InvestorID, g_chInvestorID);
    int b = m_pUserApi->ReqSettlementInfoConfirm(&Confirm, nRequestID++);
    XLOG_INFO((b == 0) ? "ReqSettlementInfoConfirm success, sequence=[{}]" : "ReqSettlementInfoConfirm failed, sequence=[{}]", b);
    XLOG_INFO("</ReqSettlementInfoConfirm>\n");
}

void CTraderSpi::ReqOrderInsert_Ordinary(TThostFtdcDirectionType direction, char combOffsetFlag, int price, int reqID)
{
    CThostFtdcInputOrderField ord = { 0 };
    ord.RequestID = reqID;
    strcpy(ord.BrokerID, g_chBrokerID);
    strcpy(ord.InvestorID, g_chInvestorID);
    strcpy(ord.InstrumentID, g_chInstrumentID);
    strcpy(ord.UserID, g_chUserID);
    OrderRef_num++;
    std::string order_ref = std::to_string(OrderRef_num);
    strcpy(ord.OrderRef, order_ref.c_str());		
    ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;
    ord.CombOffsetFlag[0] = combOffsetFlag;
    ord.Direction = direction;
    ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;
    ord.LimitPrice = price;
    ord.VolumeTotalOriginal = 1;
    ord.TimeCondition = THOST_FTDC_TC_GFD;
    ord.VolumeCondition = THOST_FTDC_VC_AV;
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_LackDeposit;
    ord.IsAutoSuspend = 0;
    strcpy(ord.ExchangeID, g_chExchangeID);
    int a = m_pUserApi->ReqOrderInsert(&ord, reqID);
    XLOG_INFO((a == 0) ? "ReqOrderInsert_Ordinary......success, sequence=[{}]" : "ReqOrderInsert_Ordinary......fail, sequence=[{}]", a);
    XLOG_INFO("</ReqOrderInsert>\n");
}

void CTraderSpi::ReqOrderAction_Ordinary()
{
    CThostFtdcInputOrderActionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    a.OrderActionRef = 1;
    strcpy(a.ExchangeID, g_chExchangeID);
    strcpy(a.OrderSysID, g_chOrderSysID);
    a.ActionFlag = THOST_FTDC_AF_Delete;
    strcpy(a.UserID, g_chUserID);
    int ab = m_pUserApi->ReqOrderAction(&a, nRequestID++);
    XLOG_INFO((ab == 0) ? "ReqOrderAction_Ordinary......success, sequence=[{}]" : "ReqOrderAction_Ordinary......fail, sequence=[{}]", ab);
}
	
void CTraderSpi::ReqQryTradingAccount()
{
    CThostFtdcQryTradingAccountField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.CurrencyID, "CNY");
    int ab = m_pUserApi->ReqQryTradingAccount(&a, nRequestID++);
    XLOG_INFO((ab == 0) ? "ReqQryTradingAccount......success \n" : "ReqQryTradingAccount......fail, sequence =[{}]", ab);
}

void CTraderSpi::ReqQryInvestorPosition()
{
    CThostFtdcQryInvestorPositionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPosition(&a, nRequestID++);
    XLOG_INFO((b == 0) ? "ReqQryInvestorPosition......success \n" : "ReqQryInvestorPosition......fail, sequence =[{}]", b);
}

void CTraderSpi::ReqQryInvestorPositionDetail()
{
    CThostFtdcQryInvestorPositionDetailField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPositionDetail(&a, nRequestID++);
    XLOG_INFO((b == 0) ? "ReqQryInvestorPositionDetail......success\n" : "ReqQryInvestorPositionDetail......fail, sequence=[{}]", b);
}

void CTraderSpi::ReqQrySettlementInfo()
{
    CThostFtdcQrySettlementInfoField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    string Traday;
    cin >> Traday;
    strcpy(a.TradingDay, Traday.c_str());
    int b = m_pUserApi->ReqQrySettlementInfo(&a, nRequestID++);
    XLOG_INFO((b == 0) ? "ReqQrySettlementInfo......success\n" : "ReqQrySettlementInfo......fail, sequence=[{}]", b);
}