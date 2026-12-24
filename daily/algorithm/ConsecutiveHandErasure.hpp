#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveHandErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveHandErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace consecutive_hand_erasable_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace consecutive_hand_erasable_detail

inline bool consecutive_hand_erasable(std::span<const std::uint32_t> a, std::uint32_t k, std::uint32_t d=1) {
    using namespace consecutive_hand_erasable_detail;
    check(a.size()); if(!k || !d || a.size()%k) return false;
    std::map<U,U> f; for(U x:a) ++f[x];
    while(!f.empty()) {
        const auto x=f.begin()->first, n=f.begin()->second;
        for(U j=0;j<k;++j) {
            const U key=x+j*d; auto it=f.find(key);
            if(it==f.end() || it->second<n) return false;
            it->second-=n; if(!it->second) f.erase(it);
        }
    }
    return true;
}
} // namespace eez::daily
