#include "../daily/geometry/PointLineCover.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Points = std::vector<IntPoint>;

static auto direction(IntPoint p, IntPoint q) {
    auto dx = p.x - q.x, dy = p.y - q.y;
    auto d = std::gcd(dx, dy);
    if (!d) return std::pair{dx, dy};
    if (dx < 0 || (dx == 0 && dy < 0)) d = -d;
    return std::pair{dx / d, dy / d};
}

static bool lies(IntPoint a, IntPoint b, IntPoint c) {
    return a == b ? a.y == c.y : c == a || direction(a, b) == direction(a, c);
}

static unsigned brute(const Points& p) {
    const unsigned n = p.size(), full = (1U << n) - 1;
    std::vector<unsigned> masks;
    for (unsigned i = 0; i < n; ++i)
        for (unsigned j = 0; j <= i; ++j) {
            unsigned mask = 0;
            for (unsigned c = 0; c < n; ++c)
                if (lies(p[i], p[j], p[c])) mask |= 1U << c;
            masks.push_back(mask);
        }
    std::vector<unsigned> dp(full + 1, n + 1);
    dp[0] = 0;
    for (unsigned have = 0; have < full; ++have)
        for (unsigned add : masks)
            dp[have | add] = std::min(dp[have | add], dp[have] + 1);
    return dp.back();
}

static void verify(const Points& p, std::size_t k, bool feasible) {
    const auto cover = point_line_cover(p, k);
    assert(cover.has_value() == feasible);
    if (!cover) return;
    assert(cover->size() <= k);
    for (const auto [a,b] : *cover) {
        assert(a < p.size() && b < p.size());
        if (a != b) assert(p[a] != p[b]);
    }
    for (const auto c : p)
        assert(std::any_of(cover->begin(), cover->end(), [&](auto line) {
            return lies(p[line.first], p[line.second], c);
        }));
}

int main() {
    verify({ {0,0}, {0,1}, {1,1}, {1,-1}, {2,2} }, 2, true);
    verify({ {0,0}, {1,0}, {2,1}, {1,1}, {2,3} }, 2, false);
    for (unsigned mask = 0; mask < (1U << 9); ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i)
            if (mask & (1U << i)) p.push_back({i / 3, i % 3});
        const unsigned best = brute(p);
        for (unsigned k = 0; k <= 5; ++k) verify(p, k, k >= best);
    }
    std::mt19937 rng(430961);
    for (int rep = 0; rep < 3300; ++rep) {
        Points p;
        const int n = rng() % 11, num_lines = 1 + rng() % 4;
        for (int i = 0; i < n; ++i) {
            const int x = int(rng() % 9) - 4, j = rng() % num_lines;
            if (rep % 3 == 0) p.push_back({x, (j - 2) * x + j});
            else if (rep % 3 == 1) p.push_back({x, int(rng() % 9) - 4});
            else p.push_back({x * 250000000LL, (int(rng() % 9) - 4) * 250000000LL});
        }
        const unsigned best = brute(p);
        verify(p, best, true);
        if (best) verify(p, best - 1, false);
    }
    const auto biggest = std::size_t(-1);
    verify({}, biggest, true);
    verify({ {1,2}, {1,2}, {1,2} }, 0, false);
    verify({ {1,2}, {1,2}, {1,2} }, biggest, true);
    bool threw = false;
    try { (void) point_line_cover(Points{ {0, -1000000001LL} }, 0); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    Points stress;
    for (int i = 0; i < 50000; ++i) {
        stress.push_back({i, 2 * i + 3});
        stress.push_back({i, -5 * i - 1});
    }
    verify(stress, 1, false);
    verify(stress, 2, true);
}
