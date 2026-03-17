# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -I .

# Output binary
TARGET = trader

# Source files
SRC = trader.cpp

# Default rule
all: $(TARGET)

# Build rule
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

# Run the program
run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	echo '{"name": "Alice", "age": 25}' | ./$(TARGET)	

# Clean build files
clean:
	rm -f $(TARGET)