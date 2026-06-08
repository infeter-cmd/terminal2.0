CXX = g++
CXXFLAGS = -std=c++20 -Wall -g

TARGET = term

INCLUDE_DIR = -I./src/terminal_lib

NAMES = terminal.hpp directory.hpp entry.hpp multi_line_file.hpp \
postponed_file.hpp single_line_file.hpp token.hpp

SRCS = $(INCLUDE_DIR / NAMES)

OBJS = $(SRCS:.hpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS) main.o
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJS): %.o: %.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: ./src/terminal/src/main.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIR) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) main.o


.PHONY: all clean