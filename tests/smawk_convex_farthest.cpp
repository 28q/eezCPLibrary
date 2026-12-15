#include "../daily/algorithm/Smawk.hpp"
#include "../daily/geometry/ConvexFarthest.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using P = eez::daily::ConvexFarthestPoint;
using eez::daily::convex_farthest_vertices;
using eez::daily::smawk;
using I = __int128_t;
using U = __uint128_t;

static auto square_distance(P a, P b) {
    const auto absdiff = [](std::int64_t a, std::int64_t b) {
        const auto x = static_cast<std::uint64_t>(a) ^ (std::uint64_t(1) << 63);
        const auto y = static_cast<std::uint64_t>(b) ^ (std::uint64_t(1) << 63);
        return x < y ? y - x : x - y;
    };
    const U x = absdiff(a.x, b.x), y = absdiff(a.y, b.y);
    const U xx = x * x, yy = y * y;
    std::array<std::uint64_t, 5> limbs{};
    std::uint64_t carry = 0;
    for (unsigned k = 0; k < 4; ++k) {
        carry += std::uint32_t(xx >> (32*k));
        carry += std::uint32_t(yy >> (32*k));
        limbs[4-k] = std::uint32_t(carry);
        carry >>= 32;
    }
    limbs[0] = carry;
    return limbs;
}

static I turn(P a, P b, P c) {
    return (I(b.x)-a.x)*(I(c.y)-a.y) - (I(b.y)-a.y)*(I(c.x)-a.x);
}

static std::vector<P> hull(std::vector<P> p) {
    std::sort(p.begin(), p.end(), [](P a, P b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });
    p.erase(std::unique(p.begin(), p.end(), [](P a, P b) { return a.x == b.x && a.y == b.y; }), p.end());
    if (p.size() < 3) return p;
    std::vector<P> out;
    const auto add = [&](P v, std::size_t from) {
        while (out.size() >= from + 2 && turn(out[out.size()-2], out.back(), v) <= 0) out.pop_back();
        out.push_back(v);
    };
    for (P v : p) add(v, 0);
    const auto from = out.size() - 1;
    for (std::size_t j = p.size() - 1; j-- > 0;) add(p[j], from);
    out.pop_back();
    return out;
}

static std::size_t geometry_rows;
static void polygon(const std::vector<P>& p) {
    const auto ans = convex_farthest_vertices(p);
    assert(ans.size() == p.size());
    for (std::size_t i = 0; i < p.size(); ++i) {
        auto j = (i + 1) % p.size();
        for (std::size_t off = 2; off < p.size(); ++off) {
            const auto k = (i + off) % p.size();
            if (square_distance(p[i], p[k]) > square_distance(p[i], p[j])) j = k;
        }
        assert(ans[i] == j);
        ++geometry_rows;
    }
}

int main() {
    std::mt19937 rng(853811);
    std::size_t matrix_rows = 0;
    for (int t = 0; t < 1500; ++t) {
        const std::size_t n = 1 + rng() % 80, m = 1 + rng() % 120;
        std::vector<int> centers(n);
        for (int& x : centers) x = rng() % (m * 2 + 2);
        std::sort(centers.begin(), centers.end());
        const auto value = [&](std::size_t i, std::size_t j) {
            const int d = int(2*j) - centers[i];
            return -d*d*int(1 + i % 11);
        };
        const auto better = [&](std::size_t i, std::size_t j, std::size_t k) {
            return value(i, j) > value(i, k);
        };
        const auto got = smawk(n, m, better);
        for (std::size_t i = 0; i < n; ++i) {
            std::size_t k = 0;
            for (std::size_t j = 1; j < m; ++j) if (better(i, j, k)) k = j;
            assert(k == got[i]);
            ++matrix_rows;
        }
    }
    const int non_monge[2][2] = {{0, 100}, {0, 1}};
    assert((smawk(2, 2, [&](auto i, auto a, auto b) { return non_monge[i][a] > non_monge[i][b]; }) ==
            std::vector<std::size_t>{1, 1}));
    std::size_t comparisons = 0;
    const auto ties = [&](auto, auto, auto) { ++comparisons; return false; };
    assert(smawk(0, 0, ties).empty());
    assert(smawk(200000, 200001, ties) == std::vector<std::size_t>(200000));
    assert(comparisons < 10 * 400001);
    bool bad = false;
    try { (void)smawk(1, 0, ties); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);

    constexpr auto L = std::numeric_limits<std::int64_t>::min();
    constexpr auto H = std::numeric_limits<std::int64_t>::max();
    polygon({}); polygon({{L, H}}); polygon({{L, L}, {H, H}});
    polygon({{L, L}, {H, L}, {H, H}, {L, H}});
    polygon({{L, H}, {H, H}, {H, L}, {L, L}});
    for (int t = 0; t < 4700; ++t) {
        std::vector<P> points;
        const unsigned n = 4 + rng() % 60;
        for (unsigned i = 0; i < n; ++i)
            points.push_back({int(rng() % 4097) - 2048, int(rng() % 4097) - 2048});
        auto p = hull(points);
        if (t % 2) std::reverse(p.begin(), p.end());
        std::rotate(p.begin(), p.begin() + rng() % p.size(), p.end());
        if (t % 3 == 0)
            for (auto& e : p) {
                e.x = static_cast<std::int64_t>(I(e.x) * (I(1) << 52) - (e.x == 2048));
                e.y = static_cast<std::int64_t>(I(e.y) * (I(1) << 52) - (e.y == 2048));
            }
        polygon(p);
    }
    constexpr std::size_t n = 500000;
    std::vector<P> p;
    p.reserve(n);
    for (std::int64_t i = 0; i < static_cast<std::int64_t>(n); ++i) p.push_back({i, i*i});
    const auto got = convex_farthest_vertices(p);
    for (std::size_t i = 0; i < n; ++i) {
        // On this arc x and y both increase; distance is monotone on each side of i.
        const auto left = square_distance(p[i], p.front()), right = square_distance(p[i], p.back());
        if (left != right) assert(got[i] == (left > right ? 0 : n-1));
        else assert(got[i] == (i + 1 == n ? 0 : n-1));
    }
    std::cout << matrix_rows << " matrix rows and " << geometry_rows << " polygon rows\n";
}
