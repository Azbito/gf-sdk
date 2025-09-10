TARGET = gf-sdk.dll
CXX = g++
CC = gcc
CXXFLAGS = -Wall -O2 -std=c++23 -fPIC -static-libgcc -static-libstdc++
INCLUDES = -I./include -I./libs/lua/include
LIBS = ./libs/lua/bin/liblua.a -lm -lstdc++ -static

SRCS = $(wildcard src/*.cpp)
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -shared -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean