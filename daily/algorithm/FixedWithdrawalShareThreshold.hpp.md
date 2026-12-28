---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWithdrawalShareThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWithdrawalShareThreshold.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedWithdrawalShareThreshold.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWithdrawalShareThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> fixed_withdrawal_share_threshold(std::uint64_t\
    \ stock, std::uint64_t goal,\n                                               \
    \                      unsigned d = 10) {\n    using U = std::uint64_t;\n    if\
    \ (d < 2 || d > 10000)\n        throw std::out_of_range(\"loss denominator\");\n\
    \    if (goal > stock)\n        return std::nullopt;\n    if (!goal)\n       \
    \ return 0;\n    auto enough = [&](U k) {\n        U left = stock, own = 0;\n\
    \        while (left >= d) {\n            auto take = std::min(left, k);\n   \
    \         own += take;\n            left -= take;\n            left -= left /\
    \ d;\n            if (own >= goal)\n                return true;\n        }\n\
    \        return own + left >= goal;\n    };\n    U l = 1, r = stock;\n    while\
    \ (l < r) {\n        auto m = l + (r - l) / 2;\n        if (enough(m))\n     \
    \       r = m;\n        else\n            l = m + 1;\n    }\n    return l;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedWithdrawalShareThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedWithdrawalShareThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> fixed_withdrawal_share_threshold(std::uint64_t\
    \ stock, std::uint64_t goal,\n                                               \
    \                      unsigned d = 10) {\n    using U = std::uint64_t;\n    if\
    \ (d < 2 || d > 10000)\n        throw std::out_of_range(\"loss denominator\");\n\
    \    if (goal > stock)\n        return std::nullopt;\n    if (!goal)\n       \
    \ return 0;\n    auto enough = [&](U k) {\n        U left = stock, own = 0;\n\
    \        while (left >= d) {\n            auto take = std::min(left, k);\n   \
    \         own += take;\n            left -= take;\n            left -= left /\
    \ d;\n            if (own >= goal)\n                return true;\n        }\n\
    \        return own + left >= goal;\n    };\n    U l = 1, r = stock;\n    while\
    \ (l < r) {\n        auto m = l + (r - l) / 2;\n        if (enough(m))\n     \
    \       r = m;\n        else\n            l = m + 1;\n    }\n    return l;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedWithdrawalShareThreshold.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedWithdrawalShareThreshold.hpp
layout: document
title: "\u6BCE\u671D\u56FA\u5B9A\u500B\u6570\u3092\u53D6\u308A\u5915\u65B9\u306B\u6B8B\
  \u308A\u306E\u4E00\u5B9A\u5272\u5408\u304C\u6E1B\u308B\u5728\u5EAB\u3067\u3001\u76EE\
  \u6A19\u91CF\u3092\u5F97\u308B\u6700\u5C0F\u306E\u671D\u91CF\u3092\u6C42\u3081\u308B"
---

朝は設定した個数まで手元に取る。続いて残りの $1/D$ を切り捨てた個数が他方に渡る。空になるまで繰り返す。 最初の在庫から指定量以上を朝に確保できる最小の設定を返す。目標が初期在庫を超えれば解なし。

## API

`fixed_withdrawal_share_threshold(stock,goal,d=10)`。$2\le D\le10^4$。目標0なら0。

~~~cpp
#include "daily/algorithm/FixedWithdrawalShareThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_withdrawal_share_threshold(68,34)==3);
}
~~~

## 正当性と計算量

朝量が大きい過程の残りは各夕方に小さい過程以下で、他方に渡る量も各日以下。従って朝に取る総数は単調である。残量が $D$ 未満なら以後の減耗は0。残量が大きい間はほぼ比率 $1-1/D$ 以下で減るため、二分探索の各判定は全在庫個数を展開しない。

初期在庫 $V$ に対して時間 $O(D\log^2(V+2))$、空間 $O(1)$。
