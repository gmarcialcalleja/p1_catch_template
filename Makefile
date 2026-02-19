N:=5


main:
	g++ -Wall -Werror  -g -std=c++20 -o ./out src/main.cpp src/GatorAVL.cpp
	./out

val:
	valgrind --leak-check=full  ./out


tests:
	g++ -std=c++14 -Werror -Wuninitialized -o build/test_io src/main.cpp src/GatorAVL.cpp  
	build/test_io < test-io/input-files/$(N).txt > test-io/output-files/$(N).txt  
	diff -w test-io/expected-output-files/$(N).txt test-io/output-files/$(N).txt
