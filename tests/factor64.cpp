#include "../daily/math/Factor64.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using U = std::uint64_t;
using namespace eez::daily;

static std::vector<U> trial(U n) {
    std::vector<U> out;
    for (U p = 2; p <= n / p; ++p)
        while (n % p == 0) { out.push_back(p); n /= p; }
    if (n > 1) out.push_back(n);
    return out;
}

static void planted(const std::vector<U>& factors, U seed) {
    __uint128_t prod = 1;
    for (U x : factors) prod *= x;
    assert(prod <= std::numeric_limits<U>::max());
    const U n = static_cast<U>(prod);
    const auto got = factorize_64(n, seed);
    assert(got == factors);
    for (U x : got) assert(is_prime_64(x));
    auto ds = divisors_64(n, seed + 1);
    assert(ds.front() == 1 && ds.back() == n);
    assert(std::adjacent_find(ds.begin(), ds.end()) == ds.end());
    for (std::size_t i = 0; i < ds.size(); ++i) {
        assert(n % ds[i] == 0);
        assert(__uint128_t(ds[i]) * ds[ds.size() - 1 - i] == prod);
    }
    std::size_t expected = 1;
    for (std::size_t i = 0, j; i < factors.size(); i = j) {
        for (j = i + 1; j < factors.size() && factors[j] == factors[i]; ++j) {}
        expected *= 1 + j - i;
    }
    assert(expected == ds.size());
}

int main() {
    constexpr int lim = 1000000;
    std::vector<bool> prime(lim + 1, true);
    prime[0] = prime[1] = false;
    for (int p = 2; p * p <= lim; ++p)
        if (prime[p]) for (int i = p * p; i <= lim; i += p) prime[i] = false;
    for (int n = 0; n <= lim; ++n) assert(is_prime_64(n) == prime[n]);
    for (int n = 1; n <= 30000; ++n) assert(factorize_64(n) == trial(n));
    for (int n = 1; n <= 1400; ++n) {
        std::vector<U> expected;
        for (int d = 1; d <= n; ++d) if (n % d == 0) expected.push_back(d);
        assert(divisors_64(n) == expected);
    }
    for (U n : {561ULL, 41041ULL, 3215031751ULL, 341550071728321ULL,
                3825123056546413051ULL, 18446744073709551615ULL}) assert(!is_prime_64(n));
    assert(is_prime_64(18446744073709551557ULL));
    planted({18446744073709551557ULL}, 17);
    planted({3, 5, 17, 257, 641, 65537, 6700417}, 18);
    planted(std::vector<U>(63, 2), 19);
    planted({4294967291ULL, 4294967291ULL}, 20);
    planted({2642239, 2642239, 2642239}, 21);
    std::mt19937_64 rng(12955);
    std::vector<U> wide;
    for (U p = 4294967295ULL; wide.size() < 28; p -= 2)
        if (trial(p) == std::vector<U>{p}) wide.push_back(p);
    for (int it = 0; it < 96; ++it) {
        U p = wide[rng() % wide.size()], q = wide[rng() % wide.size()];
        if (p > q) std::swap(p, q);
        planted({p, q}, rng());
    }
    bool bad = false;
    try { (void)divisors_64(0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
}
