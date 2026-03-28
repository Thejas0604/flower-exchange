#ifndef ORDER_HPP
#define ORDER_HPP

#include <string>
#include "Types.hpp"

class Order {
    private:
        std::string orderId_;
        std::string clientOrderId_;
        std::string instrument_;
        Side side_;
        double price_;
        int quantity_;
        int originalQuantity_;
        long long timestamp_;

    public:
        Order();
        Order(const std::string& clientOrderId,
            const std::string& instrument,
            Side side,
            double price,
            int quantity);

        const std::string& getOrderId() const { return orderId_; }
        const std::string& getClientOrderId() const { return clientOrderId_; }
        const std::string& getInstrument() const { return instrument_; }
        Side getSide() const { return side_; }
        double getPrice() const { return price_; }
        int getQuantity() const { return quantity_; }
        int getOriginalQuantity() const { return originalQuantity_; }
        long long getTimestamp() const { return timestamp_; }

        void setOrderId(const std::string& orderId) { orderId_ = orderId; }
        void setQuantity(int quantity) { quantity_ = quantity; }
        void setTimestamp(long long timestamp) { timestamp_ = timestamp; }

        void reduceQuantity(int amount);

        bool isFilled() const { return quantity_ <= 0; }

};


#endif
