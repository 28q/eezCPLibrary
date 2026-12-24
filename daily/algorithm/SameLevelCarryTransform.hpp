#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameLevelCarryTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameLevelCarryTransform.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace same_level_carry_moves_detail {
using U = std::uint64_t;
inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("label or item count exceeds UINT32_MAX"); }
} // namespace same_level_carry_moves_detail

inline std::optional<std::uint64_t> same_level_carry_moves(std::span<const std::uint32_t> p, std::span<const std::uint32_t> q, std::uint32_t k) {
    using namespace same_level_carry_moves_detail;
    check(p.size()); check(q.size()); if(k<2) return std::nullopt;
    U carry=0,moves=0;
    for(std::size_t i=0;i<std::max(p.size(),q.size());++i) {
        U x=carry+(i<p.size()?p[i]:0),y=i<q.size()?q[i]:0;
        if(x<y || (x-y)%k) return std::nullopt;
        carry=(x-y)/k; moves+=carry;
    }
    if(carry) return std::nullopt;
    return moves;
}
} // namespace eez::daily
