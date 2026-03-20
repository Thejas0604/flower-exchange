#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include <string>
#include <utility>
#include "Order.hpp"

struct ValidationResult {
    bool isValid;
    std::string reason;

    ValidationResult() {
        isValid = true;
        reason = "";
    }
    ValidationResult(bool valid, const std::string& r = "") {
            isValid = valid;
            reason = r;
    }
};

class Validator {
public:
    static ValidationResult validate(const std::string& clientOrderId,
                                     const std::string& instrument,
                                     const std::string& sideStr,
                                     const std::string& quantityStr,
                                     const std::string& priceStr);

    static ValidationResult validateClientOrderId(const std::string& clientOrderId);
    static ValidationResult validateInstrument(const std::string& instrument);
    static ValidationResult validateSide(const std::string& sideStr);
    static ValidationResult validateQuantity(const std::string& quantityStr);
    static ValidationResult validatePrice(const std::string& priceStr);

private:
    static bool isValidNumber(const std::string& str);
    static bool isValidInteger(const std::string& str);
};


#endif
