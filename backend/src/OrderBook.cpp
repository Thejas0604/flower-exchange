#include "OrderBook.hpp"
#include <iostream>
#include <iomanip>

OrderBook::OrderBook(const std::string& instrument)
{
        instrument_ = instrument;
}

void OrderBook::addOrder(const Order& order) {
    if (order.getSide() == Side::BUY) {
        buySide_[order.getPrice()].push_back(order);
    } else {
        sellSide_[order.getPrice()].push_back(order);
    }
}

std::optional<double> OrderBook::getBestBuyPrice() const {
    if (buySide_.empty()) {
        return std::nullopt;
    }
    return buySide_.begin()->first;
}

std::optional<double> OrderBook::getBestSellPrice() const {
    if (sellSide_.empty()) {
        return std::nullopt;
    }
    return sellSide_.begin()->first;
}

Order* OrderBook::getBestBuyOrder() {
    if (buySide_.empty()) {
        return nullptr;
    }

    auto& priceLevel = buySide_.begin()->second;
    if (priceLevel.empty()) {
        return nullptr;
    }

    return &priceLevel.front();
}

Order* OrderBook::getBestSellOrder() {
    if (sellSide_.empty()) {
        return nullptr;
    }

    auto& priceLevel = sellSide_.begin()->second;
    if (priceLevel.empty()) {
        return nullptr;
    }

    return &priceLevel.front();
}

void OrderBook::removeOrder(const Order& order) {
    if (order.getSide() == Side::BUY) {
        auto it = buySide_.find(order.getPrice());
        if (it != buySide_.end()) {
            auto& orderList = it->second;
            for (auto listIt = orderList.begin(); listIt != orderList.end(); ++listIt) {
                if (listIt->getOrderId() == order.getOrderId()) {
                    orderList.erase(listIt);
                    break;
                }
            }
            if (orderList.empty()) {
                buySide_.erase(it);
            }
        }
    } else {
        auto it = sellSide_.find(order.getPrice());
        if (it != sellSide_.end()) {
            auto& orderList = it->second;
            for (auto listIt = orderList.begin(); listIt != orderList.end(); ++listIt) {
                if (listIt->getOrderId() == order.getOrderId()) {
                    orderList.erase(listIt);
                    break;
                }
            }
            if (orderList.empty()) {
                sellSide_.erase(it);
            }
        }
    }
}

void OrderBook::updateOrderQuantity(const std::string& orderId, int newQuantity) {
    for (auto& [price, orderList] : buySide_) {
        for (auto& order : orderList) {
            if (order.getOrderId() == orderId) {
                order.setQuantity(newQuantity);
                return;
            }
        }
    }
    for (auto& [price, orderList] : sellSide_) {
        for (auto& order : orderList) {
            if (order.getOrderId() == orderId) {
                order.setQuantity(newQuantity);
                return;
            }
        }
    }
}

void OrderBook::cleanupBuySide() {
    for (auto it = buySide_.begin(); it != buySide_.end();) {
        if (it->second.empty()) {
            it = buySide_.erase(it);
        } else {
            ++it;
        }
    }
}

void OrderBook::cleanupSellSide() {
    for (auto it = sellSide_.begin(); it != sellSide_.end();) {
        if (it->second.empty()) {
            it = sellSide_.erase(it);
        } else {
            ++it;
        }
    }
}
