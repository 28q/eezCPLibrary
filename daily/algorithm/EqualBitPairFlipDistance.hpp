#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualBitPairFlipDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualBitPairFlipDistance.hpp.html
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
// One move: 00 <-> 11 on adjacent positions; 01 and 10 cannot be selected.
inline std::optional<std::int64_t> equal_bit_pair_flip_distance(
        std::span<const int> p, std::span<const int> q) {
    if (p.size()!=q.size()) return std::nullopt;
    if (p.size()>std::size_t(std::numeric_limits<int>::max())) throw std::length_error("sequence too long");
    std::int64_t balance=0,cost=0;
    for (std::size_t i=0;i<p.size();++i) {
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;
        const int parity=int(i%2);
        balance+=(p[i]^parity)-(q[i]^parity);
        cost+=balance<0?-balance:balance;
    }
    return balance?std::nullopt:std::optional{cost};
}
}  // namespace eez::daily
