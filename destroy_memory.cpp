#include <iostream>

#include "shared_memory.hpp"

int main() {
  if (remove_memory_block(FILENAME)) {
    std::cout << "Successfully removed memory block\n";
    return 0;
  }
  std::cerr << "ERROR: failed to remove_memory_block\n";
  return -1;
}
