#include "spsc.h"
#include <iostream>

int main() {

    spsc buf;
    buf.allocate(5);
    buf.TryPush(3);
    buf.TryPush(5);
    buf.TryPush(2);
    buf.TryPush(2);
    buf.TryPush(2);
    for (auto v : buf.getBuffer()) {
        std::cout << v;
    }



    return 0;

}