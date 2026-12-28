#include <cppdsp/convolution.hpp>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <span>

namespace cppdsp {
    void convolve(std::span<const double> x, std::span<const double> h, std::span<double> y) {
        assert(!x.empty() && !h.empty() && y.size() == x.size() + h.size() - 1);
        std::ranges::fill(y, 0.0);
        for (std::size_t n = 0; n < h.size(); ++n) {
            const double hn = h[n];
            for (std::size_t k = 0; k < x.size(); ++k) {
                y[n + k] += x[k] * hn;
            }
        }
    }
} // namespace cppdsp
