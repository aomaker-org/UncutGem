CXX = g++
CXXFLAGS = -I. -I../src -DCONFIG_IDF_TARGET_ESP32 -g

SRCS = main.cpp Arduino.cpp test_adf4350.cpp test_adf4350_source.cpp
OBJS = main.o Arduino.o test_adf4350.o test_adf4350_source.o

all: test

test: $(OBJS)
	$(CXX) -o run_tests $(OBJS)
	./run_tests

test_adf4350_source.cpp: ../src/adf4350.cpp
	# include original file but adapt include paths for local testing
	sed -e 's/<ADF4350.h>/"adf4350.h"/' -e 's/"adf4350.h"/"adf4350.h"/' -e 's/<sweep_array.h>/"test_sweep_array.h"/' ../src/adf4350.cpp > test_adf4350_source.cpp

test_sweep_array.h: ../src/sweep_array.h
	# Fix duplicate definition in original file
	echo '#pragma once' > test_sweep_array.h
	sed -e '0,/sweepArr1_2/! s/sweepArr1_2\[/sweepArr1_2_duplicate\[/' ../src/sweep_array.h >> test_sweep_array.h

test_adf4350.o: test_adf4350.cpp
	$(CXX) $(CXXFLAGS) -c -o test_adf4350.o test_adf4350.cpp

test_adf4350_source.o: test_adf4350_source.cpp test_sweep_array.h
	$(CXX) $(CXXFLAGS) -c -o test_adf4350_source.o test_adf4350_source.cpp

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c -o main.o main.cpp

Arduino.o: Arduino.cpp
	$(CXX) $(CXXFLAGS) -c -o Arduino.o Arduino.cpp

clean:
	rm -f $(OBJS) run_tests test_adf4350_source.cpp test_sweep_array.h
