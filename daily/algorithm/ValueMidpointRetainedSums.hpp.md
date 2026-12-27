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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ValueMidpointRetainedSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueMidpointRetainedSums.hpp
  bundledCode: "#line 2 \"daily/algorithm/ValueMidpointRetainedSums.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ValueMidpointRetainedSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> value_midpoint_retained_sums(std::span<const\
    \ std::int32_t> v) {\n    using S = std::int64_t;\n    if (v.size() > 1000000)\n\
    \        throw std::length_error(\"sum limit\");\n    if (v.empty())\n       \
    \ return {};\n    std::vector<std::int32_t> a(v.begin(), v.end());\n    std::sort(a.begin(),\
    \ a.end());\n    std::vector<S> sum(a.size() + 1), ans;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n        sum[i + 1] = sum[i] + a[i];\n    using P\
    \ = std::pair<std::size_t, std::size_t>;\n    std::vector<P> stack{P{0, a.size()}};\n\
    \    while (!stack.empty()) {\n        auto [l, r] = stack.back();\n        stack.pop_back();\n\
    \        ans.push_back(sum[r] - sum[l]);\n        if (a[l] == a[r - 1])\n    \
    \        continue;\n        auto mid = S(a[l]) + (S(a[r - 1]) - a[l]) / 2;\n \
    \       auto at = static_cast<std::size_t>(std::upper_bound(a.begin() + l, a.begin()\
    \ + r, mid) - a.begin());\n        stack.emplace_back(l, at);\n        stack.emplace_back(at,\
    \ r);\n    }\n    std::sort(ans.begin(), ans.end());\n    ans.erase(std::unique(ans.begin(),\
    \ ans.end()), ans.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ValueMidpointRetainedSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ValueMidpointRetainedSums.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t> value_midpoint_retained_sums(std::span<const\
    \ std::int32_t> v) {\n    using S = std::int64_t;\n    if (v.size() > 1000000)\n\
    \        throw std::length_error(\"sum limit\");\n    if (v.empty())\n       \
    \ return {};\n    std::vector<std::int32_t> a(v.begin(), v.end());\n    std::sort(a.begin(),\
    \ a.end());\n    std::vector<S> sum(a.size() + 1), ans;\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n        sum[i + 1] = sum[i] + a[i];\n    using P\
    \ = std::pair<std::size_t, std::size_t>;\n    std::vector<P> stack{P{0, a.size()}};\n\
    \    while (!stack.empty()) {\n        auto [l, r] = stack.back();\n        stack.pop_back();\n\
    \        ans.push_back(sum[r] - sum[l]);\n        if (a[l] == a[r - 1])\n    \
    \        continue;\n        auto mid = S(a[l]) + (S(a[r - 1]) - a[l]) / 2;\n \
    \       auto at = static_cast<std::size_t>(std::upper_bound(a.begin() + l, a.begin()\
    \ + r, mid) - a.begin());\n        stack.emplace_back(l, at);\n        stack.emplace_back(at,\
    \ r);\n    }\n    std::sort(ans.begin(), ans.end());\n    ans.erase(std::unique(ans.begin(),\
    \ ans.end()), ans.end());\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ValueMidpointRetainedSums.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ValueMidpointRetainedSums.hpp
layout: document
title: "\u5024\u57DF\u306E\u4E2D\u70B9\u3067\u888B\u3092\u4E8C\u5206\u3057\u3001\u7247\
  \u5074\u3060\u3051\u3092\u6B8B\u3057\u3066\u4F5C\u308C\u308B\u7DCF\u548C\u3092\u6C42\
  \u3081\u308B"
---

空でない多重集合で、最小値と最大値が異なる間はその中点を切り捨てた値以下の側、またはそれより大きい側だけを残せる。いつでも停止できる。 残る要素の総和として取り得る値を昇順・重複なしで返す。

## API

`value_midpoint_retained_sums(v)`。任意の符号付き32ビット値100万件まで。初期袋が空なら答えは空。個数の中央値で分ける問題ではない。

~~~cpp
#include "daily/algorithm/ValueMidpointRetainedSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-4,-3,5}; assert((value_midpoint_retained_sums(a)==std::vector<std::int64_t>{-7,-4,-3,-2,5}));
}
~~~

## 正当性と計算量

値を昇順にするとどの袋も連続区間。中点の直後を二分探索して両側へ再帰し、接頭和で各袋の総和を得る。異なる値が $D$ 種なら葉は $D$ 個で、分岐は両側非空なので訪問する袋は $2D-1$ 個。

時間 $O(N\log N)$、空間 $O(N)$。
