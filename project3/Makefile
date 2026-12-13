CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJS = main.o lab.o recursion.o iterative.o

recursionlab: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp recursion.h iterative.h lab.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) recursionlab

.PHONY: clean
