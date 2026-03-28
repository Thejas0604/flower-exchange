#include "ExchangeApplication.hpp"
#include <iostream>
#include <algorithm>


ExchangeApplication::ExchangeApplication() {
    orderIdCounter_ = 0;
    initializeOrderBooks();
}

void ExchangeApplication::initializeOrderBooks() {
    for (const auto& instrument : Instruments::getValidInstruments()) {
        orderBooks_[instrument] = std::make_unique<OrderBook>(instrument);
    }
}

std::string ExchangeApplication::generateOrderId() {
    int id = ++orderIdCounter_;
    return "ord" + std::to_string(id);
}

OrderBook* ExchangeApplication::getOrderBook(const std::string& instrument) {
    auto it = orderBooks_.find(instrument);
    if (it != orderBooks_.end()) {
        return it->second.get();
    }
    return nullptr;
}

std::vector<ExecutionReport> ExchangeApplication::processOrder(
    const std::string& clientOrderId,
    const std::string& instrument,
    const std::string& sideStr,
    const std::string& quantityStr,
    const std::string& priceStr) {

    std::vector<ExecutionReport> reports;

    std::string orderId = generateOrderId();

    ValidationResult validationResult = Validator::validate(
        clientOrderId, instrument, sideStr, quantityStr, priceStr);

    if (!validationResult.isValid) {
        Side side = (sideStr == "1" || sideStr.empty()) ? Side::BUY : Side::SELL;
        double price = 0.0;
        int quantity = 0;

        try {
            if (!priceStr.empty()) price = std::stod(priceStr);
            if (!quantityStr.empty()) quantity = std::stoi(quantityStr);
        } catch (...) {
        }

        ExecutionReport rejectReport(
            orderId,
            clientOrderId,
            instrument,
            side,
            ExecutionStatus::REJECT,
            quantity,
            price,
            validationResult.reason,
            sideStr
        );
        reports.push_back(rejectReport);
        return reports;
    }

    Side side = stringToSide(sideStr);
    double price = std::stod(priceStr);
    int quantity = std::stoi(quantityStr);

    Order order(clientOrderId, instrument, side, price, quantity);
    order.setOrderId(orderId);

    OrderBook* book = getOrderBook(instrument);
    if (!book) {
        ExecutionReport rejectReport(
            orderId,
            clientOrderId,
            instrument,
            side,
            ExecutionStatus::REJECT,
            quantity,
            price,
            "Invalid instrument",
            sideStr
        );
        reports.push_back(rejectReport);
        return reports;
    }

    if (side == Side::BUY) {
        reports = matchBuyOrder(order, *book);
    } else {
        reports = matchSellOrder(order, *book);
    }

    return reports;
}

std::vector<ExecutionReport> ExchangeApplication::matchBuyOrder(Order& order, OrderBook& book) {
    std::vector<ExecutionReport> reports;

    while (order.getQuantity() > 0) {
        auto bestSellPrice = book.getBestSellPrice();
        if (!bestSellPrice.has_value() || order.getPrice() < bestSellPrice.value()) {
            break;
        }

        Order* sellOrder = book.getBestSellOrder();
        if (!sellOrder) {
            break;
        }

        int execQty = std::min(order.getQuantity(), sellOrder->getQuantity());
        double execPrice = sellOrder->getPrice(); 

        ExecutionStatus buyStatus, sellStatus;

        if (order.getQuantity() == execQty && sellOrder->getQuantity() == execQty) {
            buyStatus = ExecutionStatus::FILL;
            sellStatus = ExecutionStatus::FILL;
        } else if (order.getQuantity() == execQty) {
            buyStatus = ExecutionStatus::FILL;
            sellStatus = ExecutionStatus::PFILL;
        } else if (sellOrder->getQuantity() == execQty) {
            buyStatus = ExecutionStatus::PFILL;
            sellStatus = ExecutionStatus::FILL;
        } else {
            buyStatus = ExecutionStatus::PFILL;
            sellStatus = ExecutionStatus::PFILL;
        }

        ExecutionReport buyReport(
            order.getOrderId(),
            order.getClientOrderId(),
            order.getInstrument(),
            order.getSide(),
            buyStatus,
            execQty,
            execPrice
        );
        reports.push_back(buyReport);

        ExecutionReport sellReport(
            sellOrder->getOrderId(),
            sellOrder->getClientOrderId(),
            sellOrder->getInstrument(),
            sellOrder->getSide(),
            sellStatus,
            execQty,
            execPrice
        );
        reports.push_back(sellReport);

        order.reduceQuantity(execQty);
        sellOrder->reduceQuantity(execQty);

        if (sellOrder->isFilled()) {
            book.removeOrder(*sellOrder);
        }
    }

    if (order.getQuantity() > 0) {
        book.addOrder(order);
        
        if (reports.empty()) {
            ExecutionReport newReport(
                order.getOrderId(),
                order.getClientOrderId(),
                order.getInstrument(),
                order.getSide(),
                ExecutionStatus::NEW,
                order.getQuantity(),
                order.getPrice()
            );
            reports.push_back(newReport);
        }
    }

    return reports;
}

std::vector<ExecutionReport> ExchangeApplication::matchSellOrder(Order& order, OrderBook& book) {
    std::vector<ExecutionReport> reports;

    while (order.getQuantity() > 0) {
        auto bestBuyPrice = book.getBestBuyPrice();

        if (!bestBuyPrice.has_value() || order.getPrice() > bestBuyPrice.value()) {
            break;
        }

        Order* buyOrder = book.getBestBuyOrder();
        if (!buyOrder) {
            break;
        }

        int execQty = std::min(order.getQuantity(), buyOrder->getQuantity());
        double execPrice = buyOrder->getPrice(); 

        ExecutionStatus sellStatus, buyStatus;

        if (order.getQuantity() == execQty && buyOrder->getQuantity() == execQty) {
            sellStatus = ExecutionStatus::FILL;
            buyStatus = ExecutionStatus::FILL;
        } else if (order.getQuantity() == execQty) {
            sellStatus = ExecutionStatus::FILL;
            buyStatus = ExecutionStatus::PFILL;
        } else if (buyOrder->getQuantity() == execQty) {
            sellStatus = ExecutionStatus::PFILL;
            buyStatus = ExecutionStatus::FILL;
        } else {
            sellStatus = ExecutionStatus::PFILL;
            buyStatus = ExecutionStatus::PFILL;
        }

        ExecutionReport buyReport(
            buyOrder->getOrderId(),
            buyOrder->getClientOrderId(),
            buyOrder->getInstrument(),
            buyOrder->getSide(),
            buyStatus,
            execQty,
            execPrice
        );
        reports.push_back(buyReport);

        ExecutionReport sellReport(
            order.getOrderId(),
            order.getClientOrderId(),
            order.getInstrument(),
            order.getSide(),
            sellStatus,
            execQty,
            execPrice
        );
        reports.push_back(sellReport);

        order.reduceQuantity(execQty);
        buyOrder->reduceQuantity(execQty);

        if (buyOrder->isFilled()) {
            book.removeOrder(*buyOrder);
        }
    }

    if (order.getQuantity() > 0) {
        book.addOrder(order);
        
        if (reports.empty()) {
            ExecutionReport newReport(
                order.getOrderId(),
                order.getClientOrderId(),
                order.getInstrument(),
                order.getSide(),
                ExecutionStatus::NEW,
                order.getQuantity(),
                order.getPrice()
            );
            reports.push_back(newReport);
        }
    }

    return reports;
}
