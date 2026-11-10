# Bien dich: make        Chay: ./dh        Don dep: make clean
# Yeu cau: Linux hoac macOS (thu vien PRNG dung getrandom), g++ ho tro C++14.

CXX      ?= g++
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS := -I lib/fips202 -MMD -MP

BUILD := build
TARGET := dh

SRCS := main.cpp bigint.cpp random.cpp prime.cpp dh.cpp
# fips202.c duoc bien dich bang trinh bien dich C++, giong Makefile mau cua giang vien.
LIB_SRCS := lib/fips202/prng.cpp lib/fips202/fips202.c
OBJS := $(SRCS:%.cpp=$(BUILD)/%.o) $(BUILD)/prng.o $(BUILD)/fips202.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/prng.o: lib/fips202/prng.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/fips202.o: lib/fips202/fips202.c | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(OBJS:.o=.d)
