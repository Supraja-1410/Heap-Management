#include <stdio.h>
#include <stdlib.h>

#define HEAP_SIZE 2048

char HeapMemory[HEAP_SIZE]; // Simulated heap memory

// Metadata structure for memory blocks
typedef struct metadata_tag 
{
    int size;
    int free; // 1 if free, 0 if allocated
    struct metadata_tag *next;
} metadata;

metadata *heap_ptr = (void *)HeapMemory; // Pointer to heap memory

// Initialize the heap memory
void initialize(metadata *heap_ptr) 
{
    heap_ptr->size = HEAP_SIZE - sizeof(metadata);
    heap_ptr->free = 1;
    heap_ptr->next = NULL;
}

// Allocate memory
void *allocate(int user_bytes) 
{
    metadata *current = heap_ptr;
    void *result = NULL;
    
    while (current != NULL && (current->size < user_bytes || current->free == 0)) 
    {
        current = current->next;
    }
    
    if (current != NULL && current->size >= user_bytes) 
    {
        if (current->size > user_bytes + sizeof(metadata)) 
        { 
            // Split the block
            metadata *new_block = (void *)((char *)current + sizeof(metadata) + user_bytes);
            new_block->size = current->size - user_bytes - sizeof(metadata);
            new_block->free = 1;
            new_block->next = current->next;
            
            current->size = user_bytes;
            current->next = new_block;
        }
        
        current->free = 0;
        result = (void *)((char *)current + sizeof(metadata));
    }
    
    if (result == NULL)
    {
        printf("Memory allocation failed!\n");
    }
    return result;
}


// Merge adjacent free blocks

void merge() 
{
    metadata *current = heap_ptr;
    while (current != NULL && current->next != NULL) 
    {
        if (current->free && current->next->free) 
        {
            current->size += current->next->size + sizeof(metadata);
            current->next = current->next->next;
        } 
        else 
        {
            current = current->next;
        }
    }
}

// Free allocated memory
void free_memory(void *ptr) 
{
    if (ptr == NULL || ptr < (void *)heap_ptr || ptr > (void *)(HeapMemory + HEAP_SIZE)) 
    {
        printf("Invalid free request!\n");
        return;
    }
    
    metadata *block = (metadata *)((char *)ptr - sizeof(metadata));
    block->free = 1;
    merge();
    printf("Memory freed!\n");
}

// Display heap status
void display_heap() 
{
    metadata *ptr = heap_ptr;
    printf("\nHeap Status:\n");
    while (ptr != NULL) 
    {
        printf("Block at %p | Size: %d | %s\n", (void *)ptr, ptr->size, ptr->free ? "FREE" : "ALLOCATED");
        ptr = ptr->next;
    }
    printf("---------------------------\n");
}

int main() {
    initialize(heap_ptr);
    display_heap();
    
    void *p1 = allocate(100);
    display_heap();
    
    void *p2 = allocate(200);
    display_heap();
    
    free_memory(p1);
    display_heap();
    
    free_memory(p2);
    display_heap();
    
    return 0;
}