CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
TARGET = modAlpha
SRCS = main.cpp modAlphaCipher.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c main.cpp

modAlphaCipher.o: modAlphaCipher.cpp modAlphaCipher.h
	$(CXX) $(CXXFLAGS) -c modAlphaCipher.cpp

clean:
	rm -f $(OBJS) $(TARGET)
