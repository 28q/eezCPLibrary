#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorRoundErase.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorRoundErase.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace distinct_color_erase_rounds_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace distinct_color_erase_rounds_detail

inline std::optional<std::uint64_t> distinct_color_erase_rounds(std::span<const std::uint32_t> p, std::span<const std::uint32_t> q, std::uint32_t k) {
    using namespace distinct_color_erase_rounds_detail;
    check(p.size()); check(q.size());
    if (p.size()!=q.size() || !k) return std::nullopt;
    U sum=0, top=0;
    for (std::size_t i=0;i<p.size();++i) {
        if (q[i]>p[i]) return std::nullopt;
        U d=p[i]-q[i]; sum+=d; top=std::max(top,d);
    }
    if (sum%k || top>sum/k) return std::nullopt;
    return sum/k;
}
} // namespace eez::daily
