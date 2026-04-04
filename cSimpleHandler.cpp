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
    int b = m_pUserApi->ReqAuthenticate(&a, nRequestID);
    XLOG_INFO("nRequestID [{}], ReqAuthenticate = [{}] </ReqAuthenticate>", nRequestID, b);
    nRequestID++;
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
    XLOG_INFO("ReqSettlementInfoConfirm, sequence=[{}], g_chBrokerID=[{}], g_chInvestorID=[{}]", b, g_chBrokerID, g_chInvestorID);
}

int CTraderSpi::ReqOrderInsert(std::string strategyId, TThostFtdcDirectionType direction, bool backup, double price, int volume, int reqID)
{
    char combOffsetFlag;
    // open
    if (isOpen == true && direction == THOST_FTDC_D_Buy)
    {
        combOffsetFlag = THOST_FTDC_OF_Open;
    }
    else if (isOpen == true && direction == THOST_FTDC_D_Sell && backup == false)
    {
        combOffsetFlag = THOST_FTDC_OF_CloseToday;
    }
    else if (isOpen == true && direction == THOST_FTDC_D_Sell && backup == true)
    {
        combOffsetFlag = THOST_FTDC_OF_Close;
    }
    // close
    else if (isOpen == false && direction == THOST_FTDC_D_Buy && backup == false)
    {
        combOffsetFlag = THOST_FTDC_OF_Close;
    }
    else if (isOpen == false && direction == THOST_FTDC_D_Buy && backup == true)
    {
        combOffsetFlag = THOST_FTDC_OF_CloseToday;
    }
    else if (isOpen == false && direction == THOST_FTDC_D_Sell)
    {
        combOffsetFlag = THOST_FTDC_OF_Open;
    }
    else
    {
        XLOG_INFO("ReqOrderInsert, direction error");
    }
    XLOG_INFO("ReqOrderInsert, isOpen=[{}], strategyId=[{}], direction=[{}], combOffsetFlag=[{}], price=[{:.8f}], volume=[{}]", isOpen, strategyId, direction, combOffsetFlag, price, volume);
    return this->ReqOrderInsert_Ordinary(strategyId, direction, combOffsetFlag, price, volume, reqID);
}

int CTraderSpi::ReqOrderInsert(std::string strategyId, TThostFtdcDirectionType direction, bool backup, double price, int volume, int reqID, std::string exchangeID, std::string instrumentID)
{
    char combOffsetFlag;
    // open
    if (isOpen == true && direction == THOST_FTDC_D_Buy)
    {
        combOffsetFlag = THOST_FTDC_OF_Open;
    }
    else if (isOpen == true && direction == THOST_FTDC_D_Sell && backup == false)
    {
        combOffsetFlag = THOST_FTDC_OF_CloseToday;
    }
    else if (isOpen == true && direction == THOST_FTDC_D_Sell && backup == true)
    {
        combOffsetFlag = THOST_FTDC_OF_Close;
    }      
    // close
    else if (isOpen == false && direction == THOST_FTDC_D_Buy && backup == false)
    {
        combOffsetFlag = THOST_FTDC_OF_Close;
    }
    else if (isOpen == false && direction == THOST_FTDC_D_Buy && backup == true)
    {
        combOffsetFlag = THOST_FTDC_OF_CloseToday;
    }
    else if (isOpen == false && direction == THOST_FTDC_D_Sell)
    {
        combOffsetFlag = THOST_FTDC_OF_Open;
    } 
    else
    {
        XLOG_INFO("ReqOrderInsert, direction error");
    }
    XLOG_INFO("ReqOrderInsert, isOpen=[{}], strategyId=[{}], direction=[{}], combOffsetFlag=[{}], price=[{:.8f}], volume=[{}], exchangeID=[{}], instrumentID=[{}]", isOpen, strategyId, direction, combOffsetFlag, price, volume, exchangeID, instrumentID);
    return this->ReqOrderInsert_Ordinary(strategyId, direction, combOffsetFlag, price, volume, reqID, exchangeID, instrumentID);
}

