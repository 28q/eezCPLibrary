#include "../daily/math/PrimeCombinatorics.hpp"
#include "../daily/math/PrimeSieve.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

using U = std::uint32_t;
using W = std::uint64_t;
using eez::daily::PrimeCombinatorics;
using eez::daily::PrimeSieve;

static void check_sieve() {
    assert(PrimeSieve(0).totients() == std::vector<U>{0});
    assert(PrimeSieve(0).mobius() == std::vector<int>{0});
    assert(!PrimeSieve(0).is_prime(0));
    assert(PrimeSieve(1).factorize(1).empty());
    constexpr U n = 10000;
    PrimeSieve sieve(n);
    assert(sieve.limit() == n && sieve.least_factor(0) == 0 && sieve.least_factor(1) == 1);
    const auto phi = sieve.totients();
    const auto mu = sieve.mobius();
    assert(phi[0] == 0 && mu[0] == 0);
    for (U x = 1; x <= n; ++x) {
        U t = x;
        std::vector<std::pair<U, int>> factors;
        for (U d = 2; d <= t / d; ++d) {
            if (t % d) continue;
            int e = 0;
            do { ++e; t /= d; } while (t % d == 0);
            factors.emplace_back(d, e);
        }
        if (t > 1) factors.emplace_back(t, 1);
        const bool prime = factors.size() == 1 && factors.front() == std::pair{x, 1};
        assert(sieve.factorize(x) == factors);
        assert(sieve.is_prime(x) == prime);
        assert(sieve.least_factor(x) == (x == 1 ? 1 : factors.front().first));
        assert(std::binary_search(sieve.primes().begin(), sieve.primes().end(), x) == prime);
        if (x <= 600) {
            U coprime = 0;
            for (U y = 1; y <= x; ++y) coprime += (std::gcd(x, y) == 1);
            assert(phi[x] == coprime);
        }
        int divisor_sum = 0;
        for (U d = 1; d <= x / d; ++d) if (x % d == 0) {
            divisor_sum += mu[d];
            if (d != x / d) divisor_sum += mu[x / d];
        }
        assert(divisor_sum == (x == 1));
    }
    const PrimeSieve large(1'000'000);
    assert(large.primes().size() == 78'498 && large.primes().back() == 999'983);
}

static void check_comb(U prime, U n) {
    const PrimeCombinatorics c(prime, n);
    assert(c.limit() == n && c.modulus() == prime);
    std::vector<std::vector<U>> pascal(n + 1, std::vector<U>(n + 1));
    W fact = 1;
    for (U i = 0; i <= n; ++i) {
        if (i) fact = fact * i % prime;
        assert(c.factorial(i) == fact);
        assert(fact * c.inv_factorial(i) % prime == 1);
        if (i) assert(W(i) * c.inverse(i) % prime == 1);
        pascal[i][0] = 1;
        for (U j = 1; j <= i; ++j)
            pascal[i][j] = (W(pascal[i - 1][j - 1]) + pascal[i - 1][j]) % prime;
        W falling = 1;
        for (U k = 0; k <= i; ++k) {
            assert(c.choose(i, k) == pascal[i][k]);
            assert(c.permute(i, k) == falling);
            falling = falling * (i - k) % prime;
        }
        assert(c.choose(i, i + 1) == 0 && c.permute(i, i + 1) == 0);
    }
    for (U i = 0; i <= n + 1; ++i) {
        assert(c.multi_choose(i, 0) == 1);
        for (U k = 1; k <= n + 1 - i; ++k)
            assert(c.multi_choose(i, k) == (i ? pascal[i + k - 1][k] : 0));
    }
}

int main() {
    check_sieve();
    check_comb(2, 0);
    for (U p : std::array<U, 9>{2, 3, 5, 31, 101, 103, 998244353, 1'000'000'007, 4'294'967'291U})
        check_comb(p, std::min<U>(p - 1, 200));
    for (const auto& [p, n] : std::array<std::pair<U, U>, 6>{
        {{0, 0}, {1, 0}, {4, 0}, {49, 3}, {2, 2}, {4'294'967'295U, 20}}}) {
        bool rejected = false;
        try { (void)PrimeCombinatorics(p, n); }
        catch (const std::invalid_argument&) { rejected = true; }
        assert(rejected);
    }
}
