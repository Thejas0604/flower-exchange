#ifndef EXECUTION_REPORT_HPP
#define EXECUTION_REPORT_HPP

#include <string>
#include "Types.hpp"

class ExecutionReport {
private:
    std::string orderId_;
    std::string clientOrderId_;
    std::string instrument_;
    Side side_;
    ExecutionStatus status_;
    int quantity_;
    double price_;
    std::string reason_;
    std::string transactionTime_;
    std::string originalSideStr_;

public:
    ExecutionReport();
    ExecutionReport(const std::string& orderId,
                    const std::string& clientOrderId,
                    const std::string& instrument,
                    Side side,
                    ExecutionStatus status,
                    int quantity,
                    double price,
                    const std::string& reason = "",
                    const std::string& originalSideStr = "");

    const std::string& getOrderId() const { return orderId_; }
    const std::string& getClientOrderId() const { return clientOrderId_; }
    const std::string& getInstrument() const { return instrument_; }
    Side getSide() const { return side_; }
    ExecutionStatus getStatus() const { return status_; }
    int getQuantity() const { return quantity_; }
    double getPrice() const { return price_; }
    const std::string& getReason() const { return reason_; }
    const std::string& getTransactionTime() const { return transactionTime_; }

    void setTransactionTime(const std::string& time) { transactionTime_ = time; }
    void setReason(const std::string& reason) { reason_ = reason; }

    void generateTransactionTime();

    std::string toCSVLine() const;
    static std::string getCSVHeader();


};

#endif
