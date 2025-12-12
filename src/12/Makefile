CXX = g++
CXXFLAGS = -std=c++17 -O2
TARGET = solution
SRC = solution.cpp
INPUT = input.txt

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) < $(INPUT)

clean:
	rm -f $(TARGET)
