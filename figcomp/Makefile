all: main

main: main.cpp
	g++ -o figcomp main.cpp chars.cpp TinyPng.a -Wall -Wextra -g -std=c++23

tinypng: TinyPng/* TinyPng.a
	g++ -c TinyPng/TinyPngOut.cpp -o tpng.o -O3
	ar rvs TinyPng.a tpng.o
	rm -v tpng.o

clean:
	rm -v TinyPng.a