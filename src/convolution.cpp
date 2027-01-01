#include "kernels/convolution_kernels.hpp"
#include <cppdsp/convolution.hpp>

#include <cassert>
#include <span>

namespace cppdsp {

    namespace {
        ConvolutionKernel select_convolution_kernel() { return convolution_scalar; }
    } // namespace

    void convolve(std::span<const double> x, std::span<const double> h, std::span<double> y) {
        assert(!x.empty() && !h.empty() && y.size() == x.size() + h.size() - 1);
        static const ConvolutionKernel kernel = select_convolution_kernel();
        kernel(x.data(), x.size(), h.data(), h.size(), y.data());
    }
} // namespace cppdsp
