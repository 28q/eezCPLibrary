---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeCombinatorics.hpp
    title: "\u7D20\u6570\u6CD5\u306E\u7D44\u5408\u305B\u30FB\u9806\u5217"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoamingOccupancyCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoamingOccupancyCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoamingOccupancyCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoamingOccupancyCount.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\n#line 2 \"daily/math/PrimeCombinatorics.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 8 \"daily/math/PrimeCombinatorics.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n\
    \    using U = std::uint32_t;\n    using W = std::uint64_t;\n\n    U p_;\n   \
    \ static bool is_prime(U p) {\n        if (p < 2) return false;\n        for (U\
    \ d = 2; d <= p / d; ++d) if (p % d == 0) return false;\n        return true;\n\
    \    }\n\n    U mul(U a, U b) const { return W(a) * b % p_; }\n    U power(U a,\
    \ U e) const {\n        U r = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if\
    \ (e & 1) r = mul(r, a);\n        return r;\n    }\n\n    std::vector<U> fact_,\
    \ inv_fact_;\n\npublic:\n    PrimeCombinatorics(U p, U n) : p_(p) {\n        if\
    \ (!is_prime(p) || n >= p) throw std::invalid_argument(\"need prime p and limit\
    \ below p\");\n        if (n >= fact_.max_size()) throw std::length_error(\"factorial\
    \ table too large\");\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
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
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 7 \"daily/algorithm/RoamingOccupancyCount.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t roaming_occupancy_count(unsigned\
    \ n, std::uint64_t k) {\n    constexpr std::uint32_t mod = 1000000007;\n    if\
    \ (!n || n > 200000)\n        throw std::out_of_range(\"room count\");\n    if\
    \ (n == 1)\n        return !k;\n    if (n == 2)\n        return k % 2 ? 2 : 1;\n\
    \    PrimeCombinatorics c(mod, n);\n    std::uint64_t ans = k != 1;\n    for (unsigned\
    \ d = 1; d < n && d <= k; ++d)\n        ans = (ans + std::uint64_t(c.choose(n,\
    \ d)) * c.choose(n - 1, d)) % mod;\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoamingOccupancyCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoamingOccupancyCount.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\n#include \"../math/PrimeCombinatorics.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t roaming_occupancy_count(unsigned\
    \ n, std::uint64_t k) {\n    constexpr std::uint32_t mod = 1000000007;\n    if\
    \ (!n || n > 200000)\n        throw std::out_of_range(\"room count\");\n    if\
    \ (n == 1)\n        return !k;\n    if (n == 2)\n        return k % 2 ? 2 : 1;\n\
    \    PrimeCombinatorics c(mod, n);\n    std::uint64_t ans = k != 1;\n    for (unsigned\
    \ d = 1; d < n && d <= k; ++d)\n        ans = (ans + std::uint64_t(c.choose(n,\
    \ d)) * c.choose(n - 1, d)) % mod;\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/RoamingOccupancyCount.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoamingOccupancyCount.hpp
layout: document
title: "\u4E00\u90E8\u5C4B\u4E00\u4EBA\u304B\u3089\u3061\u3087\u3046\u3069\u6307\u5B9A\
  \u56DE\u6570\u79FB\u52D5\u3057\u305F\u5F8C\u306E\u5360\u6709\u6570\u30D9\u30AF\u30C8\
  \u30EB\u3092\u6570\u3048\u308B"
---

番号付きの $N$ 部屋に一人ずついる。一手で一人を別の任意の部屋に移す。人の名前は最後に区別しない。 ちょうど $K$ 手後の相異なる占有数ベクトルの個数を法1000000007で返す。

## API

`roaming_occupancy_count(n,k)`。部屋数1〜20万、手数は非負64ビット。

~~~cpp
#include "daily/algorithm/RoamingOccupancyCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(roaming_occupancy_count(3,2)==10 && roaming_occupancy_count(3,1)==6);
}
~~~

## 正当性と計算量

空室が $d$ のベクトルへの最少手数は $d$。空室を選び、残る部屋へ人数を正に配って $\binom Nd\binom{N-1}d$ 通り。3室以上では非零手の一移動を第三の部屋経由に置き換えて一手延ばせ、二手往復も使える。初期状態には二手・三手の周回があり、一手だけは戻れない。2室では移動数の偶奇で状態が決まる。

時間・空間 $O(N)$。
