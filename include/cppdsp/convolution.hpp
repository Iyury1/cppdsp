#pragma once

#include <vector>

namespace cppdsp {

    std::vector<double> convolve(const std::vector<double>& x,
                                 const std::vector<double>& h);

}