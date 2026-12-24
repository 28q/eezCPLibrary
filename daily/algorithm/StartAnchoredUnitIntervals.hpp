#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StartAnchoredUnitIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StartAnchoredUnitIntervals.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct StartAnchoredUnitAnswer { std::int64_t moves; std::vector<std::int64_t> times; };
// At i, the only available stroke increments [i,end[i]); end[i]==i disables it.
inline std::optional<StartAnchoredUnitAnswer> start_anchored_unit_intervals(
        std::span<const int> p, std::span<const int> q, std::span<const int> end) {
    const auto n=p.size();
    if (n!=q.size() || n!=end.size()) return std::nullopt;
    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error("sequence too long");
    std::vector<std::int64_t> expires(n+1);
    StartAnchoredUnitAnswer ans{0,std::vector<std::int64_t>(n)};
    std::int64_t active=0;
    for (std::size_t i=0;i<n;++i) {
        if (end[i]<int(i) || std::size_t(end[i])>n) return std::nullopt;
        active-=expires[i];
        const auto x=std::int64_t(q[i])-p[i]-active;
        if (x<0 || (x && end[i]==int(i))) return std::nullopt;
        ans.times[i]=x; ans.moves+=x; active+=x; expires[std::size_t(end[i])]+=x;
    }
    return ans;
}
}  // namespace eez::daily
