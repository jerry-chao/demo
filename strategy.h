class Strategy
{
public:
    double price;
    double step;
    bool isSell;
    bool today = true;
    TThostFtdcOrderSysIDType orderSysID;
public:
    Strategy(double limitPrice, double step, bool sell) {
        price = limitPrice;
        isSell = sell;
    };
    ~Strategy() {};
};
