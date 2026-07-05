#pragma once
#include "strategy.h"
#include <numeric>

class MovingAverageCrossoverStrategy : public Strategy {
private:
    int shortWindow;
    int longWindow;

    double sma(const std::vector<double>& prices, int index, int window) const {
        int start = index - window + 1;
        double sum = std::accumulate(prices.begin() + start, prices.begin() + index + 1, 0.0);
        return sum / window;
    }

public:
    MovingAverageCrossoverStrategy(int shortWindow, int longWindow)
        : shortWindow(shortWindow), longWindow(longWindow) {}

    int generateSignal(const std::vector<double>& prices, int index) const override {
        if (index < longWindow) return 0; // not enough history yet

        double shortToday   = sma(prices, index, shortWindow);
        double longToday    = sma(prices, index, longWindow);
        double shortYesterday = sma(prices, index - 1, shortWindow);
        double longYesterday  = sma(prices, index - 1, longWindow);

        // Golden cross: short average crosses above long average -> buy
        if (shortYesterday <= longYesterday && shortToday > longToday)
            return 1;

        // Death cross: short average crosses below long average -> sell
        if (shortYesterday >= longYesterday && shortToday < longToday)
            return -1;

        return 0;
    }

    std::string getName() const override { return "Moving Average Crossover"; }
};
