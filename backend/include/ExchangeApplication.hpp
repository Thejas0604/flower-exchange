#ifndef MATCHING_ENGINE_HPP
#define MATCHING_ENGINE_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <atomic>
#include "Order.hpp"
#include "OrderBook.hpp"
#include "ExecutionReport.hpp"
#include "Validator.hpp"

class ExchangeApplication {
private:
    std::unordered_map<std::string, std::unique_ptr<OrderBook>> orderBooks_;

    std::atomic<int> orderIdCounter_;

    std::string generateOrderId();
    void initializeOrderBooks();
    std::vector<ExecutionReport> matchBuyOrder(Order& order, OrderBook& book);
    std::vector<ExecutionReport> matchSellOrder(Order& order, OrderBook& book);

public:
    ExchangeApplication();

    std::vector<ExecutionReport> processOrder(
        const std::string& clientOrderId,
        const std::string& instrument,
        const std::string& sideStr,
        const std::string& quantityStr,
        const std::string& priceStr);

    OrderBook* getOrderBook(const std::string& instrument);
    int getCurrentOrderIdCounter() const { return orderIdCounter_.load(); }
};

#endif
