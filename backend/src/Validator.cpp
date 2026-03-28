#include "Validator.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>

bool Validator::isValidNumber(const std::string& str) {
    if (str.empty()) return false;

    bool hasDecimal = false;
    size_t start = 0;

    if (str[0] == '-' || str[0] == '+') {
        if (str.length() == 1) return false;
        start = 1;
    }

    for (size_t i = start; i < str.length(); ++i) {
        if (str[i] == '.') {
            if (hasDecimal) return false;
            hasDecimal = true;
        } else if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    return true;
}

bool Validator::isValidInteger(const std::string& str) {
    if (str.empty()) return false;

    size_t start = 0;
    if (str[0] == '-' || str[0] == '+') {
        if (str.length() == 1) return false;
        start = 1;
    }

    for (size_t i = start; i < str.length(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    return true;
}

ValidationResult Validator::validateClientOrderId(const std::string& clientOrderId) {
    if (clientOrderId.empty()) {
        return ValidationResult(false, "Invalid client order ID");
    }
    return ValidationResult(true);
}

ValidationResult Validator::validateInstrument(const std::string& instrument) {
    if (instrument.empty()) {
        return ValidationResult(false, "Invalid instrument");
    }
    if (!Instruments::isValid(instrument)) {
        std::cout << "Invalid instrument: " << instrument << "\n";
        return ValidationResult(false, "Invalid instrument");
    }
    return ValidationResult(true);
}

ValidationResult Validator::validateSide(const std::string& sideStr) {
    if (sideStr.empty()) {
        return ValidationResult(false, "Invalid side");
    }
    if (sideStr != "1" && sideStr != "2") {
        return ValidationResult(false, "Invalid side");
    }
    return ValidationResult(true);
}

ValidationResult Validator::validateQuantity(const std::string& quantityStr) {
    if (quantityStr.empty()) {
        return ValidationResult(false, "Invalid quantity");
    }

    if (!isValidInteger(quantityStr)) {
        return ValidationResult(false, "Invalid quantity");
    }

    try {
        int quantity = std::stoi(quantityStr);

        if (quantity % 10 != 0) {
            return ValidationResult(false, "Invalid quantity");
        }

        if (quantity < 10 || quantity > 1000) {
            return ValidationResult(false, "Invalid quantity");
        }
    } catch (...) {
        return ValidationResult(false, "Invalid quantity");
    }

    return ValidationResult(true);
}

ValidationResult Validator::validatePrice(const std::string& priceStr) {
    if (priceStr.empty()) {
        return ValidationResult(false, "Invalid price");
    }

    if (!isValidNumber(priceStr)) {
        return ValidationResult(false, "Invalid price");
    }

    try {
        double price = std::stod(priceStr);
        if (price <= 0) {
            return ValidationResult(false, "Invalid price");
        }
    } catch (...) {
        return ValidationResult(false, "Invalid price");
    }

    return ValidationResult(true);
}

ValidationResult Validator::validate(const std::string& clientOrderId,
                                     const std::string& instrument,
                                     const std::string& sideStr,
                                     const std::string& quantityStr,
                                     const std::string& priceStr) {
    ValidationResult result = validateClientOrderId(clientOrderId);
    if (!result.isValid) return result;

    result = validateInstrument(instrument);
    if (!result.isValid) return result;

    result = validateSide(sideStr);
    if (!result.isValid) return result;

    result = validatePrice(priceStr);
    if (!result.isValid) return result;

    result = validateQuantity(quantityStr);
    if (!result.isValid) return result;

    return ValidationResult(true);
}

