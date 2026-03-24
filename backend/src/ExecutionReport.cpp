#include "ExecutionReport.hpp"
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>


ExecutionReport::ExecutionReport() {
        orderId_ = "";
        clientOrderId_ = "";
        instrument_ = "";
        side_ = Side::BUY;
        status_ = ExecutionStatus::NEW;
        quantity_ = 0;
        price_ = 0.0;
        reason_ = "";
        transactionTime_ = "";
        originalSideStr_ = "";  
}

ExecutionReport::ExecutionReport(const std::string& orderId,
                                 const std::string& clientOrderId,
                                 const std::string& instrument,
                                 Side side,
                                 ExecutionStatus status,
                                 int quantity,
                                 double price,
                                 const std::string& reason,
                                 const std::string& originalSideStr) {
    orderId_ = orderId;
    clientOrderId_ = clientOrderId;
    instrument_ = instrument;
    side_ = side;
    status_ = status;
    quantity_ = quantity;
    price_ = price;
    reason_ = reason;
    originalSideStr_ = originalSideStr;
    transactionTime_ = "";
    generateTransactionTime();
}

void ExecutionReport::generateTransactionTime() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::tm tm_buf;
#ifdef _WIN32
    localtime_s(&tm_buf, &time);
#else
    localtime_r(&time, &tm_buf);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y%m%d-%H%M%S")
        << "." << std::setfill('0') << std::setw(3) << ms.count();
    transactionTime_ = oss.str();
}

std::string ExecutionReport::toCSVLine() const {
    std::ostringstream oss;
    oss << orderId_ << ","
        << clientOrderId_ << "," 
        << instrument_ << ","
        << (!originalSideStr_.empty() ? originalSideStr_ : std::to_string(sideToInt(side_))) << ","
        << statusToString(status_) << ","
        << quantity_ << ","
        << std::fixed << std::setprecision(2) << price_ << ","
        << reason_ << ","
        << transactionTime_;
    return oss.str();
}

std::string ExecutionReport::getCSVHeader() {
    return "Order ID,Client Order ID,Instrument,Side,Exec Status,Quantity,Price,Reason,Transaction Time";
}

