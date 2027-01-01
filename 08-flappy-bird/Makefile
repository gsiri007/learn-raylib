CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -g
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
TARGET   := main
SRC      := main.cpp Bird.cpp Barrier.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
