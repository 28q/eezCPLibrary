#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/detail/WideGraphSum.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html
#include <bit>
#include <compare>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily::wide_graph_detail {
// Enough for sums of at most int-sized many int64 integers.
struct WideSum {
    std::int64_t hi;
    std::uint64_t lo;
    explicit WideSum(std::int64_t value=0):hi(value<0 ? -1 : 0),lo(static_cast<std::uint64_t>(value)) {}
    friend WideSum operator+(WideSum a,WideSum b) {
        const auto sum=a.lo+b.lo;
        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);
        a.lo=sum;
        return a;
    }
    friend auto operator<=>(WideSum,WideSum)=default;
    std::int64_t narrow() const {
        constexpr auto sign=std::uint64_t{1}<<63;
        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);
        throw std::overflow_error("graph sum outside signed64");
    }
};
}  // namespace eez::daily::wide_graph_detail
