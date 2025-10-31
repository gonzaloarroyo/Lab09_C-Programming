# Simple Makefile for Lab 9 — C++ Matrix Operations
# Gonzalo Arroyo

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := matrix_lab
SRC      := main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

run: all
	./$(TARGET) sample_input.txt

clean:
	rm -f $(TARGET)
