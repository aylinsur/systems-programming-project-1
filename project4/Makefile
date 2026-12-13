CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
OBJS = main.o menu.o student.o

studentrecords: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp student.h menu.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) studentrecords students.txt

.PHONY: clean
