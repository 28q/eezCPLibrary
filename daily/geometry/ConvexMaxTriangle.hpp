#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexMaxTriangle.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMaxTriangle.hpp.html
#include "IntegerGeometry.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace eez::daily {

struct ConvexTriangle {
    std::array<std::size_t,3> indices;
    std::int64_t area_twice;
};

// Strictly convex CCW polygon, each coordinate in [-10^9, 10^9].
inline std::optional<ConvexTriangle> convex_max_triangle(std::span<const IntPoint> p) {
    const auto n=p.size();
    if (n<3) return std::nullopt;
    ConvexTriangle ans{{0,1,2},cross(p[0],p[1],p[2])};
    for (std::size_t i=0;i+2<n;++i) {
        std::size_t k=i+2;
        for (auto j=i+1;j+1<n;++j) {
            if(k<=j) k=j+1;
            auto area=cross(p[i],p[j],p[k]);
            while (k+1<n) {
                auto next=cross(p[i],p[j],p[k+1]);
                if (next<area) break;
                ++k;
                area=next;
            }
            if (area>ans.area_twice) ans={{i,j,k},area};
        }
    }
    return ans;
}

} // namespace eez::daily
