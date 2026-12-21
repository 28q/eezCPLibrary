#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/TriangleAngleProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleAngleProfile.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct TriangleAngleProfile {
    std::uint64_t acute = 0, right = 0, obtuse = 0, degenerate = 0;
};

inline TriangleAngleProfile triangle_angle_profile(std::span<const IntPoint> points) {
    using I = std::int64_t;
    using U = std::uint64_t;
    const auto n = points.size();
    if (n > 2000000) throw std::length_error("triangle count input too large");
    auto order = std::vector<IntPoint>(points.begin(), points.end());
    for (auto p : order) {
        constexpr I limit = 1000000000;
        if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit)
            throw std::out_of_range("triangle count coordinate out of range");
    }
    std::sort(order.begin(), order.end());
    if (std::adjacent_find(order.begin(), order.end()) != order.end())
        throw std::invalid_argument("triangle count requires distinct points");
    if (n < 3) return {};
    auto det = [](IntPoint a, IntPoint b) { return a.x*b.y - a.y*b.x; };
    auto dot = [](IntPoint a, IntPoint b) { return a.x*b.x + a.y*b.y; };
    auto half = [](IntPoint a) { return a.y < 0 || (a.y == 0 && a.x < 0); };
    std::vector<IntPoint> rays, dir;
    std::vector<U> count, prefix;
    rays.reserve(n-1); dir.reserve(n-1); count.reserve(n-1); prefix.reserve(2*n-1);
    TriangleAngleProfile ans;
    for (auto pivot : points) {
        rays.clear();
        for (auto p : points) if (p != pivot) rays.push_back({p.x-pivot.x,p.y-pivot.y});
        std::sort(rays.begin(), rays.end(), [&](IntPoint a, IntPoint b) {
            if (half(a) != half(b)) return half(a) < half(b);
            return det(a,b) > 0;
        });
        dir.clear(); count.clear();
        for (auto p : rays) {
            if (dir.empty() || det(dir.back(),p) != 0 || dot(dir.back(),p) < 0) {
                dir.push_back(p);
                count.push_back(0);
            }
            ++count.back();
        }
        const auto m = dir.size();
        prefix.resize(2*m+1);
        for (std::size_t j = 0; j < 2*m; ++j) prefix[j+1] = prefix[j] + count[j%m];

        std::size_t k90 = 1, k180 = 1;
        for (std::size_t i = 0; i < m; ++i) {
            auto within = [&](std::size_t k) { return k < i+m && det(dir[i],dir[k%m]) > 0; };
            k90 = std::max(k90,i+1);
            while (within(k90) && dot(dir[i],dir[k90%m]) > 0) ++k90;
            auto right_end = k90;
            if (within(k90) && dot(dir[i],dir[k90%m]) == 0) {
                ans.right += count[i] * count[k90%m];
                ++right_end;
            }
            k180 = std::max(k180,right_end);
            while (within(k180)) ++k180;
            ans.obtuse += count[i] * (prefix[k180] - prefix[right_end]);
            if (k180 < i+m && i < k180%m && det(dir[i],dir[k180%m]) == 0)
                ans.degenerate += count[i] * count[k180%m];
        }
    }
    // n <= 2,000,000 bounds this product by 8e18, within uint64_t.
    ans.acute = U(n)*(n-1)*(n-2)/6 - ans.right - ans.obtuse - ans.degenerate;
    return ans;
}

} // namespace eez::daily
