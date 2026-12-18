CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

SRCS := $(wildcard src/*.cpp)
TARGET := huffman

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.huf

.PHONY: all clean
