---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingMultibagSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingMultibagSelections.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingMultibagSelections.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingMultibagSelections.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t increasing_multibag_count(const\
    \ std::vector<std::vector<std::int32_t>>& bags,std::uint64_t mod){\n    if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    if(bags.empty())return 1%mod;\n\
    \    auto plus=[&](std::uint64_t a,std::uint64_t b){return a>=mod-b?a-(mod-b):a+b;};\n\
    \    std::vector<std::int32_t> prev;std::vector<std::uint64_t> dp;\n    for(std::size_t\
    \ stage=0;stage<bags.size();++stage){\n        auto current=bags[stage];if(current.empty())return\
    \ 0;std::sort(current.begin(),current.end());\n        std::vector<std::uint64_t>\
    \ next(current.size(),1%mod);\n        if(stage){std::uint64_t sum=0;std::size_t\
    \ p=0;\n            for(std::size_t j=0;j<current.size();++j){while(p<prev.size()\
    \ && prev[p]<current[j]){sum=plus(sum,dp[p]);++p;}next[j]=sum;}}\n        prev.swap(current);dp.swap(next);\n\
    \    }std::uint64_t total=0;for(auto x:dp)total=plus(total,x);return total;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingMultibagSelections.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingMultibagSelections.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t increasing_multibag_count(const\
    \ std::vector<std::vector<std::int32_t>>& bags,std::uint64_t mod){\n    if(!mod)throw\
    \ std::invalid_argument(\"positive modulus\");\n    if(bags.empty())return 1%mod;\n\
    \    auto plus=[&](std::uint64_t a,std::uint64_t b){return a>=mod-b?a-(mod-b):a+b;};\n\
    \    std::vector<std::int32_t> prev;std::vector<std::uint64_t> dp;\n    for(std::size_t\
    \ stage=0;stage<bags.size();++stage){\n        auto current=bags[stage];if(current.empty())return\
    \ 0;std::sort(current.begin(),current.end());\n        std::vector<std::uint64_t>\
    \ next(current.size(),1%mod);\n        if(stage){std::uint64_t sum=0;std::size_t\
    \ p=0;\n            for(std::size_t j=0;j<current.size();++j){while(p<prev.size()\
    \ && prev[p]<current[j]){sum=plus(sum,dp[p]);++p;}next[j]=sum;}}\n        prev.swap(current);dp.swap(next);\n\
    \    }std::uint64_t total=0;for(auto x:dp)total=plus(total,x);return total;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingMultibagSelections.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  - tests/multiset_expansion_05_samples.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingMultibagSelections.hpp
layout: document
title: "\u5404\u888B\u304B\u3089\u4E00\u54C1\u305A\u3064\u53B3\u5BC6\u306A\u6607\u9806\
  \u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\u3048\u308B"
---

順に並ぶ複数の袋から元添字を一つずつ選ぶ。選ばれた値が狭義単調増加となることを要求する。袋の中の並び順には制約がない。 条件を満たす添字列の個数を指定の正整数の剰余で求める。

## API

`increasing_multibag_count(bags,mod)`。各袋の値は符号付き32ビット、同値でも異なる添字の品は別に数える。袋が 0 個なら空選択 1 通り。法は任意の正64ビット整数。

~~~cpp
#include "daily/algorithm/IncreasingMultibagSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,5},{2,4},{3,6} }; assert(increasing_multibag_count(a,100)==3);
}
~~~

## 正当性と計算量

各層を整列し、それぞれの品で終わる選び方を数える。前層でその値より厳密に小さい品に対する値を足したものが新しい個数。前層のポインタを進めながら累積和を取れば、重複値でも等号を混ぜずに処理できる。

合計 $T$ 品、$K$ 層として時間 $O(T\log(T+2)+K)$、空間は最大層サイズに比例する。
