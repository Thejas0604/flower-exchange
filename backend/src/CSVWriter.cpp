#include "CSVWriter.hpp"
#include <iostream>

CSVWriter::CSVWriter(const std::string& filename) {
        filename_ = filename;
        headerWritten_ = false;
}

CSVWriter::~CSVWriter() {
    close();
}

bool CSVWriter::open() {
    file_.open(filename_);
    if (!file_.is_open()) {
        std::cerr << "Error: Could not open file for writing: " << filename_ << std::endl;
        return false;
    }
    return true;
}

void CSVWriter::close() {
    if (file_.is_open()) {
        file_.close();
    }
}

void CSVWriter::writeHeader() {
    if (!file_.is_open()) {
        return;
    }

    file_ << ExecutionReport::getCSVHeader() << "\n";
    headerWritten_ = true;
}

void CSVWriter::writeReport(const ExecutionReport& report) {
    if (!file_.is_open()) {
        return;
    }

    if (!headerWritten_) {
        writeHeader();
    }

    file_ << report.toCSVLine() << "\n";
}

void CSVWriter::writeReports(const std::vector<ExecutionReport>& reports) {
    for (const auto& report : reports) {
        writeReport(report);
    }
}
