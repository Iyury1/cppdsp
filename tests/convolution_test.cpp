#include <cppdsp/convolution.hpp>
#include <gtest/gtest.h>

#include <vector>

TEST(ConvolutionTest, BasicConvolution) {
    const std::vector<double> expected{1, 3, 5, 3};
    EXPECT_EQ(cppdsp::convolve({1, 2, 3}, {1, 1}), expected);
}

TEST(ConvolutionTest, EmptyInputEmptyOutput) {
    EXPECT_TRUE(cppdsp::convolve({1, 2, 3}, {}).empty());
    EXPECT_TRUE(cppdsp::convolve({}, {1, 1}).empty());
}