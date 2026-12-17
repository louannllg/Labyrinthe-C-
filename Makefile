#=================================================================
# Makefile LOUANN LE GUYADER ID4B
#=================================================================

CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17

maze: main.o maze.o agent.o
	$(CXX) $^ -o $@

main.o: main.cpp maze.h agent.h
	$(CXX) $(CXXFLAGS) -c $<

maze.o: maze.cpp maze.h agent.h
	$(CXX) $(CXXFLAGS) -c $<

agent.o: agent.cpp agent.h maze.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o maze