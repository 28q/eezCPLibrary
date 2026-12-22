#include "fast/convolution/BoundedMonotoneMinPlus.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using I = __int128_t;
using V = std::vector<std::int64_t>;
namespace d = eez::fast::bounded_monotone_min_plus_detail;
using eez::fast::bounded_monotone_min_plus;

std::vector<I> naive(const V& a, const V& b) {
    if (a.empty() || b.empty()) return {};
    std::vector<I> c(a.size() + b.size() - 1, I(1) << 100);
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < b.size(); ++j)
            c[i + j] = std::min(c[i + j], I(a[i]) + b[j]);
    return c;
}

int main() {
    std::size_t cases = 0;
    const auto check = [&](const V& a, const V& b) {
        assert(bounded_monotone_min_plus(a, b) == naive(a, b));
        ++cases;
    };
    std::vector<V> all;
    V v;
    const auto generate = [&](auto&& self, std::int64_t lo) -> void {
        all.push_back(v);
        if (v.size() >= 4) return;
        for (auto x = lo; x <= 2; ++x) {
            v.push_back(x);
            self(self, x);
            v.pop_back();
        }
    };
    generate(generate, -2);
    for (const auto& a : all) for (const auto& b : all) check(a, b);

    std::mt19937_64 rng(249393);
    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    check({min, min + 1, max - 1, max}, {min, min + 1, min + 7, max});
    check({min, min, max}, {min, min + 1, max, max});
    check({min}, {min, min + 1, max});
    check({max}, {max});
    check({min, max}, {max});
    assert(bounded_monotone_min_plus({}, V{3, 1}).empty());
    for (bool swap : {false, true}) {
        const V x{-3, -1}, y{3, 1};
        try { static_cast<void>(swap ? bounded_monotone_min_plus(x, y) : bounded_monotone_min_plus(y, x)); assert(false); }
        catch (const std::invalid_argument&) {}
    }
    for (int t = 0; t < 1650; ++t) {
        const int n = 1 + rng() % 260, m = 1 + rng() % 260;
        V a(n), b(m);
        for (int i = 1; i < n; ++i) a[i] = a[i - 1] + rng() % 6;
        for (int j = 1; j < m; ++j) b[j] = b[j - 1] + rng() % 7;
        if (t % 3 == 0) for (auto& x : a) x += min;
        const auto shift = max - b.back();
        if (t % 5 == 0) for (auto& x : b) x += shift;
        check(a, b);
        const auto p = d::profile(a, b, 13, 8);
        assert(d::branch<d::U>(a, b, p) == naive(a, b));
    }

    // Each manufactured route is compared with the direct definition.
    for (int t = 0; t < 12; ++t) {
        V a(530 + t * 19), b(700 - t * 11);
        for (std::size_t i = 0; i < a.size(); ++i)
            a[i] = 163 * std::int64_t(i) + (i % 17 < 4 ? 0 : 32 + rng() % 57);
        for (std::size_t i = 0; i < b.size(); ++i)
            b[i] = 163 * std::int64_t(i) + ((i + t) % 17 < 6 ? 0 : 29 + rng() % 48);
        check(a, b);
        const auto p = d::profile(a, b, 163, 1);
        const auto x = d::residual<std::uint32_t>(a, p.p, p.q, p.alo);
        const auto y = d::residual<std::uint32_t>(b, p.p, p.q, p.blo);
        const auto z = d::periodic_product(x, y);
        assert(!z.empty() && d::restore(z, p) == naive(a, b));
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = 173 * std::int64_t(i) + 50 * (rng() % 3);
        for (std::size_t i = 0; i < b.size(); ++i) b[i] = 173 * std::int64_t(i) + 50 * (rng() % 4);
        const auto u = d::profile(a, b, 173, 1);
        assert(d::lattice(a, b, u) == 50);
        assert(d::narrow_band(a, b, u, 50) == naive(a, b));
        check(a, b);
        constexpr int av[] = {0, 29, 67}, bv[] = {0, 49, 101};
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = 173 * std::int64_t(i) + av[rng() % 3];
        for (std::size_t i = 0; i < b.size(); ++i) b[i] = 173 * std::int64_t(i) + bv[rng() % 3];
        const auto s = d::profile(a, b, 173, 1);
        assert(d::few_values(a, b, s) == naive(a, b));
        check(a, b);
        for (std::size_t i = 1; i < a.size(); ++i) a[i] = a[i - 1] + (a.size() - i);
        for (std::size_t i = 1; i < b.size(); ++i) b[i] = b[i - 1] + (rng() % 701);
        assert(d::concave_arbitrary(a, b) == naive(a, b));
        check(a, b);
        for (std::size_t i = 1; i < a.size(); ++i) a[i] = a[i - 1] + (i % 180);
        assert(d::convex_pieces(a, b) == naive(a, b));
        check(a, b);
    }

    {
        V a(904), b(885);
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = 71 * std::int64_t(i) + i % 29;
        for (std::size_t i = 0; i < b.size(); ++i) b[i] = 71 * std::int64_t(i) + 2 * ((i + 5) % 29);
        const auto p = d::profile(a, b, 71, 1);
        const auto u = d::residual<std::uint32_t>(a, p.p, p.q, p.alo);
        const auto v = d::residual<std::uint32_t>(b, p.p, p.q, p.blo);
        const auto z = d::affine_periodic_product(u, v);
        assert(!z.empty() && d::restore(z, p) == naive(a, b));
        check(a, b);
    }
    {
        V a(8409), b(8051);
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = 225 * std::int64_t(i) + rng() % 190;
        for (std::size_t i = 0; i < b.size(); ++i) b[i] = 225 * std::int64_t(i) + rng() % 210;
        const auto p = d::profile(a, b, 225, 1);
        const auto u = d::residual<std::uint32_t>(a, p.p, p.q, p.alo);
        auto v = d::residual<std::uint32_t>(b, p.p, p.q, p.blo);
        std::reverse(v.begin(), v.end());
        const auto [certificate, cap] = d::small_band_seed(u, v, false);
        const auto ans = naive(a, b);
        assert(!certificate.empty());
        for (std::size_t k = 0; k < ans.size(); ++k) {
            const I q = ans[k] - (p.alo + p.blo + p.p * k);
            assert(certificate[k] >= q);
            if (certificate[k] <= cap) assert(I(certificate[k]) == q);
        }
        assert(bounded_monotone_min_plus(a, b) == ans);
        ++cases;
    }
    {
        V a(8301), b(8107);
        for (std::size_t i = 0; i < a.size(); ++i) a[i] = 7 * std::int64_t(i) + rng() % 3;
        for (std::size_t i = 0; i < b.size(); ++i) b[i] = 7 * std::int64_t(i) + rng() % 3;
        const auto p = d::profile(a, b, 7, 1);
        const auto z = d::dense_zero_band(a, b, p);
        const auto ans = naive(a, b);
        assert(!z.empty() && z == ans && bounded_monotone_min_plus(a, b) == ans);
        ++cases;
    }
    // Verify the tile boundaries and partial certificates independently of the dispatcher.
    for (int trial = 0; trial < 3; ++trial) {
        const int n = 8337 + 31*trial, m = 8402 - 19*trial;
        V a(n), b(m);
        constexpr int step = 331;
        for (int i = 0; i < n; ++i) {
            const auto noise = std::int64_t((rng() + (i/2048)*trial) % 151);
            a[i] = min + std::int64_t(i)*step + noise;
        }
        for (int j = 0; j < m; ++j) {
            const auto noise = std::int64_t(rng() % 139);
            b[j] = max - std::int64_t(m-1-j)*step - 139 + noise;
        }
        const auto l = d::profile(a, b, step, 1);
        const auto x = d::residual<std::uint32_t>(a, l.p, l.q, l.alo);
        auto y = d::residual<std::uint32_t>(b, l.p, l.q, l.blo);
        std::reverse(y.begin(), y.end());
        const auto z = d::tiled_band(x, y, false);
        const auto v = naive(a, b);
        assert(!z.best.empty() && z.cap.size() > 2);
        int known = 0;
        for (int k = 0; k < int(v.size()); ++k) {
            if (z.has(k)) {
                assert(I(z.best[k]) + l.alo + l.blo + l.p*k == v[k]);
                ++known;
            }
        }
        assert(known > 100);
        assert(bounded_monotone_min_plus(a, b) == v);
        ++cases;
    }
    // A value equal to the unsigned temporary sentinel is still feasible.
    const V a{min, min + 1, max - 2, max};
    const V b{max - 2, max - 2, max - 1, max};
    check(a, b);
    std::cout << cases << " public differential cases, 1650 forced tree checks, "
                 "66 structured route checks\n";
}
