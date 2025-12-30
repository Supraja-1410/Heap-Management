Custom Heap Memory Management in C

This repository contains three custom heap memory management implementations written in C, using a simulated heap.
The project demonstrates how dynamic memory allocation works internally and compares different heap allocation strategies.

📌 Implemented Memory Allocation Techniques
1️⃣ First Fit Allocation

Allocates memory from the first available free block that is large enough.

Faster allocation time.

May lead to higher external fragmentation.

Uses:

Linked list–based metadata

Block splitting

Coalescing of adjacent free blocks

2️⃣ Best Fit Allocation

Allocates memory from the smallest free block that satisfies the request.

Reduces wasted memory.

Requires scanning the entire free list → slower than First Fit.

Uses:

Metadata headers

Block splitting

Free block merging

3️⃣ Buddy System Allocation

Divides memory into power-of-two sized blocks.

Efficient merging using buddy relationships.

Faster allocation and deallocation.

Reduces both internal and external fragmentation.

✨ Key Features

Simulated heap using a fixed-size array

Explicit metadata for each memory block

Dynamic allocation and deallocation

Block splitting during allocation

Coalescing (merging) during deallocation

Clear demonstration of OS-level memory management concepts

🗂️ Repository Structure
├── first_fit.c     // First Fit heap allocator
├── best_fit.c      // Best Fit heap allocator
├── buddy.c         // Buddy System allocator
└── README.md

🛠️ Technologies & Concepts

Language: C

Concepts:

Dynamic Memory Allocation

Heap Management

Linked Lists

Fragmentation (Internal & External)

Operating System Memory Management

▶️ How to Compile and Run

Example (Linux / GCC):

gcc first_fit.c -o first_fit
./first_fit

gcc best_fit.c -o best_fit
./best_fit

gcc buddy.c -o buddy
./buddy

🎯 Purpose of This Project

This project is intended for:

Operating Systems coursework

Academic demonstrations and viva explanations

Understanding how malloc() and free() work internally

Comparing First Fit, Best Fit, and Buddy System allocation strategies

📊 Comparison Summary
Strategy	Speed	Fragmentation	Search Type
First Fit	Fast	Higher	Linear (first match)
Best Fit	Slower	Lower	Full scan
Buddy	Fast	Low	Power-of-two blocks
📚 Learning Outcome

By studying this project, you will gain hands-on understanding of:

Heap memory layout

Metadata management

Allocation strategies

Fragmentation handling

OS-level memory allocators
