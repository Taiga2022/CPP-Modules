#include "identify.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    for (int i = 0; i < 10; ++i) {
        Base* object = generate();
        std::cout << "Pointer: ";
        identify(object);
        std::cout << "Reference: ";
        identify(*object);
        delete object;
    }
    return 0;
}
