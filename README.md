
# My Own Dynamic Memory Allocation

A custom dynamic memory allocator built from scratch in C, featuring a First Fit allocation strategy, linked-list-based memory management, anda Mark & Sweep garbage collector.

## Features

- First Fit: Finds the first available memory block that fits the requested size.
- Linked List: Manages allocated and free memory blocks.
- Mark & Sweep GC: Identifies reachable memory and reclaims unreachable blocks.
- Custom Allocator: Implements memory allocation and management from scratch.

## Examples

The examples/ directory contains sample programs demonstrating the allocator.

- hash.c – A hash table implementation using the custom memory allocator.

## Goal

Exploring how dynamic memory allocation and garbage collection work under the hood by building a memory manager from scratch.