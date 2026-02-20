#pragma once

#include <iostream>
#include <atomic>
#include <cstdint>
#include <thread>
#include <chrono>

#include "shared_memory.hpp"

template <typename T>
class Producer {
private:
    struct RingBuffer {
        static constexpr uint32_t MAGIC = 0xDEADBEEF;
        std::atomic<uint32_t> magic{0};
        std::atomic<uint64_t> head{0};
        std::atomic<uint64_t> tail{0};
        uint64_t capacity;
    };

    const char* filename;
    int shared_memory_id;
    void* shared_memory_base;
    RingBuffer* ring;
    T* data;

public:
    Producer(const char* fn, uint64_t capacity) : filename(fn) {
        // integer overflow if capacity is max 
        uint64_t total_capacity = sizeof(RingBuffer) + capacity;

        // create shared memory 
        shared_memory_base = attach_memory_block(filename, total_capacity);

        if (shared_memory_base == NULL) {
            throw std::runtime_error("Error: Could not attach to the block");
        }

        ring = reinterpret_cast<RingBuffer*>(shared_memory_base);
        data = reinterpret_cast<T*>(shared_memory_base) + sizeof(RingBuffer);

        ring->capacity = capacity;
        ring->head.store(0, std::memory_order_relaxed);
        ring->tail.store(0, std::memory_order_relaxed);

        // signal to other consumers the ring buffer is ready
        ring->magic.store(RingBuffer::MAGIC, std::memory_order_release);

        std::cout << "Producer: Created shared memory and initialized ring buffer\n";
    }

    bool enqueue(T& item) {
        std::cout << "Enqueueing Item...\n";
        size_t tail = ring->tail.load(std::memory_order_relaxed);
        size_t next_tail = (tail + 1) % ring->capacity;

        if (next_tail == ring->head.load(std::memory_order_acquire)) {
            return false; // queue full
        }
        
        data[tail] = item;
        ring->tail.store(next_tail, std::memory_order_release);
        return true;
    }
    
    size_t size_approx() const {
        size_t head = ring->head.load(std::memory_order_acquire);
        size_t tail = ring->tail.load(std::memory_order_acquire);

        if (tail >= head) {
            return tail - head;
        } else {
            return ring->capacity - head + tail;
        }
    }

    bool empty() const {
        return size_approx() == 0;
    }

    bool full() const {
        return size_approx() >= ring->capacity - 1;
    }

    ~Producer() {
        detach_memory_block(shared_memory_base); 

        if (remove_memory_block(filename)) {
            std::cout << "Successfully removed memory block\n";
        } else {
            std::cerr << "ERROR: failed to remove_memory_block\n";
        }
    }
};


