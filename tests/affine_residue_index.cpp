#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>
#include "../daily/math/AffineResidueIndex.hpp"

using Index = eez::daily::AffineResidueIndex;
using U = Index::Word;
using W = __uint128_t;

void verify(U n, U m, U a, U b, bool exhaustive) {
    const Index seq(n, m, a, b);
    assert(seq.size() == n);
    std::vector<std::pair<U, U>> order;
    for (U i = 0; i < n; ++i) order.emplace_back((W(a) * i + b) % m, i);
    std::sort(order.begin(), order.end());
    assert(!seq.kth(n));
    if (n == 0) assert(!seq.minimum());
    else assert(seq.minimum() == order.front().first);
    const auto compare = [&](U t) {
        const auto lo = std::lower_bound(order.begin(), order.end(), std::pair<U,U>{t, 0});
        assert(seq.count_below(t) == U(lo - order.begin()));
        const auto hits = seq.occurrences(t);
        if (lo == order.end() || lo->first != t) assert(!hits);
        else {
            const auto hi = std::upper_bound(order.begin(), order.end(),
                std::pair<U,U>{t, std::numeric_limits<U>::max()});
            assert(hits && hits->first == lo->second && hits->count == U(hi - lo));
            assert(hits->period == m / std::gcd(a, m));
            for (auto it = lo; it != hi; ++it)
                assert(it->second == hits->first + hits->period * (it - lo));
        }
    };
    compare(0);
    compare(m);
    if (exhaustive) for (U t = 1; t < m; ++t) compare(t);
    for (U i = 0; i < n; ++i) {
        if (!exhaustive) compare(order[i].first);
        const auto hit = seq.kth(i);
        assert(hit && hit->value == order[i].first && hit->index == order[i].second);
    }
}

int main() {
    constexpr U max = std::numeric_limits<U>::max();
    std::uint64_t literal = 0;
    for (U m = 1; m <= 25; ++m)
        for (U a = 0; a < m; ++a)
            for (U b = 0; b < m; ++b)
                for (U n = 0; n <= m + 2; ++n, ++literal)
                    verify(n, m, a, b, true);
    assert(literal == 122200);
    std::mt19937_64 rng(1937);
    for (int i = 0; i < 350; ++i) {
        const U m = rng() | 1;
        verify(rng() % 32, m, rng(), rng(), false);
    }
    verify(20, max, max - 1, 0, false);
    verify(20, max, max / 2, max - 1, false);
    const Index reverse(max, max, max - 1, max - 1);
    assert(reverse.minimum() == 0);
    for (U x : {U(0), U(1), max / 2, max - 2, max - 1}) {
        assert(reverse.count_below(x) == x);
        assert(reverse.kth(x)->index == max - 1 - x);
        assert(reverse.occurrences(x)->count == 1);
    }
    const Index constant(max, max, 0, max - 1);
    assert(constant.count_below(max - 1) == 0 && constant.count_below(max) == max);
    assert(constant.kth(max - 1)->index == max - 1);
    assert(constant.occurrences(max - 1)->count == max);
    const Index parity(max, 2, 1, 1);
    assert(parity.count_below(1) == max / 2);
    assert(parity.kth(max - 1)->index == max - 1);
    try {
        (void)Index(0, 0, 0, 0);
        assert(false);
    } catch (const std::invalid_argument&) {}
}
