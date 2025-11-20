# Embedded System Oriented Data Structures — Performant, Efficient and Simple
A small header-only starter project with modern C++ data structures.

## Structure

    custom-data-structures/
    ├─ include/
    │   └─ mcds/
    │       ├─ ring_buffer.hpp
    │       ├─ static_vector.hpp
    │       └─ algorithms.hpp
    ├─ tests/
    │   └─ test_ring_buffer.cpp
    ├─ benchmarks/
    │   └─ bench_ring_buffer.cpp
    ├─ CMakeLists.txt
    ├─ README.md
    └─ LICENSE

## Design Principles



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