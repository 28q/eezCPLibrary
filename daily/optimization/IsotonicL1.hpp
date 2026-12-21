#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IsotonicL1.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/IsotonicL1.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct IsotonicL1Result {
    std::uint64_t cost;
    std::vector<std::int64_t> values;
};

inline IsotonicL1Result isotonic_l1(std::span<const std::int64_t> a) {
    using U = std::uint64_t;
    IsotonicL1Result result{0,{}};
    std::priority_queue<std::int64_t> left;
    result.values.reserve(a.size());
    for (auto x:a) {
        left.push(x);
        if (left.top()>x) {left.pop();left.push(x);}
        result.values.push_back(left.top());
    }
    for (auto i=a.size();i>1;--i)
        result.values[i-2]=std::min(result.values[i-2],result.values[i-1]);
    for (std::size_t i=0;i<a.size();++i) {
        const auto y=result.values[i];
        const U d=a[i]<y?U(y)-U(a[i]):U(a[i])-U(y);
        if (d>std::numeric_limits<U>::max()-result.cost)
            throw std::overflow_error("isotonic L1 distance");
        result.cost+=d;
    }
    return result;
}

} // namespace eez::daily
