class Strategy
{
public:
    double price;
    double step;
    bool isSell;
    bool today = true;
    TThostFtdcOrderSysIDType orderSysID;
public:
    Strategy(double limitPrice, double stepPrice, bool sell) {
        price = limitPrice;
        isSell = sell;
        step = stepPrice;
    };
    ~Strategy() {};
};
