CC ?= gcc
CXX ?= g++

COMMON := -Wall -Wextra -pedantic -DCKEY_IMPLEMENTATION -c
SRC := src/ckeyboard.h

all: build_c build_cpp

build_c:
	$(CC) $(COMMON) -std=c99 $(SRC)

build_cpp:
	$(CXX) $(COMMON) -std=c++11 $(SRC)
