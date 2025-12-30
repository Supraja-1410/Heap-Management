#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEAP_SIZE 1024  // Total heap size

// Structure for a memory block
typedef struct Block {
    size_t size;    // Size of the block
    int free;       // 1 if free, 0 if allocated
    struct Block* next;
} Block;

char heap[HEAP_SIZE];  // Simulated heap memory
Block* freeList = (Block*)heap;  // Pointer to the free list

// Function to initialize the heap
void initializeHeap() {
    freeList->size = HEAP_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = NULL;
}

// Function to find the nearest power of 2 (greater than or equal to 'n')
size_t nextPowerOf2(size_t n) {
    size_t power = 1;
    while (power < n) power *= 2;
    return power;
}

// Function to split a large block into two buddies
void splitBlock(Block* block, size_t requestedSize) {
    while (block->size / 2 >= requestedSize + sizeof(Block)) {
        size_t newSize = block->size / 2;
        
        Block* buddy = (Block*)((char*)block + newSize + sizeof(Block));
        buddy->size = newSize;
        buddy->free = 1;
        buddy->next = block->next;

        block->size = newSize;
        block->next = buddy;
    }
}

// Function to allocate memory using buddy system
void* allocate(size_t size) {
    size = nextPowerOf2(size);  // Ensure power-of-2 allocation

    Block* curr = freeList;
    Block* prev = NULL;

    while (curr) {
        if (curr->free && curr->size >= size) {
            splitBlock(curr, size);  // Split if needed
            curr->free = 0;
            return (char*)curr + sizeof(Block);
        }
        prev = curr;
        curr = curr->next;
    }
    return NULL;  // No suitable block found
}

// Function to merge adjacent free buddies
void mergeBuddies() {
    Block* curr = freeList;
    while (curr && curr->next) {
        if (curr->free && curr->next->free && curr->size == curr->next->size) {
            curr->size += curr->next->size + sizeof(Block);
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

// Function to free allocated memory
void free_memory(void* ptr) {
    if (!ptr) return;

    Block* block = (Block*)((char*)ptr - sizeof(Block));
    block->free = 1;
    mergeBuddies();  // Attempt to merge free buddies
}

// Function to display heap structure
void displayHeap() {
    Block* curr = freeList;
    printf("\nHeap Status:\n");
    while (curr) {
        printf("Block at %p | Size: %zu | Free: %d\n", (void*)curr, curr->size, curr->free);
        curr = curr->next;
    }
    printf("\n");
}

// Driver function to test Buddy Memory Allocation
int main() {
    initializeHeap();
    displayHeap();

    void* p1 = allocate(200);
    displayHeap();

    void* p2 = allocate(100);
    displayHeap();

    free_memory(p1);
    displayHeap();

    free_memory(p2);
    displayHeap();

    return 0;
}