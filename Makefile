# Author: Jawid Olmas
# Date: 2026-12-17

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SRC = $(wildcard src/*.cpp)
HDR = $(wildcard include/*.h)
LIB = $(filter-out src/main.cpp,$(SRC))
APP = course_system

all: $(APP)

$(APP): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(APP)

run: $(APP)
	./$(APP)

test:
	$(CXX) $(CXXFLAGS) tests/$(NAME).cpp $(LIB) -o $(NAME).test
	./$(NAME).test

clean:
	rm -f $(APP) $(APP).exe *.test *.test.exe

.PHONY: all run test clean