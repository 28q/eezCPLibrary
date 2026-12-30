---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedMajorityFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedMajorityFlips.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedMajorityFlips.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedMajorityFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_weighted_majority_flips_detail {\n\
    using U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_weighted_majority_flips_detail\ninline std::optional<std::uint64_t>\n\
    minimum_weighted_majority_flips(std::span<const std::uint32_t> a, std::span<const\
    \ std::uint32_t> b,\n                                std::span<const std::uint32_t>\
    \ w, std::size_t limit = 2000000) {\n    using namespace minimum_weighted_majority_flips_detail;\n\
    \n    check(a.size());\n    check(b.size());\n    check(w.size());\n    if (a.size()\
    \ != b.size() || a.size() != w.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    U sum = 0;\n    for (auto x : w)\n        sum += x;\n\
    \    if (sum > limit)\n        throw std::length_error(\"weight DP limit\");\n\
    \    if (!sum)\n        return std::nullopt;\n    U goal = sum / 2 + 1, bad =\
    \ std::numeric_limits<U>::max();\n    std::vector<U> d(static_cast<std::size_t>(goal)\
    \ + 1, bad);\n    d[0] = 0;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n\
    \        U c = a[i] > b[i] ? 0 : U(b[i] - a[i]) / 2 + 1;\n        if (c > b[i])\n\
    \            continue;\n        for (U s = goal + 1; s-- > 0;)\n            if\
    \ (d[s] != bad) {\n                U t = std::min(goal, s + w[i]);\n         \
    \       d[t] = std::min(d[t], d[s] + c);\n            }\n    }\n    if (d[goal]\
    \ == bad)\n        return std::nullopt;\n    return d[goal];\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedMajorityFlips.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedMajorityFlips.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace minimum_weighted_majority_flips_detail {\n\
    using U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_weighted_majority_flips_detail\ninline std::optional<std::uint64_t>\n\
    minimum_weighted_majority_flips(std::span<const std::uint32_t> a, std::span<const\
    \ std::uint32_t> b,\n                                std::span<const std::uint32_t>\
    \ w, std::size_t limit = 2000000) {\n    using namespace minimum_weighted_majority_flips_detail;\n\
    \n    check(a.size());\n    check(b.size());\n    check(w.size());\n    if (a.size()\
    \ != b.size() || a.size() != w.size())\n        throw std::invalid_argument(\"\
    different lengths\");\n    U sum = 0;\n    for (auto x : w)\n        sum += x;\n\
    \    if (sum > limit)\n        throw std::length_error(\"weight DP limit\");\n\
    \    if (!sum)\n        return std::nullopt;\n    U goal = sum / 2 + 1, bad =\
    \ std::numeric_limits<U>::max();\n    std::vector<U> d(static_cast<std::size_t>(goal)\
    \ + 1, bad);\n    d[0] = 0;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n\
    \        U c = a[i] > b[i] ? 0 : U(b[i] - a[i]) / 2 + 1;\n        if (c > b[i])\n\
    \            continue;\n        for (U s = goal + 1; s-- > 0;)\n            if\
    \ (d[s] != bad) {\n                U t = std::min(goal, s + w[i]);\n         \
    \       d[t] = std::min(d[t], d[s] + c);\n            }\n    }\n    if (d[goal]\
    \ == bad)\n        return std::nullopt;\n    return d[goal];\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedMajorityFlips.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedMajorityFlips.hpp
layout: document
title: "\u5C40\u6240\u591A\u6570\u6C7A\u3092\u53CD\u8EE2\u3057\u3066\u91CD\u307F\u4ED8\
  \u304D\u591A\u6570\u3092\u5B9F\u73FE\u3059\u308B\u6700\u5C0F\u5909\u66F4\u6570"
---

各箱に A 個体・B 個体と重みがある。1 手で B の 1 個を A に変える。箱は A の個数が B を厳密に超えるとその重みを獲得する。 獲得重みを全体の過半数にする最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_weighted_majority_flips(a,b,weight,weight_limit=2000000)`。空でも過半数は必要なので不可能な場合は `nullopt`。長さ不一致は `invalid_argument`、重み総和の上限超は `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/WeightedMajorityFlips.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_weighted_majority_flips(A{1,0},A{2,4},A{3,2})==1);
}
~~~

## 正当性と計算量

既に優勢な箱は無料。そうでない箱を獲得する費用は、1 回で差が 2 変わるため $\lfloor(B-A)/2\rfloor+1$。両陣営 0 の箱は獲得できない。箱内で余分に変換しても重みは増えないので、各箱を固定費用・重みの 0/1 選択として、目標重みで打ち切る DP を行う。

箱数 $N$、正の総重み $W$ として時間 $O(NW)$、追加空間 $O(W)$。重み 0 の場合は時間 $O(N)$、追加空間 $O(1)$。
