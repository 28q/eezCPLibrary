---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LastStoneDiscrepancy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastStoneDiscrepancy.hpp
  bundledCode: "#line 2 \"daily/algorithm/LastStoneDiscrepancy.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LastStoneDiscrepancy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_last_stone_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_last_stone_detail\ninline std::uint64_t minimum_last_stone(std::span<const\
    \ std::uint32_t> p,\n                                        std::size_t half_sum_limit\
    \ = 2000000) {\n    using namespace minimum_last_stone_detail;\n\n    check(p.size());\n\
    \    U s = 0;\n    for (U x : p)\n        s += x;\n    U half = s / 2;\n    if\
    \ (half > half_sum_limit || half >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"subset sum table limit\");\n    std::vector<unsigned\
    \ char> have(static_cast<std::size_t>(half) + 1);\n    have[0] = 1;\n    for (U\
    \ x : p)\n        if (x && x <= half)\n            for (U j = half + 1; j-- >\
    \ x;)\n                if (have[j - x])\n                    have[j] = 1;\n  \
    \  while (!have[half])\n        --half;\n    return s - 2 * half;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastStoneDiscrepancy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LastStoneDiscrepancy.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_last_stone_detail {\nusing U = std::uint64_t;\ninline void\
    \ check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_last_stone_detail\ninline std::uint64_t minimum_last_stone(std::span<const\
    \ std::uint32_t> p,\n                                        std::size_t half_sum_limit\
    \ = 2000000) {\n    using namespace minimum_last_stone_detail;\n\n    check(p.size());\n\
    \    U s = 0;\n    for (U x : p)\n        s += x;\n    U half = s / 2;\n    if\
    \ (half > half_sum_limit || half >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"subset sum table limit\");\n    std::vector<unsigned\
    \ char> have(static_cast<std::size_t>(half) + 1);\n    have[0] = 1;\n    for (U\
    \ x : p)\n        if (x && x <= half)\n            for (U j = half + 1; j-- >\
    \ x;)\n                if (have[j - x])\n                    have[j] = 1;\n  \
    \  while (!have[half])\n        --half;\n    return s - 2 * half;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LastStoneDiscrepancy.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LastStoneDiscrepancy.hpp
layout: document
title: "\u4E8C\u8981\u7D20\u3092\u5DEE\u306B\u7F6E\u63DB\u3057\u3066\u6700\u7D42\u6B8B\
  \u91CF\u3092\u6700\u5C0F\u5316"
---

任意の 2 石 $a,b$ を選び、差の絶対値の石 1 個に置き換える。差 0 は消える。 石が高々 1 個になるまで操作したときの最小残量を求める。

## API

名前空間は `eez::daily`。`minimum_last_stone(weights,half_sum_limit=2000000)`。部分和表の半総量が制限超過なら `length_error`。空またはすべて消える場合は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LastStoneDiscrepancy.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_last_stone(A{2,7,4,1,8,1})==1);
}
~~~

## 正当性と計算量

どの衝突列でも最終値は元石の符号付き和の絶対値になる。絶対値最小の符号割当を選び、逆符号の石を順次ぶつけ、差は大きい側の符号で残す。同符号の正の石が 2 個以上だけ残ればその一つに属する元石すべての符号を反転すると絶対値は減り、最適性に反する。従って最小の 2 分割差は本当に達成でき、半総量以下の最大部分和を DP で求める。

正の総量 $S$、石数 $N$ に対して時間 $O(NS)$、追加空間 $O(S)$。全量 0 なら時間 $O(N)$、追加空間 $O(1)$。
