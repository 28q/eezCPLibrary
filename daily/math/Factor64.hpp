#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/Factor64.hpp
// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {

namespace factor64_detail {
using U = std::uint64_t;
inline constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
inline constexpr U default_seed = 0xabcdef9286147339ULL;

inline U mul(U a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }

inline U pow(U a, U b, U n) {
    U r = 1;
    for (; b; b >>= 1, a = mul(a, a, n))
        if (b & 1) r = mul(r, a, n);
    return r;
}

inline U random(U& s) {
    U z = (s += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

inline U difference(U a, U b) { return a < b ? b - a : a - b; }

inline U split(U n, U& state) {
    constexpr U batch = 128, limit = U(1) << 19;
    for (;;) {
        const U c = 1 + random(state) % (n - 1);
        U y = 1 + random(state) % (n - 1);
        const auto step = [&](U x) {
            const U z = mul(x, x, n);
            return z < n - c ? z + c : z - (n - c);
        };
        U g = 1, x = 0, last = 0, len = 0;
        for (U r = 1; r <= limit && g == 1; r *= 2) {
            x = y;
            for (U i = 0; i < r; ++i) y = step(y);
            for (U i = 0; i < r && g == 1; i += len) {
                last = y;
                len = std::min(batch, r - i);
                U product = 1;
                for (U j = 0; j < len; ++j) {
                    y = step(y);
                    product = mul(product, difference(x, y), n);
                }
                g = std::gcd(product, n);
            }
        }
        if (g == n) {
            for (U j = 0; j < len; ++j) {
                last = step(last);
                g = std::gcd(difference(x, last), n);
                if (g > 1 && g < n) return g;
            }
        } else if (g > 1) return g;
    }
}

} // namespace factor64_detail

inline bool is_prime_64(std::uint64_t n) {
    using namespace factor64_detail;
    if (n < 2) return false;
    for (U p : bases) if (n % p == 0) return n == p;
    const int s = std::countr_zero(n - 1);
    const U d = (n - 1) >> s;
    for (U a : bases) {
        U x = pow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        for (int k = 1; k < s && x != n - 1; ++k) x = mul(x, x, n);
        if (x != n - 1) return false;
    }
    return true;
}

inline std::vector<std::uint64_t> factorize_64(
    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {
    using namespace factor64_detail;
    if (!n) throw std::invalid_argument("zero has no finite prime factorization");
    U state = seed ^ n;
    std::vector<U> factors;
    for (U p : bases)
        for (; n % p == 0; n /= p) factors.push_back(p);
    const auto visit = [&](const auto& self, U x) -> void {
        if (x == 1) return;
        if (is_prime_64(x)) { factors.push_back(x); return; }
        const U d = split(x, state);
        self(self, d);
        self(self, x / d);
    };
    visit(visit, n);
    std::sort(factors.begin(), factors.end());
    return factors;
}

inline std::vector<std::uint64_t> divisors_64(
    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {
    const auto p = factorize_64(n, seed);
    std::vector<std::uint64_t> result{1};
    for (std::size_t l = 0, r; l < p.size(); l = r) {
        r = l;
        const std::size_t old = result.size();
        std::uint64_t power = 1;
        for (; r < p.size() && p[r] == p[l]; ++r) {
            power *= p[l];
            for (std::size_t j = 0; j < old; ++j) {
                const auto d = result[j] * power; // A divisor of n.
                result.push_back(d);
            }
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}
} // namespace eez::daily
