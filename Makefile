CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude

.PHONY: all test clean
all: build/quickbite

build:
	mkdir -p build

build/quickbite: src/quickbite.cpp src/main.cpp include/quickbite.hpp | build
	$(CXX) $(CXXFLAGS) src/quickbite.cpp src/main.cpp -o $@

build/quickbite_test: src/quickbite.cpp tests/test.cpp include/quickbite.hpp | build
	$(CXX) $(CXXFLAGS) src/quickbite.cpp tests/test.cpp -o $@

test: build/quickbite_test
	./build/quickbite_test

clean:
	rm -rf build
