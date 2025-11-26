# Embedded System Oriented Data Structures — Performant, Efficient and Simple
A small header-only starter project with modern C++ data structures.

## Structure

    custom-data-structures/
    ├─ include/
    │   ├─ ring_buffer.h
    │   ├─ RingBufferConfig.h
    │   ├─ vector.h
    │   └─ VectorConfig.h
    ├─ tests/
    │   ├─ test_ring_buffer.c
    │   └─ test_vector.c
    ├─ src/
    │   ├─ ring_buffer.c
    │   └─ vector.c
    ├─ CMakeLists.txt
    ├─ README.md
    └─ LICENSE

## Design Principles

This library is designed with the following principles in mind:
- **Performance**: The data structures are optimized for speed and low latency, making them suitable for real-time applications.
- **Efficiency**: Memory usage is minimized to ensure that the data structures can operate effectively in resource-constrained environments.
- **Simplicity**: The API is designed to be easy to use and understand, allowing developers to quickly integrate the data structures into their projects.
- **Embedded System Focus**: Special attention is given to the needs of embedded systems, including considerations for limited memory and processing power. See compiler switches in [RingBufferConfig.h](include/RingBufferConfig.h) and [VectorConfig.h](include/VectorConfig.h) for more details.

## Building

This project uses CMake and FetchContent to pull [GoogleTest](https://github.com/google/googletest) and Google Benchmark for tests and benchmarks.

### Basic build (out-of-source):

```powershell
mkdir build; cd build
cmake ..
cmake --build . --config Release
```

### Run the main.cpp (Locale Test Example)
```powershell
.\source\Release\main.exe
```

Or if using Debug configuration:

```powershell
cmake --build . --config Debug
.\source\Debug\main.exe
```

### Run the Google Tests
```powershell
cmake -B build -S .
cmake --build build
ctest --test-dir build
ctest -C Release --output-on-failure
```

### Run benchmarks (after building):

```powershell
cmake -B build -S .
cmake --build build
./build/bench_ring_buffer
```

## Example Usage

```c

```

## Troubleshooting




## Reference
[Gömülü sistemlerde Circular/Ring Buffer kullanımı ve tasarımı](https://serbayozkan.medium.com/g%C3%B6m%C3%BCl%C3%BC-sistemlerde-circular-ring-buffer-kullan%C4%B1m%C4%B1-ve-tasar%C4%B1m%C4%B1-8d3ae63c30e3)

[lvalue/rvalue – move/copy assignment](https://www.geeksforgeeks.org/c/lvalue-and-rvalue-in-c-language/)