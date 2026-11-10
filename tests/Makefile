# Chay toan bo kiem thu: make        (tu thu muc tests/, tren Linux hoac WSL)
# Can Python 3 va sympy.

SRC      := ../project_01_source
CXX      ?= g++
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS := -I $(SRC) -I $(SRC)/lib/fips202

MODULES := $(SRC)/bigint.cpp $(SRC)/random.cpp $(SRC)/prime.cpp $(SRC)/dh.cpp \
           $(SRC)/lib/fips202/prng.cpp $(SRC)/lib/fips202/fips202.c

.PHONY: all test clean

all: test

harness: harness.cpp $(MODULES) $(wildcard $(SRC)/*.h)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) harness.cpp $(MODULES) -o $@

test: harness
	$(MAKE) -C $(SRC)
	python3 diff_test.py ./harness $(SRC)/dh

clean:
	rm -f harness
