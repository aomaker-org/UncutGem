CXX = g++
CXXFLAGS = -std=c++11 -I. -I../src

SRCS = test_adf4350_get_avg_adc.cpp mock_arduino.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = run_tests

all: $(TARGET)

$(TARGET): $(OBJS) ../src/adf4350_test.o
	$(CXX) $(CXXFLAGS) -o $@ $^

../src/adf4350_test.o: ../src/adf4350.cpp
	sed -e '669s/byte sweepArr1_2/byte sweepArr1_3/' ../src/sweep_array.h > sweep_array_test.h
	sed -e 's/#include <sweep_array.h>/#include "sweep_array_test.h"/' -e 's/#include <ADF4350.h>/#include "adf4350.h"/' ../src/adf4350.cpp > adf4350_test.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ adf4350_test.cpp

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) ../src/adf4350_test.o adf4350_test.cpp sweep_array_test.h
