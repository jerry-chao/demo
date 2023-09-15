class Strategy
{
public:
    double price;
    bool isSell;
    bool today = true;
public:
    Strategy(double limitPrice, bool sell) {
        price = limitPrice;
        isSell = sell;
    };
    ~Strategy() {};
};
