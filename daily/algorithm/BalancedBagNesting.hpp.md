---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBagNesting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBagNesting.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedBagNesting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBagNesting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ balanced_bag_nesting(std::span<const std::int32_t> a) {\n    if (a.empty())\n\
    \        return {};\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return a[i] < a[j]; });\n    std::size_t g = 0;\n    for (std::size_t i\
    \ = 0; i < p.size();) {\n        auto j = i + 1;\n        while (j < p.size()\
    \ && a[p[i]] == a[p[j]])\n            ++j;\n        g = std::max(g, j - i);\n\
    \        i = j;\n    }\n    std::vector<std::vector<std::size_t>> z(g);\n    for\
    \ (std::size_t i = 0; i < p.size(); ++i)\n        z[i % g].push_back(p[i]);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBagNesting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBagNesting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::vector<std::size_t>>\
    \ balanced_bag_nesting(std::span<const std::int32_t> a) {\n    if (a.empty())\n\
    \        return {};\n    std::vector<std::size_t> p(a.size());\n    std::iota(p.begin(),\
    \ p.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return a[i] < a[j]; });\n    std::size_t g = 0;\n    for (std::size_t i\
    \ = 0; i < p.size();) {\n        auto j = i + 1;\n        while (j < p.size()\
    \ && a[p[i]] == a[p[j]])\n            ++j;\n        g = std::max(g, j - i);\n\
    \        i = j;\n    }\n    std::vector<std::vector<std::size_t>> z(g);\n    for\
    \ (std::size_t i = 0; i < p.size(); ++i)\n        z[i % g].push_back(p[i]);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedBagNesting.hpp
  requiredBy:
  - tests/multiset_expansion_27_samples.cpp
  - tests/multiset_expansion_27.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedBagNesting.hpp
layout: document
title: "\u5927\u304D\u3055\u304C\u53B3\u5BC6\u306B\u5897\u3048\u308B\u5165\u308C\u5B50\
  \u306B\u3057\u3066\u5916\u888B\u6570\u3092\u6700\u5C11\u306B\u3057\u3001\u6B21\u306B\
  \u6700\u5927\u6DF1\u3055\u3092\u6700\u5C11\u306B\u3059\u308B"
---

大きさが一つの整数で表される袋を全て使い、同じ大きさを重ねずに小さい袋を大きい袋に順に入れる。 第一に外袋数、第二に最深の入れ子の長さを最小化する分割を元添字で返す。

## API

`balanced_bag_nesting(sizes)`。各入れ子は小さい順の元添字。空入力なら外袋0。

~~~cpp
#include "daily/algorithm/BalancedBagNesting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,1,2,2,2,3}; auto p=balanced_bag_nesting(a); assert(p.size()==3 && p[0].size()==2);
}
~~~

## 正当性と計算量

同寸法は同じ入れ子に入れられないため最大頻数 $G$ 以上の外袋が必要。サイズ順に整列して $G$ 本へ巡回して配れば、各等値ブロックは高々 $G$ 個なので各列内は厳密増加する。長さの差も高々1となり、最大深さの下界 $\lceil N/G\rceil$ も達成する。

時間 $O(N\log N)$、空間 $O(N)$。
