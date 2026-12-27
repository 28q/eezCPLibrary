---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_16.cpp
    title: tests/multiset_expansion_16.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_16_samples.cpp
    title: tests/multiset_expansion_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FadingHappinessSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FadingHappinessSelections.hpp
  bundledCode: "#line 2 \"daily/algorithm/FadingHappinessSelections.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FadingHappinessSelections.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct FadingSelection{std::uint64_t\
    \ total=0;std::vector<std::size_t> order;};\ninline FadingSelection fading_happiness_selections(std::span<const\
    \ std::uint32_t>a,std::size_t k,std::uint32_t decay=1){\n    if(k>a.size()||a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"selection size\");\n    std::vector<std::size_t> id(a.size());std::iota(id.begin(),id.end(),std::size_t(0));std::sort(id.begin(),id.end(),[&](auto\
    \ i,auto j){return a[i]!=a[j]?a[i]>a[j]:i<j;});id.resize(k);\n    FadingSelection\
    \ out{0,std::move(id)};for(std::size_t i=0;i<k;++i){auto loss=std::uint64_t(i)*decay;if(a[out.order[i]]>loss)out.total+=a[out.order[i]]-loss;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FadingHappinessSelections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FadingHappinessSelections.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct FadingSelection{std::uint64_t\
    \ total=0;std::vector<std::size_t> order;};\ninline FadingSelection fading_happiness_selections(std::span<const\
    \ std::uint32_t>a,std::size_t k,std::uint32_t decay=1){\n    if(k>a.size()||a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::invalid_argument(\"selection size\");\n    std::vector<std::size_t> id(a.size());std::iota(id.begin(),id.end(),std::size_t(0));std::sort(id.begin(),id.end(),[&](auto\
    \ i,auto j){return a[i]!=a[j]?a[i]>a[j]:i<j;});id.resize(k);\n    FadingSelection\
    \ out{0,std::move(id)};for(std::size_t i=0;i<k;++i){auto loss=std::uint64_t(i)*decay;if(a[out.order[i]]>loss)out.total+=a[out.order[i]]-loss;}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FadingHappinessSelections.hpp
  requiredBy:
  - tests/multiset_expansion_16.cpp
  - tests/multiset_expansion_16_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FadingHappinessSelections.hpp
layout: document
title: "\u4E00\u4EBA\u9078\u3076\u305F\u3073\u672A\u9078\u629E\u5168\u54E1\u306E\u5F97\
  \u70B9\u304C\u4E0B\u304C\u308B\u3068\u304D\u3001\u9078\u629E\u5F97\u70B9\u306E\u5408\
  \u8A08\u3092\u6700\u5927\u5316\u3059\u308B"
---

各人には非負の初期得点がある。一人を選ぶと現在の得点を獲得し、残り全員の得点は共通量 $d$ 減るが0未満にならない。 ちょうど $K$ 人を選ぶときの最大合計と、その順序を返す。

## API

`fading_happiness_selections(scores,k,decay=1)`。得点と減少量は非負32ビット、人数32ビット以下。$K>N$ は例外。

~~~cpp
#include "daily/algorithm/FadingHappinessSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1,2}; auto v=fading_happiness_selections(a,2); assert(v.total==4 && v.order[0]==0);
}
~~~

## 正当性と計算量

各固定時刻で初期値が大きいほど得点は劣らず、上位 $K$ 人を選べる。大きい値を早く選ぶ順と逆順の比較に注意が必要で、二つとも正なら合計は同じ、小さい方だけ0になりうる場合は大きい方を先にすると損失が減る。降順に並べて $i$ 番目に $\max(0,h_i-id)$ を足す。

時間 $O(N\log N)$、空間 $O(N)$。
