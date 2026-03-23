#include "CSVReader.hpp"
#include <sstream>
#include <algorithm>
#include <iostream>


CSVReader::CSVReader(const std::string& filename, bool hasHeader)
 {
        filename_ = filename;
        hasHeader_ = hasHeader;
}

std::string CSVReader::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

std::vector<std::string> CSVReader::parseLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.length(); ++i) {
        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            fields.push_back(trim(field));
            field.clear();
        } else {
            field += c;
        }
    }

    fields.push_back(trim(field));

    return fields;
}

bool CSVReader::isValid() const {
    std::ifstream file(filename_);
    return file.good();
}

std::vector<RawOrder> CSVReader::readOrders() {
    std::vector<RawOrder> orders;

    std::ifstream file(filename_);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << filename_ << std::endl;
        return orders;
    }

    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }
        if (firstLine && hasHeader_) {
            firstLine = false;
            continue;
        }
        firstLine = false;

        std::vector<std::string> fields = parseLine(line);

        RawOrder order;
        if (fields.size() >= 1) order.clientOrderId = fields[0];
        if (fields.size() >= 2) order.instrument = fields[1];
        if (fields.size() >= 3) order.side = fields[2];
        if (fields.size() >= 4) order.quantity = fields[3];
        if (fields.size() >= 5) order.price = fields[4];

        orders.push_back(order);
    }

    file.close();
    return orders;
}
