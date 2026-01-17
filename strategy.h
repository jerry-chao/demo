#include <string>
class Strategy
{
public:
    std::string id;
    double price;
    double step;
    double anotherStep;
    bool isSell;
    bool today = true;
    TThostFtdcOrderSysIDType orderSysID;
    int retry = 10;
    bool isRetry = false;
    string orderRef;
public:
    Strategy(std::string direction, int num, double limitPrice, double stepPrice, bool sell, double anotherStepPrice = 0.1) {
        id = direction + "_" + std::to_string(num);
        price = limitPrice;
        isSell = sell;
        step = stepPrice;
        anotherStep = anotherStepPrice;
    };
    ~Strategy() {};
};
