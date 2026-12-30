---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwinSupportHeight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinSupportHeight.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwinSupportHeight.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinSupportHeight.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_equal_support_height_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_equal_support_height_detail\ninline std::uint64_t maximum_equal_support_height(std::span<const\
    \ std::uint32_t> a,\n                                                  std::size_t\
    \ total_limit = 2000000) {\n    using namespace maximum_equal_support_height_detail;\n\
    \n    check(a.size());\n    U total = 0;\n    for (auto x : a)\n        total\
    \ += x;\n    if (total > total_limit || total >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"support table limit\");\n    U bad = std::numeric_limits<U>::max();\n\
    \    std::vector<U> dp(static_cast<std::size_t>(total) + 1, bad);\n    dp[0] =\
    \ 0;\n    U used = 0;\n    for (U x : a) {\n        auto nd = dp;\n        for\
    \ (U d = 0; d <= used; ++d)\n            if (dp[d] != bad) {\n               \
    \ auto upd = [&](U e, U v) {\n                    if (nd[e] == bad || nd[e] <\
    \ v)\n                        nd[e] = v;\n                };\n               \
    \ upd(d + x, dp[d]);\n                upd(d > x ? d - x : x - d, dp[d] + std::min(d,\
    \ x));\n            }\n        dp.swap(nd);\n        used += x;\n    }\n    return\
    \ dp[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinSupportHeight.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwinSupportHeight.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_equal_support_height_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_equal_support_height_detail\ninline std::uint64_t maximum_equal_support_height(std::span<const\
    \ std::uint32_t> a,\n                                                  std::size_t\
    \ total_limit = 2000000) {\n    using namespace maximum_equal_support_height_detail;\n\
    \n    check(a.size());\n    U total = 0;\n    for (auto x : a)\n        total\
    \ += x;\n    if (total > total_limit || total >= std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"support table limit\");\n    U bad = std::numeric_limits<U>::max();\n\
    \    std::vector<U> dp(static_cast<std::size_t>(total) + 1, bad);\n    dp[0] =\
    \ 0;\n    U used = 0;\n    for (U x : a) {\n        auto nd = dp;\n        for\
    \ (U d = 0; d <= used; ++d)\n            if (dp[d] != bad) {\n               \
    \ auto upd = [&](U e, U v) {\n                    if (nd[e] == bad || nd[e] <\
    \ v)\n                        nd[e] = v;\n                };\n               \
    \ upd(d + x, dp[d]);\n                upd(d > x ? d - x : x - d, dp[d] + std::min(d,\
    \ x));\n            }\n        dp.swap(nd);\n        used += x;\n    }\n    return\
    \ dp[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwinSupportHeight.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwinSupportHeight.hpp
layout: document
title: "\u6574\u6570\u5217\u3092\u4E8C\u3064\u306E\u7B49\u548C\u90E8\u5206\u96C6\u5408\
  \u306B\u5206\u3051\u308B\u6700\u5927\u5171\u901A\u548C"
---

各棒を左支柱、右支柱、不使用のいずれかに割り当てる。 左右の高さが等しいときの共通高さの最大を求める。

## API

名前空間は `eez::daily`。`maximum_equal_support_height(rods,total_limit=2000000)`。総長が制限を超えれば `length_error`。空支柱も高さ 0 の解。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwinSupportHeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_equal_support_height(A{1,2,3,6})==6);
}
~~~

## 正当性と計算量

高さ差 $d$ ごとに短い方の高さの最大値を持つ。同じ差で両側とも高い状態は常に有利。棒 $x$ を高い側に加えると差は $d+x$。低い側なら差は $|d-x|$、新しい短辺の増分は $\min(d,x)$。不使用も残し、最後に差 0 の最大値を得る。

棒数 $N$、正の総長 $S$ として時間 $O(NS)$、追加空間 $O(S)$。全長 0 なら時間 $O(N)$、追加空間 $O(1)$。
