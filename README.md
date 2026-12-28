# cppdsp

A signal processing library written in C++20.

Core functions do not allocate memory. The caller provides the output buffer.

## Build

### Requirements

- CMake >= 3.23
- C++20 compiler
- An internet connection for FetchContent to download GoogleTest

```sh
cmake -S . -B build
cmake --build build
```

To run test cases, use:
```sh
ctest --test-dir build -C Debug --output-on-failure
```

To prevent building the test cases, use:
```sh
cmake -S . -B build -DBUILD_TESTING=OFF
```


## Acknowledgements

The library is validated using test cases based on problem sets from Alan V. Oppenheim's MIT OpenCourseWare courses:

- [RES.6-007 Signals And Systems](https://ocw.mit.edu/courses/res-6-007-signals-and-systems-spring-2011/), Spring 2011.
- [RES.6-008 Digital Signal Processing](https://ocw.mit.edu/courses/res-6-008-digital-signal-processing-spring-2011/), Spring 2011.


This project has no affiliation with MIT or Professor Oppenheim.



## License

Copyright (c) 2026 - present, Ian Yurychuk

Licensed under the [MIT](LICENSE.md) license.

