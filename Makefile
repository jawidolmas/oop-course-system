# Author: Jawid Olmas
# Date: 2026-12-17

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SRC = $(wildcard src/*.cpp)
LIB = $(filter-out src/main.cpp,$(SRC))

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o course_system

test:
	$(CXX) $(CXXFLAGS) tests/$(NAME).cpp $(LIB) -o $(NAME).test
	./$(NAME).test

clean:
	rm -f course_system course_system.exe *.test *.test.exe

.PHONY: all test clean
