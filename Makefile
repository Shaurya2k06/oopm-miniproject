# Crypto Wallet Simulator Makefile
CXX = g++
CXXFLAGS = -std=c++14 -Wall -Wextra -O2
TARGET = crypto_wallet
SOURCES = main.cpp Token.cpp Bitcoin.cpp Ethereum.cpp Transaction.cpp Wallet.cpp MenuSystem.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up object files and executable
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: $(TARGET)

# Install dependencies (if needed)
install:
	@echo "No external dependencies required for this C++ project"

# Help target
help:
	@echo "Available targets:"
	@echo "  all     - Build the crypto wallet simulator (default)"
	@echo "  clean   - Remove object files and executable"
	@echo "  run     - Build and run the program"
	@echo "  debug   - Build with debug symbols"
	@echo "  help    - Show this help message"

.PHONY: all clean run debug install help
