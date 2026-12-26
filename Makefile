CC ?= gcc
CXX ?= g++

COMMON := -Wall \
		  -Wextra \
		  -Wconversion \
		  -pedantic \
		  -fsanitize=address,undefined \
		  -DCKEYBOARD_IMPLEMENTATION

SRC := src/ckeyboard.h

all: build_c build_cpp build_tester

build_c:
	$(CC) $(COMMON) -c -std=c99 $(SRC)

build_cpp:
	$(CXX) $(COMMON) -c -std=c++11 $(SRC)

build_tester:
	cd ./tests && $(CC) -Wall -Wextra -fsanitize=address,undefined tester.c -o tester
