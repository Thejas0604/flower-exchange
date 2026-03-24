#ifndef ORDER_BOOK_HPP
#define ORDER_BOOK_HPP

#include <string>
#include <map>
#include <list>
#include <vector>
#include <optional>
#include "Order.hpp"
#include "ExecutionReport.hpp"

class OrderBook {
private:
    std::string instrument_;

    std::map<double, std::list<Order>, std::greater<double>> buySide_;

    std::map<double, std::list<Order>, std::less<double>> sellSide_;

public:
    OrderBook(const std::string& instrument);

    const std::string& getInstrument() const { return instrument_; }

    void addOrder(const Order& order);

    std::optional<double> getBestBuyPrice() const;
    std::optional<double> getBestSellPrice() const;

    Order* getBestBuyOrder();
    Order* getBestSellOrder();

    void removeOrder(const Order& order);
    void updateOrderQuantity(const std::string& orderId, int newQuantity);
    void cleanupBuySide();
    void cleanupSellSide();
    bool isBuySideEmpty() const { return buySide_.empty(); }
    bool isSellSideEmpty() const { return sellSide_.empty(); }

};

#endif
