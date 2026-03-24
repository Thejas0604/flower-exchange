#ifndef CSV_WRITER_HPP
#define CSV_WRITER_HPP

#include <string>
#include <vector>
#include <fstream>
#include "ExecutionReport.hpp"

class CSVWriter {
private:
    std::string filename_;
    std::ofstream file_;
    bool headerWritten_;

public:
    CSVWriter(const std::string& filename);
    ~CSVWriter();

    bool open();
    void close();
    void writeHeader();
    void writeReport(const ExecutionReport& report);
    void writeReports(const std::vector<ExecutionReport>& reports);
};


#endif
