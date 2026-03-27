# Flower Exchange - Trading System Backend

A high-performance order matching engine for trading flower instruments. The system processes buy and sell orders, matches them based on price-time priority, and generates execution reports.


## Folder Structure

```
backend/
├── include/                 # Header files (.hpp)
│   ├── CSVReader.hpp       # CSV file reading functionality
│   ├── CSVWriter.hpp       # CSV file writing functionality
│   ├── ExchangeApplication.hpp  # Main exchange application logic
│   ├── ExecutionReport.hpp # Execution report structure
│   ├── Order.hpp           # Order structure and methods
│   ├── OrderBook.hpp       # Order book for each instrument
│   ├── Types.hpp           # Enums and type definitions
│   └── Validator.hpp       # Order validation logic
│
├── src/                    # Implementation files (.cpp)
│   ├── CSVReader.cpp       # CSV parsing implementation
│   ├── CSVWriter.cpp       # CSV writing implementation
│   ├── ExchangeApplication.cpp  # Core matching engine logic
│   ├── ExecutionReport.cpp # Execution report generation
│   ├── Order.cpp           # Order processing implementation
│   ├── OrderBook.cpp       # Order book management
│   └── Validator.cpp       # Validation rules implementation
│
├── data/                   # Data directory
│   ├── input/              # Input CSV files with orders
│   └── output/             # Generated execution report files
├── trader.cpp              # Main application entry point
├── Makefile                # Build configuration for linux/macOS
├── Makefile.win            # Build configuration for Windows (MinGW)
└── README.md               # This file
```

## Building the Application

### Prerequisites
- **C++ Compiler**: g++ with C++17 support
- **Make**: For building the project
- **Operating System**: Windows (with MinGW/MSYS2) or Linux/macOS
- **Input Files**: Place your input CSV files in the `backend/data/input/` directory before running the application

### Linux/macOS Build and Run

**Build (compile the application):**
```bash
cd backend
make
```

This will:
- Compile all source files from `src/` and `trader.cpp`
- Generate the `trader` executable
- Output executable: `trader`

**Run with default test input:**
```bash
make run
```
This runs the trader with default input `data/input/orders_1.csv` and outputs to `data/output/execution_rep.csv`.

**Run all test cases:**
```bash
./run_all_tests.sh
```
This script automatically processes all test files in `data/input/` and generates corresponding output reports in `data/output/`.

**Run with custom input/output files:**
```bash
./trader data/input/<input_file>.csv data/output/<output_file>.csv
```

Example:
```bash
./trader data/input/orders_2.csv data/output/orders_2_output.csv
```

**Clean build artifacts:**
```bash
make clean
```

### Windows Build and Run (MinGW/MSYS2)

**Prerequisites:**
- MinGW g++ compiler with C++17 support
- `mingw32-make` (part of MinGW)

**Build (compile the application):**
```bash
cd backend
mingw32-make -f Makefile.win
```

This will:
- Compile all source files from `src/` and `trader.cpp`
- Generate the `trader.exe` executable
- Output executable: `trader.exe`

**Run with default test input:**
```bash
mingw32-make -f Makefile.win run
```
This runs the trader with default input `data/input/orders_1.csv` and outputs to `data/output/execution_rep.csv`.

**Run with custom input/output files:**
```bash
trader.exe data/input/<input_file>.csv data/output/<output_file>.csv
```

Example:
```bash
trader.exe data/input/orders_2.csv data/output/orders_2_output.csv
```

**Clean build artifacts:**
```bash
mingw32-make -f Makefile.win clean
```

## Running the Application

### Command Syntax

**Linux/macOS:**
```bash
./trader <input_file> [output_file]
```

**Windows:**
```bash
trader.exe <input_file> [output_file]
```

### Parameters
- `input_file` (required): Path to the CSV file containing orders (e.g., `data/input/orders_1.csv`)
- `output_file` (optional): Path for the execution report CSV file (default: `execution_rep.csv`)

### Quick Start

**Linux/macOS:**
```bash
cd backend
make run    
./run_all_tests.sh   
```

**Windows:**
```bash
cd backend
mingw32-make -f Makefile.win run
```

## Input Format

### CSV Format
The input CSV file must have the following structure:

```csv
Client Order ID,Instrument,Side,Quantity,Price
aa13,Rose,2,100,55.00
aa14,Rose,1,100,56.00
```

### Field Descriptions
| Field | Type | Description | Valid Values |
|-------|------|-------------|--------------|
| Client Order ID | String | Unique identifier for the order | Alphanumeric, required |
| Instrument | String | Flower instrument name | Rose, Lavender, Lotus, Tulip, Orchid |
| Side | Integer | Buy or sell | 1 (Buy), 2 (Sell) |
| Quantity | Integer | Number of units | Must be > 0, multiples of 10, max 1000 |
| Price | Decimal | Price per unit | Must be > 0, up to 2 decimal places |

### Validation Rules
- **Order ID**: Cannot be empty
- **Instrument**: Must be one of the five supported flowers
- **Side**: Must be 1 (Buy) or 2 (Sell)
- **Quantity**:
  - Must be a positive integer
  - Must be a multiple of 10
  - Must not exceed 1000
- **Price**:
  - Must be positive
  - Maximum 2 decimal places

## Output Format

### Execution Report CSV Format
```csv
Order ID,Client Order ID,Instrument,Side,Status,Quantity,Price,Reason,Transaction Time
ord1,aa13,Rose,2,New,100,55.00,,20260326-120000.123
ord2,aa14,Rose,1,Fill,100,55.00,,20260326-120001.456
ord1,aa13,Rose,2,Fill,100,55.00,,20260326-120001.456
```

### Field Descriptions
| Field | Description |
|-------|-------------|
| Order ID | Internal order ID assigned by the exchange (ord1, ord2, ...) |
| Client Order ID | Original client order ID from input |
| Instrument | Flower instrument name |
| Side | 1 (Buy) or 2 (Sell) |
| Status | New, Fill, Pfill (Partial Fill), or Reject |
| Quantity | Executed or remaining quantity |
| Price | Execution price or order price |
| Reason | Rejection reason (only for Reject status) |
| Transaction Time | Timestamp in format YYYYMMDD-HHMMSS.mmm |

### Execution Status
- **New**: Order accepted and placed in the order book (no match found)
- **Fill**: Order completely matched and filled
- **Pfill**: Order partially filled, remaining quantity stays in book
- **Reject**: Order rejected due to validation failure

### Report Generation Rules
- Each order generates at least one report line
- Matched orders generate reports for both sides of the trade
- Rejected orders have a "Reason" field explaining the rejection
- All timestamps are in local time

