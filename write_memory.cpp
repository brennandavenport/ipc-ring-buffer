#include <iostream>
#include <string>

#include "shared_memory.hpp"

int main() {
  // Create and write to memory 
  char *block = attach_memory_block(FILENAME, BLOCK_SIZE);
  if (block == NULL) {
    std::cerr << "ERROR: Could not attach to the block\n";
    return -1;
  }

  // Capture Message
  std::cout << "Enter Message to be shared to other file: ";
  std::string message; 
  std::getline(std::cin, message);

  // Write the message to the block
  std::cout << "Your Message: " << message << '\n';
  strncpy(block, message.c_str(), BLOCK_SIZE);

  detach_memory_block(block);

  return 0;
}
