#pragma once

#include <vector>

class spsc {
private:
    int read_idx{}; // next occupied slot where consumer gets value
    int write_idx{}; // next free slot where producer will store a value
    int length{};

    std::vector<int> buffer;

public:

    [[nodiscard]] const std::vector<int>& getBuffer() const;


    void  allocate(int len);
    // sizes the vector once



    [[nodiscard]]  bool TryPush(const int value);
    // returns false if full, returns true if it pushes successfully

    [[nodiscard]] bool TryPop(int &output);


};