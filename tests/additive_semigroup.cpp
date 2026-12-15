#include "../daily/math/additive_semigroup.hpp"
#include <cassert>
#include <random>

using eez::daily::AdditiveSemigroup;
using I = std::int64_t;
using U = std::uint64_t;

int main() {
    constexpr I hi = std::numeric_limits<I>::max();
    constexpr I lo = std::numeric_limits<I>::min();
    for (const auto& a : {std::vector<I>{}, std::vector<I>{0, 0}}) {
        const AdditiveSemigroup s(a);
        assert(s.contains(0) && !s.contains(1) && !s.contains(-1));
        assert(s.count_range(lo, hi) == 1);
        assert(s.count_range(1, hi) == 0);
    }
    assert(AdditiveSemigroup(std::vector<long long>{3, 5}).contains(8));
    assert(!AdditiveSemigroup(std::vector<int>{3, 5}).contains(7));
    const AdditiveSemigroup all({1, 0, hi});
    assert(all.count_leq(hi) == (U(1) << 63));
    assert(all.count_range(lo, -1) == 0);
    assert(all.count_range(lo, hi) == (U(1) << 63));
    assert(all.count_range(1, 0) == 0);
    const AdditiveSemigroup even({2, 6, 10});
    assert(even.count_leq(hi) == (U(1) << 62));
    assert(!even.contains(hi) && even.contains(hi - 1));
    // LLONG_MAX is reachable; another edge from it exceeds the domain.
    const AdditiveSemigroup endpoint({2, hi});
    assert(endpoint.contains(hi) && !endpoint.contains(hi - 2));
    assert(endpoint.count_leq(hi) == (U(1) << 62) + 1);
    // Residue 1 needs two copies of hi - 2, exceeding LLONG_MAX.
    const AdditiveSemigroup clipped({3, hi - 2});
    assert(clipped.contains(hi - 2) && !clipped.contains(hi));
    assert(clipped.count_range(hi - 2, hi) == 2);
    const AdditiveSemigroup huge_gcd({hi, 0, hi});
    assert(huge_gcd.count_leq(hi) == 2);
    assert(huge_gcd.contains(hi));
    try { AdditiveSemigroup huge({hi - 1, hi}); assert(false); }
    catch (const std::length_error&) {}
    try { AdditiveSemigroup bad({5, -1}); assert(false); }
    catch (const std::invalid_argument&) {}

    std::mt19937 rng(2371);
    for (int t = 0; t < 2500; ++t) {
        std::vector<I> a(rng() % 10);
        const int g = 1 + rng() % 6;
        for (I& x : a) x = g * (rng() % 30);
        const AdditiveSemigroup s(a);
        std::vector<bool> b(301);
        b[0] = true;
        U count = 0;
        for (int i = 0; i <= 300; ++i) {
            if (b[i]) for (I w : a) if (i + w <= 300) b[i + w] = true;
            count += b[i];
            assert(s.contains(i) == b[i]);
            assert(s.count_leq(i) == count);
        }
        for (int q = 0; q < 10; ++q) {
            const int l = int(rng() % 321) - 20, r = int(rng() % 321) - 20;
            U expected = 0;
            for (int i = std::max(0, l); i <= r; ++i) expected += b[i];
            assert(s.count_range(l, r) == expected);
        }
    }
}
