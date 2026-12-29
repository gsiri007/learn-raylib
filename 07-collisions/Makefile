CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic 
LDFLAGS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
TARGET   := main
SRC      := main.cpp Player.cpp Enemy.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
