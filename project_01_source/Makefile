# Bien dich: make        Chay: ./dh        Don dep: make clean
# Yeu cau: Linux (thu vien PRNG dung getrandom), g++ ho tro C++14.
# Khong co make thi dung lenh tuong duong: g++ -std=c++14 -O2 *.cpp -o dh

CXX      ?= g++
CXXFLAGS := -std=c++14 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS := -MMD -MP

BUILD := build
TARGET := dh

# prng_lib.cpp gom thu vien PRNG cua giang vien trong lib/fips202/.
SRCS := main.cpp bigint.cpp random.cpp prime.cpp dh.cpp prng_lib.cpp
OBJS := $(SRCS:%.cpp=$(BUILD)/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(OBJS:.o=.d)
