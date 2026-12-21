#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ArgumentSort.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html
#include <algorithm>
#include <cstdint>
#include <vector>

namespace eez::daily {

// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle zero.
struct ArgumentLess {
    template<class Point>
    constexpr bool operator()(const Point& a, const Point& b) const {
        auto sector = [](const auto& p) {
            if (p.y < 0) return 0;
            if (p.y > 0) return 2;
            return p.x < 0 ? 3 : 1;
        };
        const int x = sector(a), y = sector(b);
        if (x != y) return x < y;
        return std::int64_t(a.x) * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);
    }
};

template<class Point>
void sort_by_argument(std::vector<Point>& p) {
    std::stable_sort(p.begin(), p.end(), ArgumentLess{});
}

} // namespace eez::daily
