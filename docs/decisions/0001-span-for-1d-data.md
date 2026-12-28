# 1. Use std::span for 1-dimensional data

Status: Accepted

## Context
The library functions provided by cppdsp should be convenient to use with minimal overhead from unnecessary copies. The library will be used by other programs that may store their data in different formats.

## Options
1. Use C style array and length. This can be error prone if the wrong length is provided.
2. Use `const std::vector<T>&`. The size of the vector is implicit in the type, however the user data format must be converted to a vector.
3. Use `std::span`. Span has an implicit size and is compatible with other contiguous containers and C style arrays so it can accommodate different data formats.
4. Use a custom data type. This requires users to convert their data to the custom type.

## Decision
Option 3. Use `std::span`. The data type is compatible with storage formats already present in the user's code. The span is safer than the C style array since it carries its own size, and is more flexible than `const std::vector<T>&`.

## Consequences
- A span cannot be initialized from a braced list of values so `convolve({1,2,3},..)` will not compile. Test cases and user code must provide arrays or containers.
- A span can dangle if its underlying data is deallocated or reallocated. Copy the data out of the span instead of storing the span.
- A span cannot be resized, so the provided output span must already have the correct length.