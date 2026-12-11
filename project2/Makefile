CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJS = main.o textstat.o

textstat: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp textstat.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) textstat

.PHONY: clean
