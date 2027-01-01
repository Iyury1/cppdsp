#include <cstddef>

#include "convolution_kernels.hpp"

#include <immintrin.h>

namespace {
    constexpr auto lanes = cppdsp::lane_count<__m256d, double>;
}

void cppdsp::convolution_avx2(
    const double* x, std::size_t xlen, const double* h, std::size_t hlen, double* y) {

    for (size_t i = 0; i < xlen + hlen - 1; ++i) {
        y[i] = 0.0f;
    }

    for (std::size_t n = 0; n < hlen; ++n) {

        const __m256d hn = _mm256_set1_pd(h[n]);

        std::size_t k = 0;

        for (; k + lanes <= xlen; k += lanes) {
            const __m256d xs = _mm256_loadu_pd(x + k);

            const __m256d temp = _mm256_mul_pd(xs, hn);

            const __m256d ys = _mm256_loadu_pd(y + n + k);

            const __m256d s = _mm256_add_pd(ys, temp);

            _mm256_storeu_pd(y + n + k, s);
        }

        for (; k < xlen; ++k) {
            y[n + k] += x[k] * h[n];
        }
    }
}
