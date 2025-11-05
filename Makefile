# Compiler
CXX = g++
CXXFLAGS = -Wall -std=c++17

all: main	# target

# Links main.o and calculator.o to main
main: main.o calculator.o
	$(CXX) $(CXXFLAGS) -o main main.o calculator.o	#

# Compile main.cpp into main.o
main.o: main.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Compile calculator.cpp into calculator.o
calculator.o: calculator.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c calculator.cpp

# Clean up files
clean:
	rm -f *.o main
