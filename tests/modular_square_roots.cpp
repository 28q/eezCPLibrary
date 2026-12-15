#include "../daily/math/ModularSquareRoots.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U = std::uint64_t;
using W = __uint128_t;

static U square(U x, U m) { return static_cast<U>(W(x) * x % m); }

static void large(U a, U m, U expected) {
    const auto z = modular_square_roots(a, m);
    assert(z.modulus() == m && m % z.stride() == 0 && z.count() == expected);
    assert(!z.kth(z.count()));
    const auto r = z.residues();
    assert(std::is_sorted(r.begin(), r.end()));
    assert(std::adjacent_find(r.begin(), r.end()) == r.end());
    for (U x : r) {
        assert(x < z.stride());
        assert(square(x, m) == a % m);
        if (m > z.stride()) assert(square(x + z.stride(), m) == a % m);
    }
    if (expected) {
        for (U i : {U(0), expected / 2, expected - 1})
            assert(square(*z.kth(i), m) == a % m);
        assert(*z.kth(expected - 1) < m);
    }
}

int main() {
    for (U m = 1; m <= 450; ++m) {
        std::vector<std::vector<U>> oracle(m);
        for (U x = 0; x < m; ++x) oracle[square(x, m)].push_back(x);
        const bool prime = is_prime_64(m);
        for (U a = 0; a < m; ++a) {
            const auto z = modular_square_roots(a + 5 * m, m);
            assert(z.count() == oracle[a].size() && !z.kth(z.count()));
            for (U i = 0; i < z.count(); ++i) assert(z.kth(i) == oracle[a][i]);
            if (prime) {
                const auto r = modular_sqrt_prime(a + 2 * m, m);
                assert(r.has_value() == !oracle[a].empty());
                if (r) assert(std::binary_search(oracle[a].begin(), oracle[a].end(), *r));
            }
        }
    }
    constexpr U M = std::numeric_limits<U>::max();
    constexpr U P = 18446744073709551557ULL;
    large(M, 1, 1);
    large(0, U(1) << 63, U(1) << 31);
    large(1, U(1) << 63, 4);
    large(U(9) << 44, U(1) << 63, U(4) << 22);
    large(U(1) << 61, U(1) << 63, 0);
    large(1, M, 128);
    large(square(M - 100, M), M, 64); // M-100 shares factor 5 with M.
    large(square(M - 10, P), P, 2);
    large(0, P, 1);
    large(2, P, 0); // P is 5 mod 8.
    constexpr U Q = 12157665459056928801ULL; // 3^40
    large(0, Q, 3486784401ULL);
    large(49 * 531441ULL, Q, 1458);
    large(243, Q, 0);
    constexpr U mixed = (U(1) << 30) * 14348907 * 7;
    large(square(1234567, mixed), mixed, 16);
    large(square(4 * 9 * 1234567, mixed), mixed, 16 * 4 * 9);
    bool bad = false;
    try { (void)modular_square_roots(1, 0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    for (U p : {0, 1, 4, 9}) {
        bad = false;
        try { (void)modular_sqrt_prime(1, p); } catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
    }
}
