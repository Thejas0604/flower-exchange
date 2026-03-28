#ifndef CSV_READER_HPP
#define CSV_READER_HPP

#include <string>
#include <vector>
#include <fstream>

struct RawOrder {
    std::string clientOrderId;
    std::string instrument;
    std::string side;
    std::string quantity;
    std::string price;

    RawOrder(){};
    RawOrder(const std::string& cid, const std::string& inst, const std::string& s, const std::string& qty, const std::string& p){
            clientOrderId = cid;
            instrument = inst;
            side = s;
            quantity = qty;
            price = p;
        }
};

class CSVReader {
private:
    std::string filename_;
    bool hasHeader_;

    static std::string trim(const std::string& str);

    static std::vector<std::string> parseLine(const std::string& line);

public:
    CSVReader(const std::string& filename, bool hasHeader = true);
    std::vector<RawOrder> readOrders();
    bool isValid() const;
};


#endif
