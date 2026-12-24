CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wpedantic
SOURCES = grid.cpp saveImage.cpp dda.cpp polygon.cpp floodFill.cpp scanlineFill.cpp input.cpp demo.cpp compare.cpp main.cpp
HEADERS = $(wildcard *.h)

lab1.exe: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -static $(SOURCES) -o $@
