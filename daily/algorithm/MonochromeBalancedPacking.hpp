#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeBalancedPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeBalancedPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace balanced_monochrome_packs_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace balanced_monochrome_packs_detail

inline std::uint64_t balanced_monochrome_packs(std::span<const std::uint32_t> c) {
    using namespace balanced_monochrome_packs_detail;
    check(c.size()); U k=0;
    for(U x:c) if (x && (!k || x<k)) k=x;
    while(k) {
        U next=k,groups=0;
        for(U x:c) if(x) {
            U b=(x+k)/(k+1); groups+=b;
            next=std::min(next,x/b);
        }
        if(next==k) return groups;
        k=next;
    }
    return 0;
}
} // namespace eez::daily
