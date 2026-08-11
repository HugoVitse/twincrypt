SRC = $(filter-out src/main.c, $(wildcard src/*.c))

twindrill-dev:
	mkdir -p build
	gcc -Wall -Wextra -ggdb src/*.c -o ./build/twindrill -I./include
	valgrind --leak-check=full ./build/twindrill
	gcc -ggdb tests/*.c $(SRC) -I./include -o ./build/tests
