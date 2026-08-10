CXX = g++
CXXFLAGS = -std=c++11 -I. -I../src

# Use actual source code and mocks
SRCS = test_adf4350.cpp mocks.cpp ../src/adf4350.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = run_tests

test: $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(OBJS) $(TARGET) adf4350_public.h

test_adf4350.o: test_adf4350.cpp adf4350_public.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

adf4350_public.h: ../src/adf4350.h
	sed 's/private:/public:/g' $< > $@

# Provide dummy headers to prevent issues during testing.
# Here we avoid redefinition error by ignoring the original sweep_array.h which has duplicate names
../src/adf4350.o: ../src/adf4350.cpp
	sed 's/#include "sweep_array.h"/byte sweepArr[128][6][5] = {0};/g' ../src/adf4350.cpp | sed 's/#include <sweep_array.h>/byte sweepArr[128][6][5] = {0};/g' > adf4350_test_patched.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ adf4350_test_patched.cpp
	rm adf4350_test_patched.cpp
