---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_17.cpp
    title: tests/multiset_expansion_17.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_17_samples.cpp
    title: tests/multiset_expansion_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualServingPieceCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualServingPieceCuts.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualServingPieceCuts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualServingPieceCuts.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EqualServingPlan{unsigned\
    \ cuts;std::uint64_t numerator;std::uint32_t denominator;};\ninline std::optional<EqualServingPlan>\
    \ equal_serving_piece_cuts(std::span<const std::uint64_t> sizes,unsigned d){\n\
    \    if(!d||d>100)throw std::invalid_argument(\"servings 1..100\");\n    if(sizes.empty())return\
    \ std::nullopt;\n    using U=std::uint64_t;std::map<std::pair<U,unsigned>,std::vector<unsigned>>\
    \ exact;\n    std::vector<U> top(sizes.begin(),sizes.end());std::sort(top.rbegin(),top.rend());if(top.size()>d)top.resize(d);\n\
    \    for(auto v:sizes){if(!v||v>1000000000000000ull)throw std::invalid_argument(\"\
    piece bounds\");\n        for(unsigned n=1;n<=d;++n){auto g=std::gcd(v,n);exact[{v/g,n/g}].push_back(n);}}\n\
    \    std::optional<EqualServingPlan> best;\n    for(auto& [fraction,counts]:exact){auto\
    \ [p,q]=fraction;std::sort(counts.begin(),counts.end());unsigned left=d,saved=0;\n\
    \        for(auto n:counts){if(n>left)break;left-=n;++saved;}if(best&&d-saved>=best->cuts)continue;\n\
    \        unsigned cap=0;for(auto v:top){cap+=unsigned(std::min<U>(d-cap,v*q/p));if(cap==d)break;}\n\
    \        if(cap==d)best=EqualServingPlan{d-saved,p,q};}\n    return best;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualServingPieceCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualServingPieceCuts.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct EqualServingPlan{unsigned\
    \ cuts;std::uint64_t numerator;std::uint32_t denominator;};\ninline std::optional<EqualServingPlan>\
    \ equal_serving_piece_cuts(std::span<const std::uint64_t> sizes,unsigned d){\n\
    \    if(!d||d>100)throw std::invalid_argument(\"servings 1..100\");\n    if(sizes.empty())return\
    \ std::nullopt;\n    using U=std::uint64_t;std::map<std::pair<U,unsigned>,std::vector<unsigned>>\
    \ exact;\n    std::vector<U> top(sizes.begin(),sizes.end());std::sort(top.rbegin(),top.rend());if(top.size()>d)top.resize(d);\n\
    \    for(auto v:sizes){if(!v||v>1000000000000000ull)throw std::invalid_argument(\"\
    piece bounds\");\n        for(unsigned n=1;n<=d;++n){auto g=std::gcd(v,n);exact[{v/g,n/g}].push_back(n);}}\n\
    \    std::optional<EqualServingPlan> best;\n    for(auto& [fraction,counts]:exact){auto\
    \ [p,q]=fraction;std::sort(counts.begin(),counts.end());unsigned left=d,saved=0;\n\
    \        for(auto n:counts){if(n>left)break;left-=n;++saved;}if(best&&d-saved>=best->cuts)continue;\n\
    \        unsigned cap=0;for(auto v:top){cap+=unsigned(std::min<U>(d-cap,v*q/p));if(cap==d)break;}\n\
    \        if(cap==d)best=EqualServingPlan{d-saved,p,q};}\n    return best;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualServingPieceCuts.hpp
  requiredBy:
  - tests/multiset_expansion_17.cpp
  - tests/multiset_expansion_17_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualServingPieceCuts.hpp
layout: document
title: "\u6CE8\u6587\u6570\u3060\u3051\u540C\u3058\u5927\u304D\u3055\u306E\u54C1\u7247\
  \u3092\u53D6\u308A\u51FA\u3059\u6700\u5C0F\u5207\u65AD\u56DE\u6570\u3092\u6C42\u3081\
  \u308B"
---

品の大きさは正整数、一本の切断で一つの品片を任意の正の大きさ二つに分ける。作る共通の一人前の大きさは自由で、余りは捨ててよい。 指定人数への同量提供に必要な最少切断回数と共通量の既約分数を返す。

## API

`equal_serving_piece_cuts(sizes,d)`。サイズは正で $10^{15}$ 以下の64ビット、注文数1..100。元品がないときは解なし。

~~~cpp
#include "daily/algorithm/EqualServingPieceCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{3,6}; auto z=equal_serving_piece_cuts(a,3); assert(z && z->cuts==1 && z->numerator==3 && z->denominator==1);
}
~~~

## 正当性と計算量

一人前 $s$ を決め、ある品をちょうど使い切って $q$ 人分取ると切断は $q-1$、余りがあると $q$ 回。一品を $D$ 等分すれば $D-1$ 以下なので、最適解では少なくとも一品を使い切り、$s=a_i/j$ の候補だけで足りる。全容量が $D$ に届く候補について、使い切る個数を最大にするには、必要人数の小さい完割品から選ぶ。残枠は任意の部分使用で満たせる。各候補の完割個数は候補生成時に記録し、全容量が足りるかは大きい方から高々 $D$ 品を見れば十分。

品数 $N$、注文数 $D$ として時間 $O(ND(\log(ND+2)+D))$、空間 $O(ND)$。
