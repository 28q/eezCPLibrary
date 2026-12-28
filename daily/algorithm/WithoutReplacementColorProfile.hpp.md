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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WithoutReplacementColorProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WithoutReplacementColorProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/WithoutReplacementColorProfile.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/WithoutReplacementColorProfile.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \n#line 2 \"daily/math/PrimeCombinatorics.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#line 9 \"daily/math/PrimeCombinatorics.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrimeCombinatorics {\n    using U = std::uint32_t;\n\
    \    using W = std::uint64_t;\n\n    U p_;\n    static bool is_prime(U p) {\n\
    \        if (p < 2) return false;\n        for (U d = 2; d <= p / d; ++d) if (p\
    \ % d == 0) return false;\n        return true;\n    }\n\n    U mul(U a, U b)\
    \ const { return W(a) * b % p_; }\n    U power(U a, U e) const {\n        U r\
    \ = 1;\n        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a);\n\
    \        return r;\n    }\n\n    std::vector<U> fact_, inv_fact_;\n\npublic:\n\
    \    PrimeCombinatorics(U p, U n) : p_(p) {\n        if (!is_prime(p) || n >=\
    \ p) throw std::invalid_argument(\"need prime p and limit below p\");\n      \
    \  if (n >= fact_.max_size()) throw std::length_error(\"factorial table too large\"\
    );\n        fact_.resize(std::size_t(n) + 1);\n        inv_fact_.resize(fact_.size());\n\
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
    \ + k - 1), k);\n    }\n};\n\n}  // namespace eez::daily\n#line 9 \"daily/algorithm/WithoutReplacementColorProfile.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> without_replacement_color_profile(std::span<const\
    \ std::uint32_t> counts) {\n    using U = std::uint64_t;\n    constexpr unsigned\
    \ mod = 998244353;\n    unsigned n = 0, colors = 0;\n    for (auto x : counts)\
    \ {\n        if (x > 50000 - n)\n            throw std::length_error(\"total population\"\
    );\n        n += x;\n        colors += x != 0;\n    }\n    std::vector<unsigned>\
    \ h(n + 1), out(n + 1), active;\n    for (auto x : counts)\n        if (x && !h[x]++)\n\
    \            active.push_back(x);\n    PrimeCombinatorics comb(mod, n);\n    for\
    \ (unsigned k = 1; k <= n; ++k) {\n        U missed = 0;\n        for (auto f\
    \ : active)\n            missed = (missed + U(h[f]) * comb.choose(n - f, k)) %\
    \ mod;\n        auto inv = U(comb.factorial(k)) * comb.factorial(n - k) % mod\
    \ * comb.inv_factorial(n) % mod;\n        out[k] = static_cast<unsigned>((colors\
    \ + mod - missed * inv % mod) % mod);\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WithoutReplacementColorProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WithoutReplacementColorProfile.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \n#include \"../math/PrimeCombinatorics.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::vector<std::uint32_t> without_replacement_color_profile(std::span<const\
    \ std::uint32_t> counts) {\n    using U = std::uint64_t;\n    constexpr unsigned\
    \ mod = 998244353;\n    unsigned n = 0, colors = 0;\n    for (auto x : counts)\
    \ {\n        if (x > 50000 - n)\n            throw std::length_error(\"total population\"\
    );\n        n += x;\n        colors += x != 0;\n    }\n    std::vector<unsigned>\
    \ h(n + 1), out(n + 1), active;\n    for (auto x : counts)\n        if (x && !h[x]++)\n\
    \            active.push_back(x);\n    PrimeCombinatorics comb(mod, n);\n    for\
    \ (unsigned k = 1; k <= n; ++k) {\n        U missed = 0;\n        for (auto f\
    \ : active)\n            missed = (missed + U(h[f]) * comb.choose(n - f, k)) %\
    \ mod;\n        auto inv = U(comb.factorial(k)) * comb.factorial(n - k) % mod\
    \ * comb.inv_factorial(n) % mod;\n        out[k] = static_cast<unsigned>((colors\
    \ + mod - missed * inv % mod) % mod);\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/math/PrimeCombinatorics.hpp
  isVerificationFile: false
  path: daily/algorithm/WithoutReplacementColorProfile.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WithoutReplacementColorProfile.hpp
layout: document
title: "\u975E\u5FA9\u5143\u62BD\u51FA\u306E\u500B\u6570\u3054\u3068\u306B\u3001\u5F97\
  \u3089\u308C\u308B\u8272\u306E\u7A2E\u985E\u6570\u306E\u671F\u5F85\u5024\u3092\u6C42\
  \u3081\u308B"
---

各色の品の個数が与えられる。個体を区別し、全体から一様にちょうど $K$ 個を非復元抽出する。 抽出サイズ $K=0,\ldots,N$ ごとの異色数の期待値を法998244353で返す。

## API

`without_replacement_color_profile(counts)`。在庫総数は5万以下、在庫0の色は無視。

~~~cpp
#include "daily/algorithm/WithoutReplacementColorProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,1};auto a=without_replacement_color_profile(c);assert(a[0]==0 && a[1]==1 && a[3]==2);
}
~~~

## 正当性と計算量

頻度 $f$ の色が出ない確率は $\binom{N-f}K/\binom NK$。期待値の線形性で各色の出現確率を足す。異なる正の頻度数は $O(\sqrt N)$ なので、頻度ごとに色の数をまとめて全 $K$ に反映できる。

入力色数 $C$、異なる正頻度数 $F$ に対し時間 $O(C+N(F+1))$、空間 $O(N)$。
