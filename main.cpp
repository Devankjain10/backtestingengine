#include <iostream>
#include <vector>
#include <random>
#include "backtest_engine.h"
#include "moving_average_strategy.h"
#include "rsi_strategy.h"

// Generates a reproducible synthetic price series (random walk with slight drift)
// so the project runs standalone with no external CSV/API needed.
std::vector<double> generateSyntheticPrices(int days, double startPrice) {
    std::vector<double> prices;
    prices.push_back(startPrice);

    std::mt19937 rng(42); // fixed seed -> same results every run
    std::normal_distribution<double> dailyChange(0.0005, 0.02); // slight upward drift, 2% daily vol

    for (int i = 1; i < days; ++i) {
        double change = dailyChange(rng);
        prices.push_back(prices.back() * (1.0 + change));
    }
    return prices;
}

int main() {
    std::vector<double> prices = generateSyntheticPrices(200, 100.0);

    std::cout << "Generated " << prices.size() << " days of synthetic price data.\n";
    std::cout << "Start Price: " << prices.front() << " | End Price: " << prices.back() << "\n";

    // Strategy 1: Moving Average Crossover
    MovingAverageCrossoverStrategy maStrategy(10, 30); // 10-day vs 30-day SMA
    BacktestEngine engine1(prices, &maStrategy);
    engine1.run();
    engine1.printResults();

    // Strategy 2: RSI
    RSIStrategy rsiStrategy(14, 30.0, 70.0);
    BacktestEngine engine2(prices, &rsiStrategy);
    engine2.run();
    engine2.printResults();

    return 0;
}
