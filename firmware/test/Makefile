CXX = g++
CXXFLAGS = -std=c++11 -iquote . -I. -I../src -fpermissive

TARGET = run_tests

.PHONY: all clean test

all: $(TARGET)

$(TARGET): Arduino.o test_adf4350.o adf4350.o
	$(CXX) $(CXXFLAGS) -o $@ $^

Arduino.o: Arduino.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test_adf4350.o: test_adf4350.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

adf4350.o: ../src/adf4350.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)