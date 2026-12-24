#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingColorGroups.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingColorGroups.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_increasing_color_groups_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace maximum_increasing_color_groups_detail

inline std::uint64_t maximum_increasing_color_groups(std::span<const std::uint32_t> c) {
    using namespace maximum_increasing_color_groups_detail;
    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.begin(),a.end());
    auto ok=[&](U g) {
        U small=0; std::size_t j=0;
        for(U r=1;r<=g;++r) {
            while(j<a.size() && a[j]<r) small+=a[j++];
            if(small+r*(a.size()-j)<r*(2*g-r+1)/2) return false;
        }
        return true;
    };
    U lo=0,hi=a.size()+U{1};
    while(lo+1<hi) { U mid=(lo+hi)/2; if(ok(mid)) lo=mid; else hi=mid; }
    return lo;
}
} // namespace eez::daily
