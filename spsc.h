#pragma once

#include <vector>

class spsc {
private:
    int read_idx{}; // next occupied slot where consumer gets value
    int write_idx{}; // next free slot where producer will store a value
    int length{};

    std::vector<int> buffer;

public:

    const std::vector<int>& getBuffer() const;


    void  allocate(int len);
    // sizes the vector once



    [[nodiscard]] const bool  TryPush(const int value);
    // returns false if full, returns true if it

    [[nodiscard]] bool  TryPop(std::vector<int> &output);


};