#=================================================================
# Makefile LOUANN LE GUYADER ID4B
#=================================================================

CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17

maze: main.o maze.o
	$(CXX) $^ -o $@

main.o: main.cpp maze.h
	$(CXX) $(CXXFLAGS) -c $<

maze.o: maze.cpp maze.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o maze