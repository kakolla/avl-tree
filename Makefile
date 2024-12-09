CXX := g++
CXXFLAGS := -g -Wall -I.. -I. --std=c++11


all:  floorplan

floorplan: floorplan.o
	$(CXX) $(CXXFLAGS) $^ -o $@

floorplan.o: floorplan.cpp avlbst.h bst.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -rf floorplan