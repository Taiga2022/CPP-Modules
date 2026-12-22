#include "iter.hpp"
#include <cassert>
#include <iostream>
#include <string>

template <typename T>
void increment(T& value) { ++value; }

void append(std::string& value) { value += "!"; }
void check(const int& value) { assert(value > 0); }

int main() {
    int numbers[] = {1, 2, 3};
    ::iter(numbers, 3, increment<int>);
    assert(numbers[0] == 2 && numbers[1] == 3 && numbers[2] == 4);
    ::iter(numbers, 3, check);
    const int constants[] = {1, 2};
    ::iter(constants, 2, check);
    ::iter(numbers, 0, increment<int>);
    assert(numbers[0] == 2);
    std::string words[] = {"hello", "world"};
    ::iter(words, 2, append);
    assert(words[0] == "hello!" && words[1] == "world!");
    std::cout << "ex01: all tests passed" << std::endl;
}
