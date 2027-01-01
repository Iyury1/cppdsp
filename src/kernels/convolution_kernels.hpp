#pragma once

#include <cstddef>

namespace cppdsp {

    template <typename Register, typename Scalar>
    inline constexpr std::size_t lane_count = sizeof(Register) / sizeof(Scalar);

    /// y must have room for xlen + hlen - 1 values. Its previous contents are overwritten.
    using ConvolutionKernel =
        void (*)(const double* x, std::size_t xlen, const double* h, std::size_t hlen, double* y);

    void convolution_scalar(
        const double* x, std::size_t xlen, const double* h, std::size_t hlen, double* y);

    void convolution_avx2(
        const double* x, std::size_t xlen, const double* h, std::size_t hlen, double* y);

} // namespace cppdsp
