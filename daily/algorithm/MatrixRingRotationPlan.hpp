#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRingRotationPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRingRotationPlan.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct RingRotationPlan {
    std::int64_t moves;
    std::vector<int> offsets;
};
// Relative to clockwise perimeter enumeration: q[k] = p[(k+offset) mod L].
inline std::optional<RingRotationPlan> matrix_ring_rotation_plan(const Matrix &p, const Matrix &q) {
    auto [h, w] = detail::shape(p);
    if (detail::shape(q) != detail::Shape{h, w})
        return {};
    RingRotationPlan out{0, {}};
    int t = 0, b = h - 1, l = 0, r = w - 1;
    for (; t < b && l < r; ++t, --b, ++l, --r) {
        std::vector<std::int32_t> a, v;
        auto put = [&](int i, int j) {
            a.push_back(p[i][j]);
            v.push_back(q[i][j]);
        };
        for (int j = l; j <= r; ++j)
            put(t, j);
        for (int i = t + 1; i <= b; ++i)
            put(i, r);
        for (int j = r - 1; j >= l; --j)
            put(b, j);
        for (int i = b - 1; i > t; --i)
            put(i, l);
        int n = static_cast<int>(a.size());
        std::vector<int> f(n);
        for (int i = 1, k = 0; i < n; ++i) {
            while (k && v[k] != v[i])
                k = f[k - 1];
            if (v[k] == v[i])
                ++k;
            f[i] = k;
        }
        int best = n;
        for (std::int64_t i = 0, k = 0; i < 2LL * n - 1; ++i) {
            auto x = a[i % n];
            while (k && v[k] != x)
                k = f[k - 1];
            if (v[k] == x)
                ++k;
            if (k == n) {
                int s = static_cast<int>(i + 1 - n);
                if (n - s < s)
                    s -= n;
                if (std::abs(s) < std::abs(best))
                    best = s;
                k = f[k - 1];
            }
        }
        if (best == n)
            return {};
        out.moves += std::abs(best);
        out.offsets.push_back(best);
    }
    for (int i = t; i <= b; ++i)
        for (int j = l; j <= r; ++j)
            if (p[i][j] != q[i][j])
                return {};
    return out;
}
} // namespace eez::daily::board
