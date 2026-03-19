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

public:
    CSVReader(const std::string& filename);
    std::vector<RawOrder> readOrders();
};


#endif
