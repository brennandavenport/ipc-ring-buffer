#pragma once

#include <iostream>
#include <atomic>
#include <cstdint>
#include <thread>
#include <chrono>

#include "shared_memory.hpp"

template <typename T>
class Consumer {
private:
    struct RingBuffer {
        static constexpr uint32_t MAGIC = 0xDEADBEEF;
        std::atomic<uint32_t> magic;
        std::atomic<uint64_t> head;
        std::atomic<uint64_t> tail;
        uint64_t capacity;
    };

    const char* filename;
    int shared_memory_id;
    void* shared_memory_base;
    RingBuffer* ring;
    T* data;

public:
    Consumer(const char* fn, uint64_t capacity) : filename(fn) {
        // integer overflow if capacity is max 
        uint64_t total_capacity = sizeof(RingBuffer) + capacity;

        // create shared memory 
        shared_memory_base = attach_memory_block(filename, total_capacity);

        if (shared_memory_base == NULL) {
            throw std::runtime_error("Error: Could not attach to the block");
        }

        ring = reinterpret_cast<RingBuffer*>(shared_memory_base);
        data = reinterpret_cast<T*>(shared_memory_base) + sizeof(RingBuffer);

        // validate initialization
        if (ring->magic.load(std::memory_order_acquire) != RingBuffer::MAGIC) {
            throw std::runtime_error("Shared memory not initialized yet");
        }

        std::cout << "Consumer: Attached to shared memory\n";
    }

    bool dequeue(T& item) {
        size_t head = ring->head.load(std::memory_order_relaxed);

        if (head == ring->tail.load(std::memory_order_acquire)) {
            return false; // queue empty
        }

        item = data[head];
        ring->head.store((head + 1) % ring->capacity, std::memory_order_release);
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

    ~Consumer() {
        detach_memory_block(shared_memory_base);
    }
};








