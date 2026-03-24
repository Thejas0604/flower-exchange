#include "Order.hpp"
#include <sstream>
#include <chrono>

Order::Order() {
        orderId_ = "";
        clientOrderId_ = "";
        instrument_ = "";
        side_ = Side::BUY;
        price_ = 0.0;
        quantity_ = 0;
        originalQuantity_ = 0;
        timestamp_ = 0;
}

Order::Order(const std::string& clientOrderId,
             const std::string& instrument,
             Side side,
             double price,
             int quantity){
    orderId_ = "";
    clientOrderId_ = clientOrderId;
    instrument_ = instrument;
    side_ = side;
    price_ = price;
    quantity_ = quantity;
    originalQuantity_ = quantity;
    auto now = std::chrono::high_resolution_clock::now();
    timestamp_ = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
}

void Order::reduceQuantity(int amount) {
    quantity_ -= amount;
    if (quantity_ < 0) {
        quantity_ = 0;
    }
}


