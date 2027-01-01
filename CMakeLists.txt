cmake_minimum_required(VERSION 3.23)

project(cppdsp VERSION 0.1.0 LANGUAGES CXX)

add_library(cppdsp)
add_library(cppdsp::cppdsp ALIAS cppdsp)

target_compile_features(cppdsp PUBLIC cxx_std_20)
# Turning off CXX_EXTENSIONS helps keep the
# library portable to different C++20 compilers
set_target_properties(cppdsp PROPERTIES CXX_EXTENSIONS OFF)

target_sources(cppdsp
    PRIVATE
        src/convolution.cpp
        src/kernels/convolution_scalar.cpp
        src/cpu_features.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES include/cppdsp/convolution.hpp
)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    target_sources(cppdsp
        PRIVATE
        src/kernels/convolution_avx2.cpp
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        set_source_files_properties(
            src/kernels/convolution_avx2.cpp
            PROPERTIES COMPILE_OPTIONS "-mavx2"
        )
    endif()
endif()

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()


