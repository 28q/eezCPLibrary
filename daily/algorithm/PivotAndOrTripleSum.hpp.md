---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PivotAndOrTripleSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotAndOrTripleSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PivotAndOrTripleSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PivotAndOrTripleSum.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline std::uint32_t pivot_and_or_triple_sum(std::span<const\
    \ std::uint64_t> a,\n                                             std::uint32_t\
    \ mod = 1000000007) {\n    if (!mod)\n        throw std::invalid_argument(\"nonzero\
    \ modulus\");\n    using U = std::uint64_t;\n    std::array<U, 64> cnt{}, w{};\n\
    \    w[0] = 1 % mod;\n    for (int j = 1; j < 64; ++j)\n        w[j] = 2 * w[j\
    \ - 1] % mod;\n    for (auto x : a)\n        for (unsigned j = 0; j < 64; ++j)\n\
    \            cnt[j] += (x >> j) & 1U;\n    U ans = 0, n = a.size() % mod;\n  \
    \  for (auto x : a) {\n        U p = 0, q = 0;\n        for (unsigned j = 0; j\
    \ < 64; ++j) {\n            U part = (cnt[j] % mod) * w[j] % mod;\n          \
    \  if ((x >> j) & 1U) {\n                p = (p + part) % mod;\n             \
    \   q = (q + n * w[j]) % mod;\n            } else\n                q = (q + part)\
    \ % mod;\n        }\n        ans = (ans + p * q) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PivotAndOrTripleSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PivotAndOrTripleSum.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\n\
    namespace eez::daily {\ninline std::uint32_t pivot_and_or_triple_sum(std::span<const\
    \ std::uint64_t> a,\n                                             std::uint32_t\
    \ mod = 1000000007) {\n    if (!mod)\n        throw std::invalid_argument(\"nonzero\
    \ modulus\");\n    using U = std::uint64_t;\n    std::array<U, 64> cnt{}, w{};\n\
    \    w[0] = 1 % mod;\n    for (int j = 1; j < 64; ++j)\n        w[j] = 2 * w[j\
    \ - 1] % mod;\n    for (auto x : a)\n        for (unsigned j = 0; j < 64; ++j)\n\
    \            cnt[j] += (x >> j) & 1U;\n    U ans = 0, n = a.size() % mod;\n  \
    \  for (auto x : a) {\n        U p = 0, q = 0;\n        for (unsigned j = 0; j\
    \ < 64; ++j) {\n            U part = (cnt[j] % mod) * w[j] % mod;\n          \
    \  if ((x >> j) & 1U) {\n                p = (p + part) % mod;\n             \
    \   q = (q + n * w[j]) % mod;\n            } else\n                q = (q + part)\
    \ % mod;\n        }\n        ans = (ans + p * q) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PivotAndOrTripleSum.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PivotAndOrTripleSum.hpp
layout: document
title: "\u540C\u3058\u4E3B\u8EF8\u3092\u6301\u3064 AND \u3068 OR \u306E\u7A4D\u3092\
  \u3059\u3079\u3066\u306E\u4E09\u3064\u7D44\u306B\u3064\u3044\u3066\u8DB3\u3059"
---

非負整数列を与える。重複を許す順序付き添字 $(i,j,k)$ ごとに、$a_i$ と $a_j$ のビット積、$a_i$ と $a_k$ のビット和を求めて二値を掛ける。 全三つ組にわたる総和を指定した正整数で割った余りを返す。

## API

`pivot_and_or_triple_sum(a,mod=1000000007)`。入力は64ビット非負、法は任意の正32ビット整数。

~~~cpp
#include "daily/algorithm/PivotAndOrTripleSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{1,7}; assert(pivot_and_or_triple_sum(a)==128);
}
~~~

## 正当性と計算量

主軸 $i$ が固定なら $j,k$ は独立なので、AND の合計と OR の合計を先に求めて掛ける。主軸の立ったビットは AND にそのビットが立った要素数だけ、OR に全件分寄与する。立っていないビットは OR にだけ要素数分寄与。

ビット幅を $W$ として時間 $O(WN)$、空間 $O(W)$。
