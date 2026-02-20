#pragma once

constexpr char FILENAME[] = "buffer";
constexpr int BLOCK_SIZE = 4096;

// Attaches existing memory block or creates a new one
void* attach_memory_block(const char* filename, int block_size);
// Removes memory block from the process 
bool detach_memory_block(void* block);
// Removes the memory block entirely
bool remove_memory_block(const char* filename);

