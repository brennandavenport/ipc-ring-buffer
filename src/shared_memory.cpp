#include <iostream>
#include <cstddef>
#include <sys/ipc.h>
#include <sys/shm.h>

#include "shared_memory.hpp"

constexpr int IPC_RESULT_ERROR = -1; 

// helper function to create the block 
static int get_shared_block(const char* filename, int block_size) {
  key_t key; 

  // create key
  key = ftok(filename, 0);
  if (key == IPC_RESULT_ERROR) {
    std::cerr << "Error: Could not create key from file\n";
    return IPC_RESULT_ERROR;
  }
  
  // create memory block 
  return shmget(key, block_size, 0644 | IPC_CREAT);
}

// Attaches existing memory block or creates a new one
void* attach_memory_block(const char* filename, int block_size) {
  int shared_block_id = get_shared_block(filename, block_size);

  if (shared_block_id == IPC_RESULT_ERROR) {
    std::cerr << "Could not get block id\n";
    return NULL;
  }

  void* shmaddr = shmat(shared_block_id, NULL, 0);
  if (shmaddr == (void*) IPC_RESULT_ERROR) {
    std::cerr << "Could not get address for shared memory\n";
    return NULL;
  }
  // type cast to char -> deprecated
  //char* data = static_cast<char*>(shmaddr);
  return shmaddr;
}

// Removes memory block from the process 
bool detach_memory_block(void* block) {
  return (shmdt(block) != IPC_RESULT_ERROR);
}

// Removes the memory block entirely
bool remove_memory_block(const char* filename) {
  int shared_block_id = get_shared_block(filename, 0);

  if (shared_block_id == IPC_RESULT_ERROR) {
    return false;
  } 
  
  return (shmctl(shared_block_id, IPC_RMID, NULL) != IPC_RESULT_ERROR);
}







