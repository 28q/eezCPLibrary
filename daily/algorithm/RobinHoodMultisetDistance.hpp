#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobinHoodMultisetDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RobinHoodMultisetDistance.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace robin_hood_multiset_distance_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace robin_hood_multiset_distance_detail

inline std::optional<std::uint64_t> robin_hood_multiset_distance(std::span<const std::uint32_t> p, std::span<const std::uint32_t> q) {
    using namespace robin_hood_multiset_distance_detail;
    check(p.size()); check(q.size()); if(p.size()!=q.size()) return std::nullopt;
    std::vector<std::uint32_t>a(p.begin(),p.end()),b(q.begin(),q.end());
    std::sort(a.rbegin(),a.rend()); std::sort(b.rbegin(),b.rend());
    U ps=0,qs=0,moves=0;
    for(std::size_t i=0;i<a.size();++i) {
        ps+=a[i]; qs+=b[i]; if(ps<qs) return std::nullopt;
        if(a[i]>b[i]) moves+=a[i]-b[i];
    }
    if(ps!=qs) return std::nullopt;
    return moves;
}
} // namespace eez::daily
