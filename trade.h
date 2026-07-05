#pragma once
#include <iostream>

enum class TradeType { BUY, SELL };

class Trade {
private:
    int day;
    TradeType type;
    double price;
    int shares;

public:
    Trade(int day, TradeType type, double price, int shares)
        : day(day), type(type), price(price), shares(shares) {}

    void display() const {
        std::cout << "Day " << day << ": "
                   << (type == TradeType::BUY ? "BUY  " : "SELL ")
                   << shares << " shares @ Rs." << price << "\n";
    }
};
