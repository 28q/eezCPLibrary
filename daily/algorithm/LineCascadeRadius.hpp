#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineCascadeRadius.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineCascadeRadius.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// Initial pulse from any real x, radius R. Each newly reached marker relays once with radius R-1, etc.
inline std::int64_t line_cascade_radius_twice(std::vector<int> markers) {
    using namespace transport_detail;
    using I = std::int64_t;
    int n = size(markers.size());
    std::sort(markers.begin(), markers.end());
    check(std::adjacent_find(markers.begin(), markers.end()) == markers.end());
    if (n <= 1)
        return 0;
    std::vector<I> x(markers.begin(), markers.end());
    auto pre = [](const std::vector<I> &p) {
        int z = int(p.size());
        std::vector<I> w(z, -1);
        for (int i = 1; i < z; ++i) {
            int l = 0, r = i;
            while (l < r) {
                int j = l + (r - l) / 2;
                if (p[i] - p[j] <= w[j] + 1)
                    r = j;
                else
                    l = j + 1;
            }
            I ans = p[i] - p[0];
            for (int j = std::max(0, l - 1); j <= std::min(i - 1, l); ++j)
                ans = std::min(ans, std::max(p[i] - p[j], w[j] + 1));
            w[i] = ans;
        }
        return w;
    };
    auto left = pre(x);
    auto rev = x;
    std::reverse(rev.begin(), rev.end());
    for (I &v : rev)
        v = -v;
    auto right = pre(rev);
    std::reverse(right.begin(), right.end());
    auto works = [&](I p) {
        int l = 0, r = n - 1;
        while (l + 1 < n && 2 * (left[l + 1] + 1) <= p)
            ++l;
        while (r > 0 && 2 * (right[r - 1] + 1) <= p)
            --r;
        return x[r] - x[l] <= p;
    };
    I lo = -1, hi = x.back() - x.front();
    while (hi - lo > 1) {
        I m = lo + (hi - lo) / 2;
        if (works(m))
            hi = m;
        else
            lo = m;
    }
    return hi;
}
} // namespace eez::daily
