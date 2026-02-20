#include <iostream>
#include <thread>
#include <chrono>

#include "shared_memory.hpp"
#include "consumer.hpp"

int main() {
    Consumer<int> consumer(FILENAME, 1024);

    int item;
    while(true) {
        if (consumer.dequeue(item)) {
            std::cout << "Item: " << item << "\n";
        } else {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    return 0;
}
