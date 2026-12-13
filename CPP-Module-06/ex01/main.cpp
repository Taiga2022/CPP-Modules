#include "Serializer.hpp"
#include <iostream>

int main() {
    Data data;
    data.number = 42;
    data.text = "serialization";
    uintptr_t raw = Serializer::serialize(&data);
    Data* restored = Serializer::deserialize(raw);
    std::cout << "Original: " << &data << "\nRestored: " << restored << '\n';
    if (restored != &data) {
        std::cout << "Pointer comparison failed" << std::endl;
        return 1;
    }
    std::cout << "Pointer comparison succeeded: " << restored->number << ", " << restored->text << std::endl;
    return 0;
}
