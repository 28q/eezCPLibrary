#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatioPairErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RatioPairErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace ratio_pair_erasable_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace ratio_pair_erasable_detail

inline bool ratio_pair_erasable(std::span<const std::uint32_t> a, std::uint32_t r) {
    using namespace ratio_pair_erasable_detail;
    check(a.size()); if(r<2 || a.size()%2) return false;
    std::map<U,U> f; U zeros=0;
    for(U x:a) { if(x) ++f[x]; else ++zeros; }
    if(zeros%2) return false;
    while(!f.empty()) {
        auto [x,n]=*f.begin(); f.erase(f.begin());
        auto it=f.find(x*r); if(it==f.end() || it->second<n) return false;
        it->second-=n; if(!it->second) f.erase(it);
    }
    return true;
}
} // namespace eez::daily
