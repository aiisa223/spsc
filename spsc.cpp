//
// Created by 00ali on 1/28/2026.
//

#include "spsc.h"

const std::vector<int>& spsc::getBuffer() const { // getter function
    return buffer;
}

void spsc::allocate(int len){
    if (len < 2) {
        len = 2;
    }
    buffer.assign(len, 0);
    length = len;
    read_idx = 0;
    write_idx = 0;
}

 bool spsc::TryPush(const int value) {

     auto next_write{(write_idx + 1) % length};

    if (next_write == read_idx) {
        return false;
    }
    buffer[write_idx] = value;
    write_idx = next_write;
    return true;
}

bool spsc::TryPop(int &output){
if (read_idx == write_idx) {
    return false; // empty buffer
}
    output = buffer[read_idx];
    read_idx = (read_idx + 1) % length;
    return true;
}