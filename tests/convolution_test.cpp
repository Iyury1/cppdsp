#include <cppdsp/convolution.hpp>
#include <gtest/gtest.h>

#include <vector>

TEST(ConvolutionTest, BasicConvolution) {
    const std::vector<double> expected{1, 3, 5, 3};
    const std::vector<double> x{1, 2, 3};
    const std::vector<double> h{1, 1};
    std::vector<double> y(expected.size(), -1.0);
    cppdsp::convolve(x, h, y);
    EXPECT_EQ(y, expected);
}
