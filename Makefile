CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -O2
TARGET = streetlight_app
SRC = Source_Code/main.cpp
HEADERS = Source_Code/Streetlight.h Source_Code/Stack.h Source_Code/Queue.h Source_Code/LinkedList.h Source_Code/BST.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

demo: $(TARGET)
	./$(TARGET) < Tests/sample_demo_input.txt

clean:
	rm -f $(TARGET) *.o

.PHONY: all run demo clean
