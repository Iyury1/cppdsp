#include <algorithm>
#include <cstddef>

#include "convolution_kernels.hpp"

void cppdsp::convolution_scalar(
    const double* x, std::size_t xlen, const double* h, std::size_t hlen, double* y) {
    std::fill_n(y, xlen + hlen - 1, 0.0);
    for (std::size_t n = 0; n < hlen; ++n) {
        const double hn = h[n];
        for (std::size_t k = 0; k < xlen; ++k) {
            y[n + k] += x[k] * hn;
        }
    }
}
