# Description
This repo builds two different files and communicates from one to another
via shared memmory (IPC) using Lock-Free Ring Buffers

## List available presets
### List configure presets
cmake --list-presets

### List build presets
cmake --build --list-presets

### List test presets
ctest --list-presets

## Using presets
### Configure
cmake --preset debug

### Build
cmake --build --preset build-debug

### Test
ctest --preset test-debug

## To run:
./build/<ExeName>

### Usage of the program so far
Communicate throught IPC with a char* block 
NOT THREAD SAFE!
Be sure to run DestroyMemory at the end to avoid memory leak

## Example Usage
brennandavenport@s172-20-125-h93 ipc-ring-buffer % ./build/WriteMemory 
Enter Message to be shared to other file: Hey IPC :)
Your Message: Hey IPC :)

brennandavenport@s172-20-125-h93 ipc-ring-buffer % ./build/ReadMemory
Contents of block: Hey IPC :)

brennandavenport@s172-20-125-h93 ipc-ring-buffer % ./build/WriteMemory 
Enter Message to be shared to other file: Nice to meet you 
Your Message: Nice to meet you

brennandavenport@s172-20-125-h93 ipc-ring-buffer % ./build/ReadMemory 
Contents of block: Nice to meet you

brennandavenport@s172-20-125-h93 ipc-ring-buffer % ./build/DestroyMemory 
Successfully removed memory block


#### Notes to self 
This shared memory is owned by the kernel so it will persist beyond the life 
of our process, until we call DestroyMemory
The buffer file **does not** contain the contents of the file rather it is just 
used as a key gen for *ftok*
Currently the WriteMemory program will overwrite any things in the shared memory
block (given a new message to write to the block)

Here is the process to create shared memory (the names suck)
- "buffer" -> *ftok* -> key_t key 
- key -> *shmget* -> block_id
- block_id -> *shmad* -> ptr
