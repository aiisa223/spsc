//
// Created by 00ali on 1/28/2026.
//

#include "spsc.h"

const std::vector<int>& spsc::getBuffer() const { // getter function
    return buffer;
}

void spsc::allocate(int len){
spsc::getBuffer();
    if (len < 2) {
        len = 2;
    }
    buffer.assign(len, 0);
}

const bool spsc::TryPush(const int value) {

    /*const int next_write{write_idx+1 % length};

    if (next_write == read_idx) {
        return false;
    } */
    buffer[write_idx] = value;
    //write_idx = next_write;
    ++write_idx;
    return true;
}