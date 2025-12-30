#include <stdio.h>
#include <stdlib.h>
#define h_size 2048

char HeapMemory[h_size]; // Simulated heap memory

typedef struct metadata_tag
{
    int size;
    int free; // 1 if free, 0 if allocated 
    struct metadata_tag *next;
} metadata;

metadata *hptr = (void *)HeapMemory; // Pointer to heap memory

// Initialize the heap memory
void initialize(metadata *hptr)
{
    hptr->size = h_size - sizeof(metadata);
    hptr->free = 1;
    hptr->next = NULL;
}

// Allocate memory
void *Allocate(int userbytes)
{
    metadata *current = hptr;
    metadata *best_fit = NULL;
    void *result = NULL;

    // Find the best fit block
    while (current != NULL)
    {
        if (current->free && current->size >= userbytes)
        {
            if (best_fit == NULL || current->size < best_fit->size)
            {
                best_fit = current; // Update best fit block
            }
        }
        current = current->next;
    }

    if (best_fit != NULL) // Found a suitable block
    {
        if (best_fit->size > userbytes + sizeof(metadata))
        {
            // Splitting the block
            metadata *new_block = (void *)((char *)best_fit + sizeof(metadata) + userbytes);
            new_block->size = best_fit->size - userbytes - sizeof(metadata);
            new_block->free = 1;
            new_block->next = best_fit->next;

            best_fit->size = userbytes;
            best_fit->next = new_block;
        }

        best_fit->free = 0;
        result = (void *)((char *)best_fit + sizeof(metadata));
    }
    else
    {
        printf("Memory shortage! Can't allocate memory.\n");
    }

    return result;
}


// Merge adjacent free blocks
void merge()
{
    metadata *current = hptr;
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

// Free memory
void free(void *ptr)
{
    if (ptr >= (void *)hptr && ptr <= ((void *)hptr + h_size))
    {
        metadata *nptr = (metadata *)((char *)ptr - sizeof(metadata));
        nptr->free = 1;
        merge();
        printf("Memory freed!\n");
    }
    else
    {
        printf("Free called on unallocated memory\n");
    }
}

// Display heap status
void displayheap()
{
    metadata *ptr = hptr;
    printf("\nHeap Status:\n");
    while (ptr != NULL)
    {
        printf("Block at %p | Size: %d | %s\n",
               (void *)ptr, ptr->size, ptr->free ? "FREE" : "ALLOCATED");
        ptr = ptr->next;
    }
    printf("---------------------------\n");
}

int main()
{
    initialize(hptr);
    displayheap();

    void *z = Allocate(1);
    displayheap();

    void *y = Allocate(100);
    displayheap();

    void *k=Allocate(200);
    displayheap();

    free(z);
    displayheap();

    free(y);
    displayheap();

    void *p = Allocate(100);
    displayheap();

    free(p);
    displayheap();

    free(k);
    displayheap();

    return 0;
}
