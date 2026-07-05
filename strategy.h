#pragma once
#include <vector>
#include <string>

// Abstract base class. Every concrete strategy must implement generateSignal().
class Strategy {
public:
    virtual ~Strategy() = default;

    // Returns  1 = buy signal, -1 = sell signal, 0 = hold
    virtual int generateSignal(const std::vector<double>& prices, int index) const = 0;

    virtual std::string getName() const = 0;
};
