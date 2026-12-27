---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedMenuPairTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedMenuPairTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/CappedMenuPairTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedMenuPairTotal.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ capped_menu_pair_total(std::vector<std::uint32_t> a, std::vector<std::uint32_t>\
    \ b,\n                                            std::uint32_t cap) {\n    using\
    \ U = std::uint64_t;\n    if (a.size() > 1000000 || b.size() > 1000000)\n    \
    \    throw std::length_error(\"menu sizes\");\n    std::sort(a.begin(), a.end());\n\
    \    std::sort(b.begin(), b.end());\n    auto j = b.size();\n    U sum = std::accumulate(b.begin(),\
    \ b.end(), U(0)), ans = 0;\n    for (auto x : a) {\n        while (j && U(x) +\
    \ b[j - 1] > cap)\n            sum -= b[--j];\n        U gain = U(x) * j + sum\
    \ + U(cap) * (b.size() - j);\n        if (gain > std::numeric_limits<U>::max()\
    \ - ans)\n            throw std::overflow_error(\"menu sum\");\n        ans +=\
    \ gain;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedMenuPairTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CappedMenuPairTotal.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ capped_menu_pair_total(std::vector<std::uint32_t> a, std::vector<std::uint32_t>\
    \ b,\n                                            std::uint32_t cap) {\n    using\
    \ U = std::uint64_t;\n    if (a.size() > 1000000 || b.size() > 1000000)\n    \
    \    throw std::length_error(\"menu sizes\");\n    std::sort(a.begin(), a.end());\n\
    \    std::sort(b.begin(), b.end());\n    auto j = b.size();\n    U sum = std::accumulate(b.begin(),\
    \ b.end(), U(0)), ans = 0;\n    for (auto x : a) {\n        while (j && U(x) +\
    \ b[j - 1] > cap)\n            sum -= b[--j];\n        U gain = U(x) * j + sum\
    \ + U(cap) * (b.size() - j);\n        if (gain > std::numeric_limits<U>::max()\
    \ - ans)\n            throw std::overflow_error(\"menu sum\");\n        ans +=\
    \ gain;\n    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedMenuPairTotal.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedMenuPairTotal.hpp
layout: document
title: "\u4E8C\u7FA4\u304B\u3089\u4E00\u54C1\u305A\u3064\u306E\u5168\u30BB\u30C3\u30C8\
  \u306B\u3064\u3044\u3066\u4E0A\u9650\u4ED8\u304D\u4FA1\u683C\u306E\u7DCF\u548C\u3092\
  \u6C42\u3081\u308B"
---

二群の非負価格から各一品を組にする。セット価格は二品の合計と定額上限 $P$ の小さい方。別の品なら価格が同じでも区別する。 全組のセット価格の合計を返す。

## API

`capped_menu_pair_total(a,b,cap)`。単価と上限は非負32ビット。正確な合計が64ビットに収まらない場合は例外。各群100万件以下。

~~~cpp
#include "daily/algorithm/CappedMenuPairTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(capped_menu_pair_total({2,5},{1,4},6)==21);
}
~~~

## 正当性と計算量

両群をソートする。価格 $a$ が増えるほど $a+b\le P$ を満たす第二群の接頭辞は短くなる。接頭辞の個数と価格和を保持すれば、その部分は $a$ を足し、残りには上限を掛けて集計できる。

群サイズ $N,M$ に対し時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。
