#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#include "shared_memory.hpp"
#include "producer.hpp"

int main() {
  // Create and write to memory 
  try {
    Producer<int> producer(FILENAME, 1024);
        
    std::cout << "Producer Size: " << producer.size_approx() << std::endl;

    for (int i = 0; i < 100; i++) {
        while (!producer.enqueue(i)) {
            std::cerr << "FAILED TO ENQUEUE" << std::flush;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    std::cout << "Producer Size: " << producer.size_approx() << std::endl;
    
    std::cout << "Press enter to shutdown producer..." << std::endl;
    std::cin.get();
      
  } catch (std::exception& e) {
      std::cerr << "Producer error: " << e.what() << std::endl;
  }
  
  return 0;
}
