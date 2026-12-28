#pragma once

#include <span>

namespace cppdsp {
    /// Computes the convolution of x and h.
    /// x and h must not be empty. The size of y must be x.size() + h.size() - 1. y must not overlap
    /// x or h.
    /// @param x First operand.
    /// @param h Second operand.
    /// @param y Result.
    void convolve(std::span<const double> x, std::span<const double> h, std::span<double> y);

} // namespace cppdsp
