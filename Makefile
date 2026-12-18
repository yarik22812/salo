CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
TARGET = tableCipher
SRCS = main.cpp TableCipher.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp TableCipher.h
	$(CXX) $(CXXFLAGS) -c main.cpp

TableCipher.o: TableCipher.cpp TableCipher.h
	$(CXX) $(CXXFLAGS) -c TableCipher.cpp

clean:
	rm -f $(OBJS) $(TARGET)
