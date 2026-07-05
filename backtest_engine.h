#pragma once
#include <vector>
#include "strategy.h"
#include "trade.h"

class BacktestEngine {
private:
    std::vector<double> prices;
    Strategy* strategy;

    double initialCapital;
    double cash;
    int sharesHeld;

    std::vector<double> equityCurve;
    std::vector<Trade> trades;

    double calculateTotalReturn() const;
    double calculateMaxDrawdown() const;
    double calculateSharpeRatio() const;

public:
    BacktestEngine(const std::vector<double>& prices, Strategy* strategy, double initialCapital = 100000.0);

    void run();
    void printResults() const;
};
