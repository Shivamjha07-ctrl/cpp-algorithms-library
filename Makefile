CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Itemplates

.PHONY: test clean

test: bin/test_cp_library
	./bin/test_cp_library

bin/test_cp_library: tests/test_cp_library.cpp templates/*.hpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/test_cp_library.cpp -o bin/test_cp_library

clean:
	rm -rf bin