int CTraderSpi::ReqOrderInsert_Ordinary(std::string strategyId, TThostFtdcDirectionType direction, char combOffsetFlag, double price, int volume, int reqID)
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
    ord.VolumeTotalOriginal = volume;
    ord.TimeCondition = THOST_FTDC_TC_GFD;
    ord.VolumeCondition = THOST_FTDC_VC_AV;
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    ord.IsAutoSuspend = 0;
    strcpy(ord.ExchangeID, g_chExchangeID);
    int a = m_pUserApi->ReqOrderInsert(&ord, reqID);
    XLOG_INFO("OrderInsert,strategyId=[{}], sequence=[{}],nRequestID=[{}], price=[{:.8f}], volume=[{}], direction=[{}],combOffsetFlag=[{}], orderRef=[{}]", strategyId, a, reqID, price, volume, direction, combOffsetFlag, order_ref);
    return OrderRef_num;
}

int CTraderSpi::ReqOrderInsert_Ordinary(std::string strategyId, TThostFtdcDirectionType direction, char combOffsetFlag, double price, int volume, int reqID, std::string exchangeID, std::string instrumentID)
{
    CThostFtdcInputOrderField ord = { 0 };
    ord.RequestID = reqID;
    strcpy(ord.BrokerID, g_chBrokerID);
    strcpy(ord.InvestorID, g_chInvestorID);
    strcpy(ord.InstrumentID, instrumentID.c_str());
    strcpy(ord.UserID, g_chUserID);
    OrderRef_num++;
    std::string order_ref = std::to_string(OrderRef_num);
    strcpy(ord.OrderRef, order_ref.c_str());		
    ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;
    ord.CombOffsetFlag[0] = combOffsetFlag;
    ord.Direction = direction;
    ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;
    ord.LimitPrice = price;
    ord.VolumeTotalOriginal = volume;
    ord.TimeCondition = THOST_FTDC_TC_GFD;
    ord.VolumeCondition = THOST_FTDC_VC_AV;
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_NotForceClose;
    ord.IsAutoSuspend = 0;
    strcpy(ord.ExchangeID, exchangeID.c_str());
    int a = m_pUserApi->ReqOrderInsert(&ord, reqID);
    XLOG_INFO("OrderInsert,strategyId=[{}], sequence=[{}],nRequestID=[{}], price=[{:.8f}], volume=[{}], direction=[{}],combOffsetFlag=[{}], orderRef=[{}], exchangeID=[{}], instrumentID=[{}]", strategyId, a, reqID, price, volume, direction, combOffsetFlag, order_ref, exchangeID, instrumentID);
    return OrderRef_num;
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
    XLOG_INFO("ReqOrderAction, sequence=[{}], g_chOrderSysID=[{}]", ab, g_chOrderSysID);
}

void CTraderSpi::ReqOrderAction_ByOrderSysID(const char* orderSysID)
{
    CThostFtdcInputOrderActionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    a.OrderActionRef = 1;
    strcpy(a.ExchangeID, g_chExchangeID);
    strcpy(a.OrderSysID, orderSysID);
    a.ActionFlag = THOST_FTDC_AF_Delete;
    strcpy(a.UserID, g_chUserID);
    int ab = m_pUserApi->ReqOrderAction(&a, nRequestID++);
    XLOG_INFO("ReqOrderAction_ByOrderSysID, sequence=[{}], OrderSysID=[{}]", ab, orderSysID);
}
	
void CTraderSpi::ReqQryTradingAccount()
{
    CThostFtdcQryTradingAccountField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.CurrencyID, "CNY");
    int ab = m_pUserApi->ReqQryTradingAccount(&a, nRequestID++);
    XLOG_INFO("ReqQryTradingAccount, sequence =[{}], g_chInvestorID=[{}]", ab, g_chInvestorID);
}

void CTraderSpi::ReqQryInvestorPosition()
{
    CThostFtdcQryInvestorPositionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPosition(&a, nRequestID++);
    XLOG_INFO("ReqQryInvestorPosition, sequence =[{}], g_chInvestorID=[{}],g_chInstrumentID=[{}]", b, g_chInvestorID,g_chInstrumentID);
}

void CTraderSpi::ReqQryInvestorPositionDetail()
{
    CThostFtdcQryInvestorPositionDetailField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPositionDetail(&a, nRequestID++);
    XLOG_INFO("ReqQryInvestorPositionDetail, sequence=[{}],g_chInvestorID=[{}],g_chInstrumentID=[{}]", b, g_chInvestorID, g_chInstrumentID);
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
    XLOG_INFO("ReqQrySettlementInfo, sequence=[{}]", b);
}