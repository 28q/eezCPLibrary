---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/composite_binomial.cpp
    title: tests/composite_binomial.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/binomial_coefficient.test.cpp
    title: verify/verify-yosupo-math/binomial_coefficient.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/CompositeBinomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/CompositeBinomial.hpp
  bundledCode: "#line 2 \"daily/math/CompositeBinomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/CompositeBinomial.hpp.html\n\
    // Reusable binomial coefficient plan for an arbitrary positive modulus.\n\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#line 2 \"daily/math/Factor64.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n#line 4 \"\
    daily/math/Factor64.hpp\"\n#include <array>\n#include <bit>\n#line 8 \"daily/math/Factor64.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily\
    \ {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\ninline constexpr\
    \ std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline\
    \ constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U a, U b,\
    \ U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U pow(U a,\
    \ U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n      \
    \  if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U& s) {\n\
    \    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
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
    \    return result;\n}\n} // namespace eez::daily\n#line 12 \"daily/math/CompositeBinomial.hpp\"\
    \n\nnamespace eez::daily {\n\nclass CompositeBinomial {\npublic:\n    using Word\
    \ = std::uint64_t;\n\n    explicit CompositeBinomial(Word modulus, std::size_t\
    \ table_budget = 1'000'000,\n                               Word fallback_limit\
    \ = 100'000)\n        : modulus_(modulus), fallback_limit_(fallback_limit) {\n\
    \        if (modulus == 0) throw std::invalid_argument(\"zero binomial modulus\"\
    );\n        const auto primes = factorize_64(modulus);\n        for (std::size_t\
    \ i = 0; i < primes.size();) {\n            const Word p = primes[i];\n      \
    \      Word q = 1;\n            unsigned e = 0;\n            do {\n          \
    \      q *= p; // Always divides modulus.\n                ++e;\n            }\
    \ while (++i < primes.size() && primes[i] == p);\n            const Word other\
    \ = modulus / q;\n            // The CRT multiplier is 1 modulo q and 0 modulo\
    \ every other part.\n            Part part{p, q, other * power(other % q, q -\
    \ q/p - 1, q), e, {}, {}};\n            if (q <= table_budget && q <= part.unit.max_size())\
    \ {\n                table_budget -= std::size_t(q);\n                part.unit.assign(std::size_t(q),\
    \ 1);\n                part.inverse_unit.assign(std::size_t(q), 1);\n        \
    \        for (Word j = 1; j < q; ++j)\n                    part.unit[j] = j %\
    \ p == 0 ? part.unit[j-1] : mul(part.unit[j-1], j, q);\n                // All\
    \ units pair with their inverses, except the self-inverses.\n                part.inverse_unit.back()\
    \ = part.unit.back();\n                for (Word j = q - 1; j != 0; --j)\n   \
    \                 part.inverse_unit[j-1] = j % p == 0\n                      \
    \  ? part.inverse_unit[j] : mul(part.inverse_unit[j], j, q);\n            }\n\
    \            parts_.push_back(std::move(part));\n        }\n    }\n\n    [[nodiscard]]\
    \ Word modulus() const { return modulus_; }\n\n    [[nodiscard]] Word choose(Word\
    \ n, Word k) const {\n        if (k > n || modulus_ == 1) return 0;\n        k\
    \ = std::min(k, n - k);\n        if (k == 0) return 1;\n        Word answer =\
    \ 0;\n        for (const auto& c : parts_) {\n            // The p-adic exponent\
    \ is nonnegative, independently of the unit part.\n            const Word exponent\
    \ = valuation(n, c.p)\n                - valuation(k, c.p) - valuation(n-k, c.p);\n\
    \            if (exponent >= c.e) continue;\n            Word unit;\n        \
    \    if (!c.unit.empty()) {\n                unit = stripped(n, c, c.unit);\n\
    \                unit = mul(unit, stripped(k, c, c.inverse_unit), c.q);\n    \
    \            unit = mul(unit, stripped(n-k, c, c.inverse_unit), c.q);\n      \
    \      } else {\n                if (k > fallback_limit_)\n                  \
    \  throw std::length_error(\"binomial fallback step limit exceeded\");\n     \
    \           Word numerator = 1, denominator = 1;\n                for (Word i\
    \ = 1; i <= k; ++i) {\n                    Word a = n-k+i, b = i;\n          \
    \          while (a % c.p == 0) a /= c.p;\n                    while (b % c.p\
    \ == 0) b /= c.p;\n                    numerator = mul(numerator, a, c.q);\n \
    \                   denominator = mul(denominator, b, c.q);\n                }\n\
    \                unit = mul(numerator, power(denominator, c.q-c.q/c.p-1, c.q),\
    \ c.q);\n            }\n            const Word residue = mul(unit, power(c.p,\
    \ exponent, c.q), c.q);\n            answer = Word((Wide(answer) + mul(residue,\
    \ c.crt, modulus_)) % modulus_);\n        }\n        return answer;\n    }\n\n\
    private:\n    using Wide = __uint128_t;\n    struct Part {\n        Word p, q,\
    \ crt;\n        unsigned e;\n        std::vector<Word> unit, inverse_unit;\n \
    \   };\n    Word modulus_, fallback_limit_;\n    std::vector<Part> parts_;\n\n\
    \    static Word mul(Word a, Word b, Word m) { return Word(Wide(a) * b % m); }\n\
    \n    static Word power(Word a, Word n, Word m) {\n        Word result = 1;\n\
    \        while (n) {\n            if (n & 1) result = mul(result, a, m);\n   \
    \         n >>= 1;\n            if (n) a = mul(a, a, m);\n        }\n        return\
    \ result;\n    }\n\n    static Word valuation(Word n, Word p) {\n        Word\
    \ sum = 0;\n        while ((n /= p) != 0) sum += n;\n        return sum;\n   \
    \ }\n\n    static Word stripped(Word n, const Part& c, const std::vector<Word>&\
    \ table) {\n        Word result = 1;\n        while (n) {\n            if ((n\
    \ / c.q) & 1) result = mul(result, c.unit.back(), c.q);\n            result =\
    \ mul(result, table[n % c.q], c.q);\n            n /= c.p;\n        }\n      \
    \  return result;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/CompositeBinomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/CompositeBinomial.hpp.html\n\
    // Reusable binomial coefficient plan for an arbitrary positive modulus.\n\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n#include \"Factor64.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass CompositeBinomial {\npublic:\n    using Word = std::uint64_t;\n\
    \n    explicit CompositeBinomial(Word modulus, std::size_t table_budget = 1'000'000,\n\
    \                               Word fallback_limit = 100'000)\n        : modulus_(modulus),\
    \ fallback_limit_(fallback_limit) {\n        if (modulus == 0) throw std::invalid_argument(\"\
    zero binomial modulus\");\n        const auto primes = factorize_64(modulus);\n\
    \        for (std::size_t i = 0; i < primes.size();) {\n            const Word\
    \ p = primes[i];\n            Word q = 1;\n            unsigned e = 0;\n     \
    \       do {\n                q *= p; // Always divides modulus.\n           \
    \     ++e;\n            } while (++i < primes.size() && primes[i] == p);\n   \
    \         const Word other = modulus / q;\n            // The CRT multiplier is\
    \ 1 modulo q and 0 modulo every other part.\n            Part part{p, q, other\
    \ * power(other % q, q - q/p - 1, q), e, {}, {}};\n            if (q <= table_budget\
    \ && q <= part.unit.max_size()) {\n                table_budget -= std::size_t(q);\n\
    \                part.unit.assign(std::size_t(q), 1);\n                part.inverse_unit.assign(std::size_t(q),\
    \ 1);\n                for (Word j = 1; j < q; ++j)\n                    part.unit[j]\
    \ = j % p == 0 ? part.unit[j-1] : mul(part.unit[j-1], j, q);\n               \
    \ // All units pair with their inverses, except the self-inverses.\n         \
    \       part.inverse_unit.back() = part.unit.back();\n                for (Word\
    \ j = q - 1; j != 0; --j)\n                    part.inverse_unit[j-1] = j % p\
    \ == 0\n                        ? part.inverse_unit[j] : mul(part.inverse_unit[j],\
    \ j, q);\n            }\n            parts_.push_back(std::move(part));\n    \
    \    }\n    }\n\n    [[nodiscard]] Word modulus() const { return modulus_; }\n\
    \n    [[nodiscard]] Word choose(Word n, Word k) const {\n        if (k > n ||\
    \ modulus_ == 1) return 0;\n        k = std::min(k, n - k);\n        if (k ==\
    \ 0) return 1;\n        Word answer = 0;\n        for (const auto& c : parts_)\
    \ {\n            // The p-adic exponent is nonnegative, independently of the unit\
    \ part.\n            const Word exponent = valuation(n, c.p)\n               \
    \ - valuation(k, c.p) - valuation(n-k, c.p);\n            if (exponent >= c.e)\
    \ continue;\n            Word unit;\n            if (!c.unit.empty()) {\n    \
    \            unit = stripped(n, c, c.unit);\n                unit = mul(unit,\
    \ stripped(k, c, c.inverse_unit), c.q);\n                unit = mul(unit, stripped(n-k,\
    \ c, c.inverse_unit), c.q);\n            } else {\n                if (k > fallback_limit_)\n\
    \                    throw std::length_error(\"binomial fallback step limit exceeded\"\
    );\n                Word numerator = 1, denominator = 1;\n                for\
    \ (Word i = 1; i <= k; ++i) {\n                    Word a = n-k+i, b = i;\n  \
    \                  while (a % c.p == 0) a /= c.p;\n                    while (b\
    \ % c.p == 0) b /= c.p;\n                    numerator = mul(numerator, a, c.q);\n\
    \                    denominator = mul(denominator, b, c.q);\n               \
    \ }\n                unit = mul(numerator, power(denominator, c.q-c.q/c.p-1, c.q),\
    \ c.q);\n            }\n            const Word residue = mul(unit, power(c.p,\
    \ exponent, c.q), c.q);\n            answer = Word((Wide(answer) + mul(residue,\
    \ c.crt, modulus_)) % modulus_);\n        }\n        return answer;\n    }\n\n\
    private:\n    using Wide = __uint128_t;\n    struct Part {\n        Word p, q,\
    \ crt;\n        unsigned e;\n        std::vector<Word> unit, inverse_unit;\n \
    \   };\n    Word modulus_, fallback_limit_;\n    std::vector<Part> parts_;\n\n\
    \    static Word mul(Word a, Word b, Word m) { return Word(Wide(a) * b % m); }\n\
    \n    static Word power(Word a, Word n, Word m) {\n        Word result = 1;\n\
    \        while (n) {\n            if (n & 1) result = mul(result, a, m);\n   \
    \         n >>= 1;\n            if (n) a = mul(a, a, m);\n        }\n        return\
    \ result;\n    }\n\n    static Word valuation(Word n, Word p) {\n        Word\
    \ sum = 0;\n        while ((n /= p) != 0) sum += n;\n        return sum;\n   \
    \ }\n\n    static Word stripped(Word n, const Part& c, const std::vector<Word>&\
    \ table) {\n        Word result = 1;\n        while (n) {\n            if ((n\
    \ / c.q) & 1) result = mul(result, c.unit.back(), c.q);\n            result =\
    \ mul(result, table[n % c.q], c.q);\n            n /= c.p;\n        }\n      \
    \  return result;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/CompositeBinomial.hpp
  requiredBy:
  - tests/composite_binomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/binomial_coefficient.test.cpp
documentation_of: daily/math/CompositeBinomial.hpp
layout: document
title: "\u5408\u6210\u6570\u6CD5\u3092\u542B\u3080\u4E8C\u9805\u4FC2\u6570"
---

非負整数 $n,k$ と正の法 $m$ に対して、二項係数 $\binom nk$ を $m$ で割った剰余を求める。
法が素数でなくても同じ法で複数回照会できる。法と照会引数は `uint64_t`。GNU拡張の128ビット整数型を使う。

## API

- `eez::daily::CompositeBinomial(modulus, table_budget = 1'000'000, fallback_limit = 100'000)`：
  法の素因数分解を行い、素因数の昇順に表を準備します。
  法が0なら `invalid_argument`。
  各素数冪 q は予算から q 枠を使い、枠ごとに64ビット値を2個（計16バイト）保持します。
  残予算に収まらない素数冪は表を作らず、他の素数冪の評価は妨げません。
- `modulus()`：設定した法。
- `choose(n,k)`：二項係数を法で割った剰余。法が1、または `k>n` なら0。
  表のない素数冪ごとに、$K=\min(k,n-k)$ 項の積と単元の逆元1回で求める。
  その素数冪で剰余が0と分かる場合を除き、項数が `fallback_limit` を超えると
  `length_error` になります。大きな法と大きな k の全組合せを対象とした実装ではありません。

## 計算量

前計算では法の素因数分解に加え、各素数冪 $q$ に $O(\log q)$ 回の剰余演算と、実際に確保した表の枠数に比例する時間・領域を使う。各素数冪の管理情報は定数領域。

照会は素数冪 $q=p^e$ ごとに以下の時間を使い、中国剰余定理で合成する。

- 表あり、または $q$ での剰余が0：$O(1+\log_p(n+1))$。
- 表なしで剰余が非零：$O((K+1)(1+\log_p(n+1))+\log q)$。末尾の項は分母の単元部分を累乗で1回反転する費用。
- $k=0$・$k>n$・$m=1$ は素数冪を処理せず、定数時間。

```cpp
#include <cassert>
#include "daily/math/CompositeBinomial.hpp"

int main() {
    const eez::daily::CompositeBinomial plan(72);
    assert(plan.choose(10, 3) == 48);
    assert(plan.choose(4, 8) == 0);
}
```
