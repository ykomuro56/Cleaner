CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra
CXXFLAGS += -isystem $(shell brew --prefix raylib)/include
LDLIBS = $(shell pkg-config --libs raylib)

TARGET = Cleaner
SRCS = main.cpp Physics.cpp Game.cpp Stage.cpp Render.cpp
HEADERS = Types.hpp Physics.hpp Game.hpp Stage.hpp Render.hpp

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDLIBS) -o $(TARGET)

.PHONY: run clean

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
