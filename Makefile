# Makefile for PhotoShop Editor
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra $(shell pkg-config --cflags opencv4)
OPENCV_LIBS = $(shell pkg-config --libs opencv4)
TARGET = photoshop_editor
SOURCES = main.cpp image_editor.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(OPENCV_LIBS)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Install dependencies (Ubuntu/Debian)
install-deps:
	sudo apt update
	sudo apt install -y libopencv-dev build-essential

# Install dependencies (macOS)
install-deps-mac:
	brew install opencv

# Run the program
run: $(TARGET)
	./$(TARGET)

# Show help
help:
	@echo "Available targets:"
	@echo "  all          - Build the program"
	@echo "  clean        - Remove build files"
	@echo "  install-deps - Install OpenCV (Ubuntu/Debian)"
	@echo "  install-deps-mac - Install OpenCV (macOS)"
	@echo "  run          - Build and run the program"
	@echo "  help         - Show this help"

.PHONY: all clean install-deps install-deps-mac run help
