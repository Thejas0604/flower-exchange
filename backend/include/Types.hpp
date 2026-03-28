#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>
#include <stdexcept>
#include <unordered_set>

enum class Side {
    BUY = 1,
    SELL = 2
};

enum class ExecutionStatus {
    NEW,
    REJECT,
    FILL,
    PFILL
};

class Instruments {
public:
    static const std::unordered_set<std::string>& getValidInstruments() {
        static const std::unordered_set<std::string> instruments = {
            "Rose", "Lavender", "Lotus", "Tulip", "Orchid"
        };
        return instruments;
    }

    static bool isValid(const std::string& instrument) {
        return getValidInstruments().count(instrument) > 0;
    }
};

inline Side intToSide(int sideInt) {
    switch (sideInt) {
        case 1: return Side::BUY;
        case 2: return Side::SELL;
        default: throw std::invalid_argument("Invalid side integer");
    }
}
inline Side stringToSide(const std::string& str) {
    return (str == "1") ? Side::BUY : Side::SELL;
}

inline int sideToInt(Side side) {
    switch (side) {
        case Side::BUY: return 1;
        case Side::SELL: return 2;
        default: throw std::invalid_argument("Invalid side");
    }
}

inline std::string statusToString(ExecutionStatus status) {
    switch (status) {
        case ExecutionStatus::NEW: return "New";
        case ExecutionStatus::REJECT: return "Reject";
        case ExecutionStatus::FILL: return "Fill";
        case ExecutionStatus::PFILL: return "Pfill";
        default: throw std::invalid_argument("Invalid execution status");
    }
}

inline ExecutionStatus stringToStatus(const std::string& statusStr) {
    if (statusStr == "New") return ExecutionStatus::NEW;
    if (statusStr == "Reject") return ExecutionStatus::REJECT;
    if (statusStr == "Fill") return ExecutionStatus::FILL;
    if (statusStr == "Pfill") return ExecutionStatus::PFILL;
    throw std::invalid_argument("Invalid execution status string");
}

#endif
