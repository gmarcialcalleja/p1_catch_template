main:
	g++ -Wall -Werror  -g -std=c++20 -o ./out src/main.cpp src/GatorAVL.cpp
	./out

val:
	valgrind --leak-check=full  ./out