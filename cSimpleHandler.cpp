#include <thread>
#include <cstring>
#include "traderSpi.h"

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
    LOG("\nReqAuthenticate = [%d]\n", b);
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
    LOG((b == 0) ? "ReqSettlementInfoConfirm success\n" : "ReqSettlementInfoConfirm failed, sequence=[%d]\n", b);
}

void CTraderSpi::ReqOrderInsert_Ordinary()
{
    string new_limitprice;
    LOG("请输入指定价格：\n");
    cin >> new_limitprice;

    CThostFtdcInputOrderField ord = { 0 };
    ord.RequestID = 1234;
    strcpy(ord.BrokerID, g_chBrokerID);
    strcpy(ord.InvestorID, g_chInvestorID);
    strcpy(ord.InstrumentID, g_chInstrumentID);
    strcpy(ord.UserID, g_chUserID);
    OrderRef_num++;
    std::string order_ref = std::to_string(OrderRef_num);
    strcpy(ord.OrderRef, order_ref.c_str());		
    ord.OrderPriceType = THOST_FTDC_OPT_LimitPrice;
    ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;
    
    int num1;
Direction:LOG("请选择买卖方向\t1.买\t2.卖\n");
    cin >> num1;
    if(num1==1){
        ord.Direction = THOST_FTDC_D_Buy;//买
    }
    else if (num1 == 2) {
        ord.Direction = THOST_FTDC_D_Sell;//卖
    }
    else {
        LOG("输入错误请重新输入\n");
        cin.get();
        goto Direction;
    }
    int num2;
CombOffsetFlag:LOG("请输入开平方向\t1.开仓\t2.平仓\t3.强平\t4.平今\t5.平昨\t6.强减\t7.本地强平\n");
    cin >> num2;
    if (num2 == 1) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Open;
    }
    else if (num2 == 2) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_Close;
    }
    else if (num2 == 3) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_ForceClose;
    }
    else if (num2 == 4) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseToday;
    }
    else if (num2 == 5) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_CloseYesterday;
    }
    else if (num2 == 6) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_ForceOff;
    }
    else if (num2 == 7) {
        ord.CombOffsetFlag[0] = THOST_FTDC_OF_LocalForceClose;
    }
    else {
        LOG("input error, please retry again\n");
        cin.get();
        goto CombOffsetFlag;
    }
    ord.CombHedgeFlag[0] = THOST_FTDC_HF_Speculation;
    ord.LimitPrice = atoi(new_limitprice.c_str());
    ord.VolumeTotalOriginal = 1;
    ord.TimeCondition = THOST_FTDC_TC_GFD;
    ord.VolumeCondition = THOST_FTDC_VC_AV;
    ord.MinVolume = 1;
    ord.ContingentCondition = THOST_FTDC_CC_Immediately;
    ord.StopPrice = 0;
    ord.ForceCloseReason = THOST_FTDC_FCC_LackDeposit;
    ord.IsAutoSuspend = 0;
    strcpy(ord.ExchangeID, g_chExchangeID);
    int a = m_pUserApi->ReqOrderInsert(&ord, 1);
    LOG((a == 0) ? "报单录入请求限价单......发送成功\n" : "报单录入请求限价单......发送失败，序号=[%d]\n", a);
}

void CTraderSpi::ReqOrderAction_Ordinary()
{
    CThostFtdcInputOrderActionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    a.OrderActionRef = 1;
    strcpy(a.ExchangeID, g_chExchangeID);
    char orderSysID[21] = {0};
    LOG("请输入订单信息：\n");
    cin.getline(orderSysID, 21);
    LOG("再次输入订单信息：\n");
    cin.getline(orderSysID, 21);
    LOG("撤销订单信息为 %s \n", g_chOrderSysID);
    strcpy(a.OrderSysID, g_chOrderSysID);
    a.ActionFlag = THOST_FTDC_AF_Delete;
    strcpy(a.UserID, g_chUserID);
    int ab = m_pUserApi->ReqOrderAction(&a, nRequestID++);
    LOG((ab == 0) ? "报单操作请求......发送成功\n" : "报单操作请求......发送失败，序号=[%d]\n", ab);
}
	
void CTraderSpi::ReqQryTradingAccount()
{
    CThostFtdcQryTradingAccountField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.CurrencyID, "CNY");
    int ab = m_pUserApi->ReqQryTradingAccount(&a, nRequestID++);
    LOG((ab == 0) ? "请求查询资金账户......发送成功\n" : "请求查询资金账户......发送失败，序号=[%d]\n", ab);
}

void CTraderSpi::ReqQryInvestorPosition()
{
    CThostFtdcQryInvestorPositionField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPosition(&a, nRequestID++);
    LOG((b == 0) ? "请求查询投资者持仓......发送成功\n" : "请求查询投资者持仓......发送失败，错误序号=[%d]\n", b);
}

void CTraderSpi::ReqQryInvestorPositionDetail()
{
    CThostFtdcQryInvestorPositionDetailField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    strcpy(a.InstrumentID, g_chInstrumentID);
    int b = m_pUserApi->ReqQryInvestorPositionDetail(&a, nRequestID++);
    LOG((b == 0) ? "请求查询投资者持仓明细......发送成功\n" : "请求查询投资者持仓明细......发送失败，错误序号=[%d]\n", b);
}

void CTraderSpi::ReqQrySettlementInfo()
{
    CThostFtdcQrySettlementInfoField a = { 0 };
    strcpy(a.BrokerID, g_chBrokerID);
    strcpy(a.InvestorID, g_chInvestorID);
    string Traday;
    LOG("请输入交易日期或者交易月份(例如:20180101,月份则201801):");
    cin >> Traday;
    strcpy(a.TradingDay, Traday.c_str());
    int b = m_pUserApi->ReqQrySettlementInfo(&a, nRequestID++);
    LOG((b == 0) ? "请求查询投资者结算结果......发送成功\n" : "请求查询投资者结算结果......发送失败，错误序号=[%d]\n", b);
}