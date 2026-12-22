#include "whatever.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    int a = 2, b = 3;
    ::swap(a, b);
    assert(a == 3 && b == 2);
    assert(::min(a, b) == 2 && ::max(a, b) == 3);
    int equal = 2;
    assert(&::min(b, equal) == &equal);
    assert(&::max(b, equal) == &equal);
    std::string c = "chaine1", d = "chaine2";
    ::swap(c, d);
    assert(c == "chaine2" && d == "chaine1");
    assert(::min(c, d) == "chaine1" && ::max(c, d) == "chaine2");
    std::cout << "ex00: all tests passed" << std::endl;
}
