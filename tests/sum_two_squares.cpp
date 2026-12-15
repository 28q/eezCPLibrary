#include "../daily/math/SumTwoSquares.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

using eez::daily::SumTwoSquares;
using eez::daily::TwoSquareOrder;
using U = std::uint64_t;
using W = __uint128_t;
using Pair = std::pair<U,U>;

static U power(U a, unsigned e) {
    W r = 1;
    while (e--) r *= a;
    assert(r <= std::numeric_limits<U>::max());
    return static_cast<U>(r);
}

static void check(U n, U canonical_count, U ordered_count) {
    const SumTwoSquares square(n);
    assert(square.count() == canonical_count && square.count(TwoSquareOrder::ordered) == ordered_count);
    const auto canonical = square.enumerate(), ordered = square.enumerate(TwoSquareOrder::ordered);
    assert(canonical.size() == canonical_count && ordered.size() == ordered_count);
    assert(std::is_sorted(canonical.begin(), canonical.end()) && std::is_sorted(ordered.begin(), ordered.end()));
    assert(std::adjacent_find(canonical.begin(), canonical.end()) == canonical.end());
    assert(std::adjacent_find(ordered.begin(), ordered.end()) == ordered.end());
    std::vector<Pair> expanded;
    for (const auto& [x,y] : canonical) {
        assert(x <= y && W(x)*x + W(y)*y == n);
        expanded.emplace_back(x,y);
        if (x != y) expanded.emplace_back(y,x);
    }
    std::sort(expanded.begin(), expanded.end());
    assert(expanded == ordered);
}

int main() {
    constexpr U limit = 36000;
    std::vector<std::vector<Pair>> truth(limit + 1);
    for (U x = 0; 2*x*x <= limit; ++x)
        for (U y = x; x*x+y*y <= limit; ++y) truth[x*x+y*y].emplace_back(x,y);
    std::size_t witnesses = 0;
    for (U n = 0; n <= limit; ++n) {
        const auto& expected = truth[n];
        const SumTwoSquares index(n);
        const auto pairs = index.enumerate();
        assert(index.count() == expected.size() && pairs == expected);
        std::vector<Pair> ordered;
        for (const auto& [x,y] : expected) {
            ordered.emplace_back(x,y);
            if (x != y) ordered.emplace_back(y,x);
        }
        std::sort(ordered.begin(), ordered.end());
        assert(index.count(TwoSquareOrder::ordered) == ordered.size());
        assert(index.enumerate(TwoSquareOrder::ordered) == ordered);
        witnesses += expected.size();
    }
    check(18446744073709551557ULL, 1, 2);
    check(18446744073709551533ULL, 1, 2);
    check(std::numeric_limits<U>::max(), 0, 0);
    check(std::numeric_limits<U>::max() - 1, 0, 0);
    check(U(1) << 63, 1, 1);
    check(U(1) << 62, 1, 2);
    check(power(5,27), 14, 28);
    check(power(13,11)*power(17,5), 36, 72);
    check(power(3,38), 1, 2);
    check(power(3,39), 0, 0);
    check(power(5,26), 14, 28);
    check(2*power(5,26), 14, 27);
    const U high_square = power((U(1)<<32)-1, 2);
    check(high_square, 41, 82); // Four split Fermat primes, each squared.
    std::cout << limit + 1 << " exhaustive values, " << witnesses << " canonical witnesses\n";
}
