#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSplitCap.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BagSplitCap.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_split_peak_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace minimum_split_peak_detail

inline std::uint32_t minimum_split_peak(std::span<const std::uint32_t> a, std::uint64_t budget) {
    using namespace minimum_split_peak_detail;
    check(a.size()); if(a.empty()) return 0;
    U hi=*std::max_element(a.begin(),a.end()),lo=0;
    while(lo+1<hi) {
        U mid=(hi+lo)/2, need=0;
        for(U x:a) if(x) { need+=(x-1)/mid; if(need>budget) break; }
        if(need<=budget) hi=mid; else lo=mid;
    }
    return static_cast<std::uint32_t>(hi);
}
} // namespace eez::daily
