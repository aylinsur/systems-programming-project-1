CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJS = main.o analyzer.o

project1: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp analyzer.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) project1

.PHONY: clean
