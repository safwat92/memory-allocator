CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET = main
SRCS = main.cpp MemoryAllocator.cpp

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRCS) MemoryAllocator.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)