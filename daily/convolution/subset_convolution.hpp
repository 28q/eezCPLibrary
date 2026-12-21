#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/subset_convolution.hpp
// https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// h[S] = sum_{T subset S} f[T] * g[S ^ T], in that multiplication order.
// Tables index subsets by bitmask. Equal empty tables return an empty table.
// F is a ring (zero F(0), +=, -=, *) and need not have commutative multiplication.
template<class F>
std::vector<F> subset_convolution(const std::vector<F>& f, const std::vector<F>& g) {
    using Size = std::size_t;
    const Size m = f.size();
    if (m != g.size() || (m && !std::has_single_bit(m)))
        throw std::invalid_argument("expected equal power-of-two table sizes");
    if (!m) return {};
    const int n = std::bit_width(m) - 1, stride = n + 1;
    std::vector<F> a, b;
    if (m > a.max_size() / stride) throw std::length_error("subset table too large");
    a.assign(m * stride, F(0));
    b.assign(m * stride, F(0));
    std::vector<unsigned char> rank(m);
    for (Size s = 0; s < m; ++s) {
        rank[s] = std::popcount(s);
        a[s * stride + rank[s]] = f[s];
        b[s * stride + rank[s]] = g[s];
    }

    auto blocks = [&](auto op) {
        for (Size h = 1; h < m; h *= 2)
            for (Size base = 0; base < m; base += 2 * h)
                for (Size s = base; s < base + h; ++s) op(s, s + h);
    };
    blocks([&](Size s, Size t) {
        const Size i = s * stride, j = t * stride;
        for (int r = 0; r <= rank[s]; ++r) {
            a[j + r] += a[i + r];
            b[j + r] += b[i + r];
        }
    });

    // High-to-low ranks let products overwrite a. Ranks below |s| will not
    // contribute to any final answer at a superset of s.
    for (Size s = 0; s < m; ++s) {
        const Size i = s * stride;
        const int p = rank[s];
        for (int r = std::min(n, 2 * p); r >= p; --r) {
            F sum(0);
            for (int j = r - p; j <= p; ++j) sum += a[i + j] * b[i + r - j];
            a[i + r] = sum;
        }
    }
    blocks([&](Size s, Size t) {
        const Size i = s * stride, j = t * stride;
        for (int r = rank[t]; r <= std::min(n, 2 * int(rank[s])); ++r)
            a[j + r] -= a[i + r];
    });

    std::vector<F> result(m, F(0));
    for (Size s = 0; s < m; ++s) result[s] = a[s * stride + rank[s]];
    return result;
}
} // namespace eez::daily
