#include <cppdsp/convolution.hpp>

namespace cppdsp {
    std::vector<double> convolve(const std::vector<double>& x,
                                 const std::vector<double>& h)
    {
        if (x.empty() || h.empty()) return {};

        std::vector<double> y(x.size() + h.size() -1, 0.0);
        for (size_t n = 0; n < h.size(); ++n)
        {
            for (size_t k = 0; k < x.size(); ++k)
            {
                y[n+k] += x[k] * h[n];
            }          
        }
        return y;
    }
}

