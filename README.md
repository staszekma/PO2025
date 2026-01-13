# PID Regulator Library

A C++ library witch can steer all. This Library can be used on PC and microprocesors like STM32. This is Header-only Template Library.

The library was created by Stanisław Mazurski.

doxygen doc: https://staszekma.github.io/PO2025/

# About
The library is project for the "Object-oriented programming languages" course at AGH in Cracow.

## This regulator can:

* **Turn on/off all components** You can turn on/off all components when you want.
* **Can shadow turn off Integral**
* **Limits** High and Low response limit is avalible

## Requirements

To build and use the library, you need:

* A C++ compiler supporting the **C++17** standard.
* **CMake** version 3.14 or newer.
  

### Building and installation

The project is a header-only template library managed with CMake. Follow these steps to build the example application and configure the environment:

1.  Create build directory

    mkdir build && cd build
    
2.  Configure project

    cmake ..
    
3.  Build the library

    make

4.  If you want you  can build and run example

    

## Project structure

* `include/sm/` - library header files
* `examples/` - use examples
* `docs/` - doxygen documentation 