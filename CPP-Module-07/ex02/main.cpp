#include "Array.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    Array<int> empty;
    assert(empty.size() == 0);
    try { empty[0]; assert(false); } catch (const std::exception&) {}
    Array<int> numbers(3);
    assert(numbers.size() == 3 && numbers[0] == 0 && numbers[2] == 0);
    numbers[0] = 42;
    Array<int> copy(numbers);
    copy[0] = 7;
    assert(numbers[0] == 42 && copy[0] == 7);
    Array<int> assigned;
    assigned = numbers;
    numbers[0] = 9;
    assert(assigned[0] == 42);
    Array<int>& alias = assigned;
    assigned = alias;
    assert(assigned[0] == 42);
    const Array<int>& constant = assigned;
    assert(constant[0] == 42 && constant.size() == 3);
    try { constant[3]; assert(false); } catch (const std::exception&) {}
    try { numbers[static_cast<unsigned int>(-1)]; assert(false); }
    catch (const std::exception&) {}
    assigned = empty;
    assert(assigned.size() == 0);
    Array<std::string> strings(1);
    strings[0] = "hello";
    Array<std::string> stringsCopy(strings);
    strings[0] = "changed";
    assert(stringsCopy[0] == "hello");
    std::cout << "ex02: all tests passed" << std::endl;
}
