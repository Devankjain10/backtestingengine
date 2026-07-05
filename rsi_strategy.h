#pragma once
#include "strategy.h"

class RSIStrategy : public Strategy {
private:
    int period;
    double oversold;
    double overbought;

    double calculateRSI(const std::vector<double>& prices, int index) const {
        double gainSum = 0.0, lossSum = 0.0;
        for (int i = index - period + 1; i <= index; ++i) {
            double change = prices[i] - prices[i - 1];
            if (change > 0) gainSum += change;
            else lossSum += -change;
        }
        double avgGain = gainSum / period;
        double avgLoss = lossSum / period;

        if (avgLoss == 0) return 100.0;
        double rs = avgGain / avgLoss;
        return 100.0 - (100.0 / (1.0 + rs));
    }

public:
    RSIStrategy(int period = 14, double oversold = 30.0, double overbought = 70.0)
        : period(period), oversold(oversold), overbought(overbought) {}

    int generateSignal(const std::vector<double>& prices, int index) const override {
        if (index < period) return 0;

        double rsi = calculateRSI(prices, index);

        if (rsi < oversold) return 1;    // oversold -> buy
        if (rsi > overbought) return -1; // overbought -> sell
        return 0;
    }

    std::string getName() const override { return "RSI Strategy"; }
};
