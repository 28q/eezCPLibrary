#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClippedLightsOutLine.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClippedLightsOutLine.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ClippedLightsOutAnswer { std::int64_t cost; std::vector<std::size_t> centers; };
// Press c toggles bit c and each in-bounds neighbor. -1 denotes a broken switch.
inline std::optional<ClippedLightsOutAnswer> clipped_lights_out_line(
        std::span<const int> p, std::span<const int> q, std::span<const int> price) {
    const auto n=p.size();
    if (n!=q.size() || n!=price.size()) return std::nullopt;
    if (n>std::size_t(std::numeric_limits<int>::max())) throw std::length_error("sequence too long");
    for (std::size_t i=0;i<n;++i)
        if ((p[i]!=0 && p[i]!=1)||(q[i]!=0 && q[i]!=1)||price[i]<-1) return std::nullopt;
    if (!n) return ClippedLightsOutAnswer{0,{}};
    std::optional<ClippedLightsOutAnswer> best;
    for (int first:{0,1}) {
        int prev=0,cur=first;
        ClippedLightsOutAnswer ans{0,{}};
        bool legal=true;
        for (std::size_t i=0;i<n;++i) {
            if (cur) {
                if (price[i]<0) {legal=false;break;}
                ans.cost+=price[i]; ans.centers.push_back(i);
            }
            const int next=p[i]^q[i]^prev^cur;
            prev=cur;cur=next;
        }
        if (legal && !cur && (!best || ans.cost<best->cost)) best=ans;
    }
    return best;
}
}  // namespace eez::daily
