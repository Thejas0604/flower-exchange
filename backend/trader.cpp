#include <iostream>
#include <string>
#include <chrono>
#include <algorithm>
#include "ExchangeApplication.hpp"
#include "CSVReader.hpp"
#include "CSVWriter.hpp"


void printUsage(const std::string& programName) {
    std::cout << "Usage: " << programName << " <input_file> [output_file]\n";
    std::cout << "  input_file  : Path to the orders file (CSV or JSON)\n";
    std::cout << "  output_file : Path to the execution report CSV file (default: execution_rep.csv)\n";
    std::cout << "\nSupported input formats:\n";
    std::cout << "  .csv - Comma-separated values\n";
    std::cout << "  .json - JSON format\n";
    std::cout << "\nExample:\n";
    std::cout << "  " << programName << " orders.csv execution_rep.csv\n";
    std::cout << "  " << programName << " orders.json execution_rep.csv\n";
}

enum class FileFormat {
    CSV,
    JSON,
    UNKNOWN
};

FileFormat getFileFormat(const std::string& filename) {
    std::string lower = filename;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    if (lower.length() >= 4 && lower.substr(lower.length() - 4) == ".csv") {
        return FileFormat::CSV;
    }
    return FileFormat::UNKNOWN;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = (argc >= 3) ? argv[2] : "execution_rep.csv";

    std::cout << "=== Flower Exchange Trading System ===\n\n";
    std::cout << "Input file:  " << inputFile << "\n";
    std::cout << "Output file: " << outputFile << "\n";

    FileFormat format = getFileFormat(inputFile);
    if (format == FileFormat::UNKNOWN) {
        std::cerr << "Error: Unknown file format. Use .csv or .json extension.\n";
        return 1;
    }

    std::cout << "Input format: " << (format == FileFormat::CSV ? "CSV" : "JSON") << "\n\n";

    auto startTime = std::chrono::high_resolution_clock::now();

    std::vector<RawOrder> rawOrders;

 
	CSVReader reader(inputFile, true);
	if (!reader.isValid()) {
		std::cerr << "Error: Cannot read input file: " << inputFile << "\n";
		return 1;
	}
	std::cout << "Reading orders from CSV...\n";
	rawOrders = reader.readOrders();
    

    std::cout << "Read " << rawOrders.size() << " orders from input file.\n\n";

    if (rawOrders.empty()) {
        std::cout << "No orders to process. Exiting.\n";
        return 0;
    }

    ExchangeApplication exchangeApp;

    CSVWriter writer(outputFile);
    if (!writer.open()) {
        std::cerr << "Error: Cannot open output file: " << outputFile << "\n";
        return 1;
    }

    std::cout << "Processing orders...\n";
    int processedCount = 0;
    int executionCount = 0;

    for (const auto& rawOrder : rawOrders) {
        std::vector<ExecutionReport> reports = exchangeApp.processOrder(
            rawOrder.clientOrderId,
            rawOrder.instrument,
            rawOrder.side,
            rawOrder.quantity,
            rawOrder.price
        );

        writer.writeReports(reports);

        processedCount++;
        executionCount += static_cast<int>(reports.size());

        if (processedCount % 1000 == 0) {
            std::cout << "  Processed " << processedCount << " orders...\n";
        }
    }

    writer.close();

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

    std::cout << "\n=== Processing Complete ===\n";
    std::cout << "Orders processed:      " << processedCount << "\n";
    std::cout << "Execution reports:     " << executionCount << "\n";
    std::cout << "Processing time:       " << duration.count() << " ms\n";
    std::cout << "Output written to:     " << outputFile << "\n";

    return 0;
}