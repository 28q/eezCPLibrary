---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_04_samples.cpp
    title: tests/multiset_expansion_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CededBerryBaskets.hpp
  bundledCode: "#line 2 \"daily/algorithm/CededBerryBaskets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t after_ceding_largest_baskets(std::span<const std::uint32_t>\
    \ trees,std::uint32_t k){\n    if(!k || k%2)throw std::invalid_argument(\"positive\
    \ even basket count required\");\n    if(trees.empty())return 0;\n    using U=std::uint64_t;U\
    \ best=0,max=*std::max_element(trees.begin(),trees.end());std::vector<std::uint32_t>\
    \ rem;\n    for(U t=1;t<=max;++t){\n        U full=0;rem.clear();for(auto v:trees){full=std::min<U>(k,full+v/t);rem.push_back(std::uint32_t(v%t));}\n\
    \        if(full<k/2)break;\n        U score=(full-k/2)*t;\n        if(full<k){std::sort(rem.begin(),rem.end(),std::greater<>{});for(std::size_t\
    \ i=0;i<rem.size() && i<k-full;++i)score+=rem[i];}\n        best=std::max(best,score);\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CededBerryBaskets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CededBerryBaskets.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t after_ceding_largest_baskets(std::span<const std::uint32_t>\
    \ trees,std::uint32_t k){\n    if(!k || k%2)throw std::invalid_argument(\"positive\
    \ even basket count required\");\n    if(trees.empty())return 0;\n    using U=std::uint64_t;U\
    \ best=0,max=*std::max_element(trees.begin(),trees.end());std::vector<std::uint32_t>\
    \ rem;\n    for(U t=1;t<=max;++t){\n        U full=0;rem.clear();for(auto v:trees){full=std::min<U>(k,full+v/t);rem.push_back(std::uint32_t(v%t));}\n\
    \        if(full<k/2)break;\n        U score=(full-k/2)*t;\n        if(full<k){std::sort(rem.begin(),rem.end(),std::greater<>{});for(std::size_t\
    \ i=0;i<rem.size() && i<k-full;++i)score+=rem[i];}\n        best=std::max(best,score);\n\
    \    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CededBerryBaskets.hpp
  requiredBy:
  - tests/multiset_expansion_04_samples.cpp
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CededBerryBaskets.hpp
layout: document
title: "\u6574\u6570\u3092\u5206\u5272\u3057\u3066\u4E0B\u4F4D\u534A\u6570\u306E\u548C\
  \u3092\u6700\u5927\u5316\uFF08\u7570\u306A\u308B\u5143\u8981\u7D20\u306F\u6DF7\u5408\
  \u4E0D\u53EF\uFF09"
---

木ごとに果実数がある。偶数 $K$ 個の籠に分け、同じ籠に異なる木の果実は入れない。取り残し・空の籠を許す。 中身の大きい $K/2$ 籠を相手に渡したあとの個数を最大化する。

## API

`after_ceding_largest_baskets(trees,k)` は残る個数。果実数は32ビット非負整数、$K$ は正偶数。最大個数 $V$ が小さい場合向け（公式は $V\le1000$）。

~~~cpp
#include "daily/algorithm/CededBerryBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{9,9,9}; assert(after_ceding_largest_baskets(a,4)==9);
}
~~~

## 正当性と計算量

渡す籠の最小個数を $t$ と決める。その $K/2$ 籠を $t$ まで減らしても取り分は変わらない。各木を上限 $t$ の下でできる限り $t$ ずつ詰め、端数を一つ作ると、どの本数の上位籠の合計も最大になる（各木の上位 $j$ 籠は $jt$ と木の総数を超えない）。満杯が半数以上作れる $t$ に対し、上位 $K$ の和から $tK/2$ を引く。$t=0$ の取り分は 0。

木数 $N$、木ごとの最大果実数 $V$ に対し時間 $O(N+VN\log(N+2))$、空間 $O(N)$。
