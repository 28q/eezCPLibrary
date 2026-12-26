---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_01_samples.cpp
    title: tests/multiset_expansion_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenMenuPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenMenuPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AllowedMenuPair { std::size_t\
    \ left, right; std::uint64_t total; };\ninline std::optional<AllowedMenuPair>\
    \ best_allowed_menu_pair(std::span<const std::uint32_t> left, std::span<const\
    \ std::uint32_t> right, std::span<const std::pair<std::size_t,std::size_t>> blocked)\
    \ {\n    std::vector<std::pair<std::size_t,std::size_t>> bad(blocked.begin(),blocked.end());\n\
    \    for (auto [i,j] : bad) if (i>=left.size() || j>=right.size()) throw std::out_of_range(\"\
    blocked pair\");\n    std::sort(bad.begin(),bad.end());\n    std::vector<std::size_t>\
    \ order(right.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return right[i]>right[j];});\n\
    \    std::optional<AllowedMenuPair> best;\n    for (std::size_t i=0; i<left.size();\
    \ ++i) for (auto j : order) {\n        if (std::binary_search(bad.begin(),bad.end(),std::pair{i,j}))\
    \ continue;\n        const auto sum=std::uint64_t(left[i])+right[j];\n       \
    \ if (!best || sum>best->total) best=AllowedMenuPair{i,j,sum};\n        break;\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenMenuPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AllowedMenuPair { std::size_t\
    \ left, right; std::uint64_t total; };\ninline std::optional<AllowedMenuPair>\
    \ best_allowed_menu_pair(std::span<const std::uint32_t> left, std::span<const\
    \ std::uint32_t> right, std::span<const std::pair<std::size_t,std::size_t>> blocked)\
    \ {\n    std::vector<std::pair<std::size_t,std::size_t>> bad(blocked.begin(),blocked.end());\n\
    \    for (auto [i,j] : bad) if (i>=left.size() || j>=right.size()) throw std::out_of_range(\"\
    blocked pair\");\n    std::sort(bad.begin(),bad.end());\n    std::vector<std::size_t>\
    \ order(right.size());\n    std::iota(order.begin(),order.end(),std::size_t{0});\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return right[i]>right[j];});\n\
    \    std::optional<AllowedMenuPair> best;\n    for (std::size_t i=0; i<left.size();\
    \ ++i) for (auto j : order) {\n        if (std::binary_search(bad.begin(),bad.end(),std::pair{i,j}))\
    \ continue;\n        const auto sum=std::uint64_t(left[i])+right[j];\n       \
    \ if (!best || sum>best->total) best=AllowedMenuPair{i,j,sum};\n        break;\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForbiddenMenuPairs.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  - tests/multiset_expansion_01_samples.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenMenuPairs.hpp
layout: document
title: "\u7981\u6B62\u3055\u308C\u305F\u30BB\u30C3\u30C8\u3092\u907F\u3051\u3066\u7570\
  \u306A\u308B\u68DA\u304B\u3089\u4E00\u54C1\u305A\u3064\u9078\u3076"
---

二つの棚に価格つきの品がある。各棚から一品ずつ選ぶが、一部の添字の組は同時に選べない。 合計価格が最大の許可ペアと価格を求める。

## API

`best_allowed_menu_pair(left,right,blocked)`。禁止リストは 0 始まりの `pair<size_t,size_t>`（重複可、不正添字は `out_of_range`）。値は32ビット、答えは `{left,right,total}`。同点なら任意の一組、許可組がなければ `nullopt`。

~~~cpp
#include "daily/algorithm/ForbiddenMenuPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,6}, b{8,4};
    std::vector<std::pair<std::size_t,std::size_t>> bad{ {0,0} };
    const auto p=best_allowed_menu_pair(a,b,bad);
    assert(p && p->left==1 && p->right==0 && p->total==14);
}
~~~

## 正当性と計算量

右の棚を価格降順に一度並べる。左の品ごとに、禁止されていない右の品が初めて現れたら、その左に対する最良の組が確定する。失敗した試行はそれぞれ異なる禁止ペアなので、両棚の全組を試す必要はない。

棚のサイズ $N,M$、禁止数 $F$ に対して時間 $O((N+M+F)\log(N+M+F))$、追加空間 $O(M+F)$。
