#include "backtest_engine.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <cmath>

BacktestEngine::BacktestEngine(const std::vector<double>& prices, Strategy* strategy, double initialCapital)
    : prices(prices), strategy(strategy), initialCapital(initialCapital),
      cash(initialCapital), sharesHeld(0) {}

void BacktestEngine::run() {
    for (int day = 0; day < static_cast<int>(prices.size()); ++day) {
        int signal = strategy->generateSignal(prices, day);
        double price = prices[day];

        if (signal == 1 && cash >= price) {
            // Simple full-position sizing: go all-in with available cash
            int sharesToBuy = static_cast<int>(cash / price);
            if (sharesToBuy > 0) {
                cash -= sharesToBuy * price;
                sharesHeld += sharesToBuy;
                trades.push_back(Trade(day, TradeType::BUY, price, sharesToBuy));
            }
        } else if (signal == -1 && sharesHeld > 0) {
            // Exit the entire position
            cash += sharesHeld * price;
            trades.push_back(Trade(day, TradeType::SELL, price, sharesHeld));
            sharesHeld = 0;
        }

        double equityToday = cash + sharesHeld * price;
        equityCurve.push_back(equityToday);
    }
}

double BacktestEngine::calculateTotalReturn() const {
    if (equityCurve.empty()) return 0.0;
    double finalEquity = equityCurve.back();
    return ((finalEquity - initialCapital) / initialCapital) * 100.0;
}

double BacktestEngine::calculateMaxDrawdown() const {
    double peak = initialCapital;
    double maxDrawdown = 0.0;

    for (double equity : equityCurve) {
        peak = std::max(peak, equity);
        double drawdown = (peak - equity) / peak;
        maxDrawdown = std::max(maxDrawdown, drawdown);
    }
    return maxDrawdown * 100.0;
}

double BacktestEngine::calculateSharpeRatio() const {
    if (equityCurve.size() < 2) return 0.0;

    std::vector<double> dailyReturns;
    for (size_t i = 1; i < equityCurve.size(); ++i) {
        double ret = (equityCurve[i] - equityCurve[i - 1]) / equityCurve[i - 1];
        dailyReturns.push_back(ret);
    }

    double mean = std::accumulate(dailyReturns.begin(), dailyReturns.end(), 0.0) / dailyReturns.size();

    double sqSum = 0.0;
    for (double r : dailyReturns) sqSum += (r - mean) * (r - mean);
    double stdDev = std::sqrt(sqSum / dailyReturns.size());

    if (stdDev == 0) return 0.0;

    // Annualized Sharpe Ratio, assuming ~252 trading days/year and a 0% risk-free rate
    return (mean / stdDev) * std::sqrt(252.0);
}

void BacktestEngine::printResults() const {
    std::cout << "\n===== Backtest Results: " << strategy->getName() << " =====\n";
    std::cout << "Initial Capital : Rs." << initialCapital << "\n";
    std::cout << "Final Equity    : Rs." << equityCurve.back() << "\n";
    std::cout << "Total Return    : " << calculateTotalReturn() << " %\n";
    std::cout << "Max Drawdown    : " << calculateMaxDrawdown() << " %\n";
    std::cout << "Sharpe Ratio    : " << calculateSharpeRatio() << "\n";
    std::cout << "Total Trades    : " << trades.size() << "\n";

    std::cout << "\n--- Trade Log ---\n";
    for (const auto& t : trades) t.display();
}
