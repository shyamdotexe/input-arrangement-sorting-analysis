// TEMP TEST ONLY
#include <iostream>
#include "data_generator.h"

int main() {
    auto data = generateRandom(10);
    for (int x : data)
        std::cout << x << " ";
}
