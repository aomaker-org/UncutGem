CXX = g++
CXXFLAGS = -std=c++11 -I. -I../src

SRCS = Arduino.cpp ../src/adf4350.cpp test_adc.cpp
OBJS = $(SRCS:.cpp=.o)

run_tests: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

test: run_tests
	./run_tests

clean:
	rm -f $(OBJS) run_tests
