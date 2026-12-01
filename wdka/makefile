CXX = g++
CXXFLAGS = -Wall

TARGETS = zad6 zad14 zad15 zad16 zad22

all: $(TARGETS)

zad6: zad6.cpp
	$(CXX) $(CXXFLAGS) zad6.cpp -o zad6

zad14: zad14.cpp
	$(CXX) $(CXXFLAGS) zad14.cpp -o zad14

zad15: zad15.cpp writer.hpp
	$(CXX) $(CXXFLAGS) zad15.cpp -o zad15

zad16: zad16.cpp writer.hpp
	$(CXX) $(CXXFLAGS) zad16.cpp -o zad16

zad22: zad22.cpp
	$(CXX) $(CXXFLAGS) zad22.cpp -o zad22

.PHONY: all clean
clean:
	rm -f $(TARGETS)