#include "spsc.h"
#include <vector>
#include <iostream>

int main() {
    container<int, 8> c;
    std::cout << c.try_push(5);
    std::cout << c.try_push(3);
    std::cout << c.try_push(2);
    std::cout << c.try_push(10);
    std::cout << c.try_push(100);
    std::cout << c.try_push(5);
    std::cout << c.try_push(5);
    std::cout << c.try_push(5);
    std::cout << c.try_push(5);


    std::cout << "\n";
    c.dump();

    return 0;

}