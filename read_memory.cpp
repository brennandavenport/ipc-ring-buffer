#include <iostream>

#include "shared_memory.hpp"

int main() {
  char *block = attach_memory_block(FILENAME, BLOCK_SIZE);
  if (block == NULL) {
    std::cerr << "ERROR: Could not connect to memory block\n";
    return -1;
  }

  std::cout << "Contents of block: " << block << '\n';

  detach_memory_block(block);

  return 0;
}
