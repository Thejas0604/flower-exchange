CXX = g++

CXXFLAGS = -std=c++17 -Wall -I./include

TARGET = trader

SRC = trader.cpp src/*.cpp

INPUT ?= data/sample/orders_1.csv
OUTPUT ?= data/output/execution_rep.csv
ARGS ?= $(INPUT) $(OUTPUT)

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) $(ARGS)

test: $(TARGET)
	echo '{"name": "Alice", "age": 25}' | ./$(TARGET)	

clean:
	rm -f $(TARGET)