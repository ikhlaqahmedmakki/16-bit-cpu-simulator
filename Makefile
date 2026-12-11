CXX = g++
CXXFLAGS = -O2 -Wall -std=c++17 -Isrc

all: bin/simulator bin/test_cpu

bin/simulator: src/cpu.cpp src/main.cpp
	if not exist bin mkdir bin
	$(CXX) $(CXXFLAGS) src/cpu.cpp src/main.cpp -o bin/simulator

bin/test_cpu: src/cpu.cpp tests/test_cpu.cpp
	if not exist bin mkdir bin
	$(CXX) $(CXXFLAGS) src/cpu.cpp tests/test_cpu.cpp -o bin/test_cpu

test: bin/test_cpu
	bin/test_cpu

run: bin/simulator
	bin/simulator

clean:
	if exist bin rmdir /s /q bin
