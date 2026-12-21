---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/Factor64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline\
    \ constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\n\
    inline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a,\
    \ U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U\
    \ a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n   \
    \     if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s)\
    \ {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 3 \"tests/factor64.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/factor64.cpp\"\n#include <limits>\n#include\
    \ <random>\n#line 9 \"tests/factor64.cpp\"\n\nusing U = std::uint64_t;\nusing\
    \ namespace eez::daily;\n\nstatic std::vector<U> trial(U n) {\n    std::vector<U>\
    \ out;\n    for (U p = 2; p <= n / p; ++p)\n        while (n % p == 0) { out.push_back(p);\
    \ n /= p; }\n    if (n > 1) out.push_back(n);\n    return out;\n}\n\nstatic void\
    \ planted(const std::vector<U>& factors, U seed) {\n    __uint128_t prod = 1;\n\
    \    for (U x : factors) prod *= x;\n    assert(prod <= std::numeric_limits<U>::max());\n\
    \    const U n = static_cast<U>(prod);\n    const auto got = factorize_64(n, seed);\n\
    \    assert(got == factors);\n    for (U x : got) assert(is_prime_64(x));\n  \
    \  auto ds = divisors_64(n, seed + 1);\n    assert(ds.front() == 1 && ds.back()\
    \ == n);\n    assert(std::adjacent_find(ds.begin(), ds.end()) == ds.end());\n\
    \    for (std::size_t i = 0; i < ds.size(); ++i) {\n        assert(n % ds[i] ==\
    \ 0);\n        assert(__uint128_t(ds[i]) * ds[ds.size() - 1 - i] == prod);\n \
    \   }\n    std::size_t expected = 1;\n    for (std::size_t i = 0, j; i < factors.size();\
    \ i = j) {\n        for (j = i + 1; j < factors.size() && factors[j] == factors[i];\
    \ ++j) {}\n        expected *= 1 + j - i;\n    }\n    assert(expected == ds.size());\n\
    }\n\nint main() {\n    constexpr int lim = 1000000;\n    std::vector<bool> prime(lim\
    \ + 1, true);\n    prime[0] = prime[1] = false;\n    for (int p = 2; p * p <=\
    \ lim; ++p)\n        if (prime[p]) for (int i = p * p; i <= lim; i += p) prime[i]\
    \ = false;\n    for (int n = 0; n <= lim; ++n) assert(is_prime_64(n) == prime[n]);\n\
    \    for (int n = 1; n <= 30000; ++n) assert(factorize_64(n) == trial(n));\n \
    \   for (int n = 1; n <= 1400; ++n) {\n        std::vector<U> expected;\n    \
    \    for (int d = 1; d <= n; ++d) if (n % d == 0) expected.push_back(d);\n   \
    \     assert(divisors_64(n) == expected);\n    }\n    for (U n : {561ULL, 41041ULL,\
    \ 3215031751ULL, 341550071728321ULL,\n                3825123056546413051ULL,\
    \ 18446744073709551615ULL}) assert(!is_prime_64(n));\n    assert(is_prime_64(18446744073709551557ULL));\n\
    \    planted({18446744073709551557ULL}, 17);\n    planted({3, 5, 17, 257, 641,\
    \ 65537, 6700417}, 18);\n    planted(std::vector<U>(63, 2), 19);\n    planted({4294967291ULL,\
    \ 4294967291ULL}, 20);\n    planted({2642239, 2642239, 2642239}, 21);\n    std::mt19937_64\
    \ rng(12955);\n    std::vector<U> wide;\n    for (U p = 4294967295ULL; wide.size()\
    \ < 28; p -= 2)\n        if (trial(p) == std::vector<U>{p}) wide.push_back(p);\n\
    \    for (int it = 0; it < 96; ++it) {\n        U p = wide[rng() % wide.size()],\
    \ q = wide[rng() % wide.size()];\n        if (p > q) std::swap(p, q);\n      \
    \  planted({p, q}, rng());\n    }\n    bool bad = false;\n    try { (void)divisors_64(0);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n}\n"
  code: "#include \"../daily/math/Factor64.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <stdexcept>\n\
    #include <vector>\n\nusing U = std::uint64_t;\nusing namespace eez::daily;\n\n\
    static std::vector<U> trial(U n) {\n    std::vector<U> out;\n    for (U p = 2;\
    \ p <= n / p; ++p)\n        while (n % p == 0) { out.push_back(p); n /= p; }\n\
    \    if (n > 1) out.push_back(n);\n    return out;\n}\n\nstatic void planted(const\
    \ std::vector<U>& factors, U seed) {\n    __uint128_t prod = 1;\n    for (U x\
    \ : factors) prod *= x;\n    assert(prod <= std::numeric_limits<U>::max());\n\
    \    const U n = static_cast<U>(prod);\n    const auto got = factorize_64(n, seed);\n\
    \    assert(got == factors);\n    for (U x : got) assert(is_prime_64(x));\n  \
    \  auto ds = divisors_64(n, seed + 1);\n    assert(ds.front() == 1 && ds.back()\
    \ == n);\n    assert(std::adjacent_find(ds.begin(), ds.end()) == ds.end());\n\
    \    for (std::size_t i = 0; i < ds.size(); ++i) {\n        assert(n % ds[i] ==\
    \ 0);\n        assert(__uint128_t(ds[i]) * ds[ds.size() - 1 - i] == prod);\n \
    \   }\n    std::size_t expected = 1;\n    for (std::size_t i = 0, j; i < factors.size();\
    \ i = j) {\n        for (j = i + 1; j < factors.size() && factors[j] == factors[i];\
    \ ++j) {}\n        expected *= 1 + j - i;\n    }\n    assert(expected == ds.size());\n\
    }\n\nint main() {\n    constexpr int lim = 1000000;\n    std::vector<bool> prime(lim\
    \ + 1, true);\n    prime[0] = prime[1] = false;\n    for (int p = 2; p * p <=\
    \ lim; ++p)\n        if (prime[p]) for (int i = p * p; i <= lim; i += p) prime[i]\
    \ = false;\n    for (int n = 0; n <= lim; ++n) assert(is_prime_64(n) == prime[n]);\n\
    \    for (int n = 1; n <= 30000; ++n) assert(factorize_64(n) == trial(n));\n \
    \   for (int n = 1; n <= 1400; ++n) {\n        std::vector<U> expected;\n    \
    \    for (int d = 1; d <= n; ++d) if (n % d == 0) expected.push_back(d);\n   \
    \     assert(divisors_64(n) == expected);\n    }\n    for (U n : {561ULL, 41041ULL,\
    \ 3215031751ULL, 341550071728321ULL,\n                3825123056546413051ULL,\
    \ 18446744073709551615ULL}) assert(!is_prime_64(n));\n    assert(is_prime_64(18446744073709551557ULL));\n\
    \    planted({18446744073709551557ULL}, 17);\n    planted({3, 5, 17, 257, 641,\
    \ 65537, 6700417}, 18);\n    planted(std::vector<U>(63, 2), 19);\n    planted({4294967291ULL,\
    \ 4294967291ULL}, 20);\n    planted({2642239, 2642239, 2642239}, 21);\n    std::mt19937_64\
    \ rng(12955);\n    std::vector<U> wide;\n    for (U p = 4294967295ULL; wide.size()\
    \ < 28; p -= 2)\n        if (trial(p) == std::vector<U>{p}) wide.push_back(p);\n\
    \    for (int it = 0; it < 96; ++it) {\n        U p = wide[rng() % wide.size()],\
    \ q = wide[rng() % wide.size()];\n        if (p > q) std::swap(p, q);\n      \
    \  planted({p, q}, rng());\n    }\n    bool bad = false;\n    try { (void)divisors_64(0);\
    \ } catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n}\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: tests/factor64.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/factor64.cpp
layout: document
redirect_from:
- /library/tests/factor64.cpp
- /library/tests/factor64.cpp.html
title: tests/factor64.cpp
---
