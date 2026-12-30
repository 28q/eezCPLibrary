#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/math/QuotientSeriesAvx2.hpp
// https://28q.github.io/eezCPLibrary/fast/math/QuotientSeriesAvx2.hpp.html
#include "../convolution/ntt998.hpp"
#include "QuotientSeries.hpp"

namespace eez::fast {
namespace quotient_detail {
struct Avx2Ntt998 {
    using V = std::vector<eez::ntt998::mint>;
    V operator()(const V& a,const V& b) const {
        return eez::ntt998::convolution(a,b);
    }
};
} // namespace quotient_detail

using QuotientSeriesAvx2 = QuotientSeries<eez::ntt998::mint,quotient_detail::Avx2Ntt998>;
} // namespace eez::fast
