#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EastFacilitatedFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EastFacilitatedFlips.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Flip bit i>0 only while bit i-1 is 1. Position 0 is fixed.
inline std::optional<std::vector<std::size_t>> east_facilitated_flips(
        std::span<const int> p, std::span<const int> q) {
    if (p.size()!=q.size()) return std::nullopt;
    std::vector<bool> bridge(p.size());
    bool needs_support=false;
    for (std::size_t i=p.size();i--;) {
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)) return std::nullopt;
        bridge[i]=needs_support && !p[i] && !q[i];
        needs_support=(p[i]!=q[i]) || bridge[i];
    }
    if (needs_support) return std::nullopt;
    std::vector<std::size_t> moves;
    for (std::size_t i=1;i<p.size();++i)
        if ((!p[i] && q[i]) || bridge[i]) moves.push_back(i);
    for (std::size_t i=p.size();i--;)
        if ((p[i] && !q[i]) || bridge[i]) moves.push_back(i);
    return moves;
}
}  // namespace eez::daily
