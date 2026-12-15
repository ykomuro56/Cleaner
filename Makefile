CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra
CXXFLAGS += -isystem $(shell brew --prefix raylib)/include
CXXFLAGS += -Iinclude
LDLIBS = $(shell pkg-config --libs raylib)

TARGET = Cleaner
SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.hpp)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDLIBS) -o $(TARGET)

.PHONY: run clean

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
