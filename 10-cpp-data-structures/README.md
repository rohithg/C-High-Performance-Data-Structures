# C++ High-Performance Data Structures

Thread-safe hash map demonstrating modern C++ features.

## Features

- Template metaprogramming
- RAII (Resource Acquisition Is Initialization)
- Move semantics
- Smart pointers
- Thread safety with mutexes
- Lock-free reads where possible

## C++ Concepts

- Templates and generic programming
- Smart pointers (unique_ptr, shared_ptr)
- Move semantics and perfect forwarding
- Mutex and lock guards
- Rule of five
- SFINAE and concepts

## Compilation

```bash
g++ -std=c++17 -pthread concurrent_hashmap.cpp -o hashmap
```

## Running

```bash
./hashmap
```

## Interview Topics

- Memory management
- RAII principle
- Move vs copy semantics
- Thread safety
- Template specialization
- Performance optimization
