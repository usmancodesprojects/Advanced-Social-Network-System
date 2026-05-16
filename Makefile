CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I./include
TARGET   = sociallink
SRC      = src/main.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
