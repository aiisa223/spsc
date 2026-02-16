#pragma once

#include <memory>
#include <cstddef>
#include <new>  // std::construct_at, std::destroy_at
#include <type_traits>
#include <utility>
#include <atomic>
#include <iostream>

// size is max amount of storable data objects, not byte capacity for reference

template <class T, std::size_t Size>

class container {

    static_assert(std::atomic<size_t>::is_always_lock_free, "atomic<size_t> is not always lock free on your platform");
    static_assert(Size >=2, "size must be greater than or equal to 2");
    static_assert((Size & (Size - 1)) == 0, "size must be a power of 2");


public:
    container() = default;
    container(const container&) = delete;
    container& operator=(const container&) = delete;

    ~container() {
        drain_unsafe();
    }


    // constructed in place
    template<class... Args> // function template that cna accept any # of arguments of any types
    bool try_push(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args...>) {
        const auto w{write_.load(std::memory_order_relaxed)};
        const auto r{read_.load(std::memory_order_acquire)};
        const auto nw{next(w)};

        if (nw == r) {
            return false; // container full
        }

        std::construct_at(slot(w), std::forward<Args>(args)...); // moves when possible, copies when needed
        write_.store(nw, std::memory_order_release); // update write
        return true;
    }

    bool try_pop(T& out) noexcept(std::is_nothrow_move_assignable_v<T> || std::is_nothrow_copy_assignable_v<T>) {
        const auto r{read_.load(std::memory_order_relaxed)};
        const auto w{write_.load(std::memory_order_acquire)};

        if ( r == w) {
            return false; // container empty
        }

        T& obj = *slot(r);
        out = std::move(&obj); // move to our output (changed this to reference, not copy)
        std::destroy_at(&obj); // destructs the reference //TODO: see if i can do this and also free the underlying memory

        read_.store(next(r), std::memory_order_release);
        return true;
    }

    void dump()  {
        const auto r{read_.load(std::memory_order_relaxed)};
        const auto w{write_.load(std::memory_order_relaxed)};

        std::size_t i{r};
        while (i != w) {
            std::cout << *slot(i) << ' ';
            i = next(i);
        }
        std::cout << "\n";
    }

private:

    alignas(64) std::atomic<size_t> read_{}; // read cache line
    alignas(64) std::atomic<size_t> write_{}; // write cache line
    //TODO: make this architecture dependant

    // allocates raw memory for an array large enough to hold Size amt of T objects. alignas is to prevent reinterpret cast
    alignas(T) std::byte storage_[sizeof(T) * Size];
    static constexpr std::size_t mask_{Size-1};

    static constexpr std::size_t next(const std::size_t i) noexcept {
        return (i + 1) & mask_;
    }

    T* slot(const std::size_t i) noexcept { // turns bytes at [i] into a ptr to T type  at that slot
        return std::launder(reinterpret_cast<T*>(storage_ + i * sizeof(T)));
    }

    void drain_unsafe() noexcept {
        auto r{read_.load(std::memory_order_relaxed)};
        const auto w{write_.load(std::memory_order_relaxed)};

        while (r != w) {
            std::destroy_at(slot(r));
            r = next(r);
        }

        read_.store(w, std::memory_order_relaxed);
    }




};