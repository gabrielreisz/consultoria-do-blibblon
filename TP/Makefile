CXX ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra
CPPFLAGS = -Iinclude
SOURCES = $(wildcard src/*.cpp)
OBJECTS = $(patsubst src/%.cpp,obj/%.o,$(SOURCES))

all: bin/tp2.out

bin/tp2.out: $(OBJECTS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@

obj/%.o: src/%.cpp $(wildcard include/*.h)
	@mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f obj/*.o bin/tp2.out

.PHONY: all clean
