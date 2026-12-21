---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeSieve.hpp
    title: "\u7D20\u6570\u7BE9\u30FB\u6700\u5C0F\u7D20\u56E0\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n  \
    \  using U = std::uint32_t;\n    using W = std::uint64_t;\n\n    U p_;\n    static\
    \ bool is_prime(U p) {\n        if (p < 2) return false;\n        for (U d = 2;\
    \ d <= p / d; ++d) if (p % d == 0) return false;\n        return true;\n    }\n\
    \n    U mul(U a, U b) const { return W(a) * b % p_; }\n    U power(U a, U e) const\
    \ {\n        U r = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r\
    \ = mul(r, a);\n        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\
    \npublic:\n    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p)\
    \ || n >= p) throw std::invalid_argument(\"need prime p and limit below p\");\n\
    \        if (n >= fact_.max_size()) throw std::length_error(\"factorial table\
    \ too large\");\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
    \        fact_[0] = 1;\n        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i\
    \ - 1], i);\n        inv_fact_[n] = power(fact_[n], p_ - 2);\n        for (U i\
    \ = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);\n    }\n\n    U modulus()\
    \ const { return p_; }\n    U limit() const { return static_cast<U>(fact_.size()\
    \ - 1); }\n    U factorial(U n) const {\n        assert(n <= limit());\n     \
    \   return fact_[n];\n    }\n    U inv_factorial(U n) const {\n        assert(n\
    \ <= limit());\n        return inv_fact_[n];\n    }\n    U inverse(U n) const\
    \ {\n        assert(n > 0 && n <= limit());\n        return mul(inv_fact_[n],\
    \ fact_[n - 1]);\n    }\n    U choose(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) :\
    \ 0;\n    }\n    U permute(U n, U k) const {\n        assert(n <= limit());\n\
    \        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;\n    }\n    U multi_choose(U\
    \ n, U k) const {\n        if (k == 0) return 1;\n        if (n == 0) return 0;\n\
    \        assert(W(n) + k - 1 <= limit());\n        return choose(static_cast<U>(W(n)\
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PrimeSieve.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html\n\n#line\
    \ 8 \"daily/math/PrimeSieve.hpp\"\n#include <utility>\n#line 10 \"daily/math/PrimeSieve.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrimeSieve {\n    std::vector<std::uint32_t>\
    \ least_, primes_;\n\npublic:\n    explicit PrimeSieve(std::uint32_t n) {\n  \
    \      if (n >= least_.max_size()) throw std::length_error(\"prime sieve too large\"\
    );\n        least_.resize(std::size_t(n) + 1);\n        if (n >= 1) least_[1]\
    \ = 1;\n        for (std::uint64_t i = 2; i <= n; ++i) {\n            const auto\
    \ x = static_cast<std::uint32_t>(i);\n            if (!least_[x]) {\n        \
    \        least_[x] = x;\n                primes_.push_back(x);\n            }\n\
    \            for (auto p : primes_) {\n                const std::uint64_t y =\
    \ i * p;\n                if (y > n) break;\n                least_[y] = p;\n\
    \                if (p == least_[x]) break;\n            }\n        }\n    }\n\
    \n    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size()\
    \ - 1); }\n    const std::vector<std::uint32_t>& primes() const { return primes_;\
    \ }\n    std::uint32_t least_factor(std::uint32_t x) const {\n        assert(x\
    \ <= limit());\n        return least_[x];\n    }\n    bool is_prime(std::uint32_t\
    \ x) const { return x >= 2 && least_factor(x) == x; }\n\n    std::vector<std::pair<std::uint32_t,\
    \ int>> factorize(std::uint32_t x) const {\n        assert(1 <= x && x <= limit());\n\
    \        std::vector<std::pair<std::uint32_t, int>> result;\n        while (x\
    \ > 1) {\n            const auto p = least_[x];\n            if (result.empty()\
    \ || result.back().first != p) result.emplace_back(p, 0);\n            ++result.back().second;\n\
    \            x /= p;\n        }\n        return result;\n    }\n\n    std::vector<std::uint32_t>\
    \ totients() const {\n        std::vector<std::uint32_t> phi(least_.size());\n\
    \        if (limit() >= 1) phi[1] = 1;\n        for (std::size_t x = 2; x < phi.size();\
    \ ++x) {\n            const auto p = least_[x];\n            const auto q = x\
    \ / p;\n            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);\n        }\n\
    \        return phi;\n    }\n\n    std::vector<int> mobius() const {\n       \
    \ std::vector<int> mu(least_.size());\n        if (limit() >= 1) mu[1] = 1;\n\
    \        for (std::size_t x = 2; x < mu.size(); ++x) {\n            const auto\
    \ p = least_[x];\n            const auto q = x / p;\n            mu[x] = least_[q]\
    \ == p ? 0 : -mu[q];\n        }\n        return mu;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 3 \"tests/daily_math_fundamentals.cpp\"\n\n#include <algorithm>\n\
    #include <array>\n#line 8 \"tests/daily_math_fundamentals.cpp\"\n#include <numeric>\n\
    #line 12 \"tests/daily_math_fundamentals.cpp\"\n\nusing U = std::uint32_t;\nusing\
    \ W = std::uint64_t;\nusing eez::daily::PrimeCombinatorics;\nusing eez::daily::PrimeSieve;\n\
    \nstatic void check_sieve() {\n    assert(PrimeSieve(0).totients() == std::vector<U>{0});\n\
    \    assert(PrimeSieve(0).mobius() == std::vector<int>{0});\n    assert(!PrimeSieve(0).is_prime(0));\n\
    \    assert(PrimeSieve(1).factorize(1).empty());\n    constexpr U n = 10000;\n\
    \    PrimeSieve sieve(n);\n    assert(sieve.limit() == n && sieve.least_factor(0)\
    \ == 0 && sieve.least_factor(1) == 1);\n    const auto phi = sieve.totients();\n\
    \    const auto mu = sieve.mobius();\n    assert(phi[0] == 0 && mu[0] == 0);\n\
    \    for (U x = 1; x <= n; ++x) {\n        U t = x;\n        std::vector<std::pair<U,\
    \ int>> factors;\n        for (U d = 2; d <= t / d; ++d) {\n            if (t\
    \ % d) continue;\n            int e = 0;\n            do { ++e; t /= d; } while\
    \ (t % d == 0);\n            factors.emplace_back(d, e);\n        }\n        if\
    \ (t > 1) factors.emplace_back(t, 1);\n        const bool prime = factors.size()\
    \ == 1 && factors.front() == std::pair{x, 1};\n        assert(sieve.factorize(x)\
    \ == factors);\n        assert(sieve.is_prime(x) == prime);\n        assert(sieve.least_factor(x)\
    \ == (x == 1 ? 1 : factors.front().first));\n        assert(std::binary_search(sieve.primes().begin(),\
    \ sieve.primes().end(), x) == prime);\n        if (x <= 600) {\n            U\
    \ coprime = 0;\n            for (U y = 1; y <= x; ++y) coprime += (std::gcd(x,\
    \ y) == 1);\n            assert(phi[x] == coprime);\n        }\n        int divisor_sum\
    \ = 0;\n        for (U d = 1; d <= x / d; ++d) if (x % d == 0) {\n           \
    \ divisor_sum += mu[d];\n            if (d != x / d) divisor_sum += mu[x / d];\n\
    \        }\n        assert(divisor_sum == (x == 1));\n    }\n    const PrimeSieve\
    \ large(1'000'000);\n    assert(large.primes().size() == 78'498 && large.primes().back()\
    \ == 999'983);\n}\n\nstatic void check_comb(U prime, U n) {\n    const PrimeCombinatorics\
    \ c(prime, n);\n    assert(c.limit() == n && c.modulus() == prime);\n    std::vector<std::vector<U>>\
    \ pascal(n + 1, std::vector<U>(n + 1));\n    W fact = 1;\n    for (U i = 0; i\
    \ <= n; ++i) {\n        if (i) fact = fact * i % prime;\n        assert(c.factorial(i)\
    \ == fact);\n        assert(fact * c.inv_factorial(i) % prime == 1);\n       \
    \ if (i) assert(W(i) * c.inverse(i) % prime == 1);\n        pascal[i][0] = 1;\n\
    \        for (U j = 1; j <= i; ++j)\n            pascal[i][j] = (W(pascal[i -\
    \ 1][j - 1]) + pascal[i - 1][j]) % prime;\n        W falling = 1;\n        for\
    \ (U k = 0; k <= i; ++k) {\n            assert(c.choose(i, k) == pascal[i][k]);\n\
    \            assert(c.permute(i, k) == falling);\n            falling = falling\
    \ * (i - k) % prime;\n        }\n        assert(c.choose(i, i + 1) == 0 && c.permute(i,\
    \ i + 1) == 0);\n    }\n    for (U i = 0; i <= n + 1; ++i) {\n        assert(c.multi_choose(i,\
    \ 0) == 1);\n        for (U k = 1; k <= n + 1 - i; ++k)\n            assert(c.multi_choose(i,\
    \ k) == (i ? pascal[i + k - 1][k] : 0));\n    }\n}\n\nint main() {\n    check_sieve();\n\
    \    check_comb(2, 0);\n    for (U p : std::array<U, 9>{2, 3, 5, 31, 101, 103,\
    \ 998244353, 1'000'000'007, 4'294'967'291U})\n        check_comb(p, std::min<U>(p\
    \ - 1, 200));\n    for (const auto& [p, n] : std::array<std::pair<U, U>, 6>{\n\
    \        {{0, 0}, {1, 0}, {4, 0}, {49, 3}, {2, 2}, {4'294'967'295U, 20}}}) {\n\
    \        bool rejected = false;\n        try { (void)PrimeCombinatorics(p, n);\
    \ }\n        catch (const std::invalid_argument&) { rejected = true; }\n     \
    \   assert(rejected);\n    }\n}\n"
  code: "#include \"../daily/math/PrimeCombinatorics.hpp\"\n#include \"../daily/math/PrimeSieve.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nusing U = std::uint32_t;\nusing W = std::uint64_t;\nusing eez::daily::PrimeCombinatorics;\n\
    using eez::daily::PrimeSieve;\n\nstatic void check_sieve() {\n    assert(PrimeSieve(0).totients()\
    \ == std::vector<U>{0});\n    assert(PrimeSieve(0).mobius() == std::vector<int>{0});\n\
    \    assert(!PrimeSieve(0).is_prime(0));\n    assert(PrimeSieve(1).factorize(1).empty());\n\
    \    constexpr U n = 10000;\n    PrimeSieve sieve(n);\n    assert(sieve.limit()\
    \ == n && sieve.least_factor(0) == 0 && sieve.least_factor(1) == 1);\n    const\
    \ auto phi = sieve.totients();\n    const auto mu = sieve.mobius();\n    assert(phi[0]\
    \ == 0 && mu[0] == 0);\n    for (U x = 1; x <= n; ++x) {\n        U t = x;\n \
    \       std::vector<std::pair<U, int>> factors;\n        for (U d = 2; d <= t\
    \ / d; ++d) {\n            if (t % d) continue;\n            int e = 0;\n    \
    \        do { ++e; t /= d; } while (t % d == 0);\n            factors.emplace_back(d,\
    \ e);\n        }\n        if (t > 1) factors.emplace_back(t, 1);\n        const\
    \ bool prime = factors.size() == 1 && factors.front() == std::pair{x, 1};\n  \
    \      assert(sieve.factorize(x) == factors);\n        assert(sieve.is_prime(x)\
    \ == prime);\n        assert(sieve.least_factor(x) == (x == 1 ? 1 : factors.front().first));\n\
    \        assert(std::binary_search(sieve.primes().begin(), sieve.primes().end(),\
    \ x) == prime);\n        if (x <= 600) {\n            U coprime = 0;\n       \
    \     for (U y = 1; y <= x; ++y) coprime += (std::gcd(x, y) == 1);\n         \
    \   assert(phi[x] == coprime);\n        }\n        int divisor_sum = 0;\n    \
    \    for (U d = 1; d <= x / d; ++d) if (x % d == 0) {\n            divisor_sum\
    \ += mu[d];\n            if (d != x / d) divisor_sum += mu[x / d];\n        }\n\
    \        assert(divisor_sum == (x == 1));\n    }\n    const PrimeSieve large(1'000'000);\n\
    \    assert(large.primes().size() == 78'498 && large.primes().back() == 999'983);\n\
    }\n\nstatic void check_comb(U prime, U n) {\n    const PrimeCombinatorics c(prime,\
    \ n);\n    assert(c.limit() == n && c.modulus() == prime);\n    std::vector<std::vector<U>>\
    \ pascal(n + 1, std::vector<U>(n + 1));\n    W fact = 1;\n    for (U i = 0; i\
    \ <= n; ++i) {\n        if (i) fact = fact * i % prime;\n        assert(c.factorial(i)\
    \ == fact);\n        assert(fact * c.inv_factorial(i) % prime == 1);\n       \
    \ if (i) assert(W(i) * c.inverse(i) % prime == 1);\n        pascal[i][0] = 1;\n\
    \        for (U j = 1; j <= i; ++j)\n            pascal[i][j] = (W(pascal[i -\
    \ 1][j - 1]) + pascal[i - 1][j]) % prime;\n        W falling = 1;\n        for\
    \ (U k = 0; k <= i; ++k) {\n            assert(c.choose(i, k) == pascal[i][k]);\n\
    \            assert(c.permute(i, k) == falling);\n            falling = falling\
    \ * (i - k) % prime;\n        }\n        assert(c.choose(i, i + 1) == 0 && c.permute(i,\
    \ i + 1) == 0);\n    }\n    for (U i = 0; i <= n + 1; ++i) {\n        assert(c.multi_choose(i,\
    \ 0) == 1);\n        for (U k = 1; k <= n + 1 - i; ++k)\n            assert(c.multi_choose(i,\
    \ k) == (i ? pascal[i + k - 1][k] : 0));\n    }\n}\n\nint main() {\n    check_sieve();\n\
    \    check_comb(2, 0);\n    for (U p : std::array<U, 9>{2, 3, 5, 31, 101, 103,\
    \ 998244353, 1'000'000'007, 4'294'967'291U})\n        check_comb(p, std::min<U>(p\
    \ - 1, 200));\n    for (const auto& [p, n] : std::array<std::pair<U, U>, 6>{\n\
    \        {{0, 0}, {1, 0}, {4, 0}, {49, 3}, {2, 2}, {4'294'967'295U, 20}}}) {\n\
    \        bool rejected = false;\n        try { (void)PrimeCombinatorics(p, n);\
    \ }\n        catch (const std::invalid_argument&) { rejected = true; }\n     \
    \   assert(rejected);\n    }\n}\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  - daily/math/PrimeSieve.hpp
  isVerificationFile: false
  path: tests/daily_math_fundamentals.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_math_fundamentals.cpp
layout: document
redirect_from:
- /library/tests/daily_math_fundamentals.cpp
- /library/tests/daily_math_fundamentals.cpp.html
title: tests/daily_math_fundamentals.cpp
---
