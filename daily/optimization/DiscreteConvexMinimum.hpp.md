---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rank_carry_and_convex.cpp
    title: tests/daily_rank_carry_and_convex.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/DiscreteConvexMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DiscreteConvexMinimum.hpp
  bundledCode: "#line 2 \"daily/optimization/DiscreteConvexMinimum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/DiscreteConvexMinimum.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <type_traits>\n\
    \nnamespace eez::daily {\ntemplate<class T>\nstruct DiscreteConvexMinimum {\n\
    \    std::int64_t first,last;\n    T value;\n};\n\n// f must be discrete convex\
    \ on [lo,hi]: adjacent differences are nondecreasing.\n// Only comparisons of\
    \ f's values are used, not their differences.\ntemplate<class Eval>\nauto discrete_convex_minimum(std::int64_t\
    \ lo,std::int64_t hi,Eval&& f) {\n    using I=std::int64_t;\n    using T=std::remove_cvref_t<decltype(f(lo))>;\n\
    \    if(lo>hi) throw std::invalid_argument(\"empty discrete convex interval\"\
    );\n    const auto search=[&](I l,I r,bool right) {\n        while(l<r) {\n  \
    \          const auto m=std::midpoint(l,r);\n            const auto a=f(m),b=f(m+1);\n\
    \            const bool move_right=right?!(a<b):(b<a);\n            if(move_right)\
    \ l=m+1;\n            else r=m;\n        }\n        return l;\n    };\n    const\
    \ auto left=search(lo,hi,false),right=search(left,hi,true);\n    return DiscreteConvexMinimum<T>{left,right,f(left)};\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/DiscreteConvexMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/DiscreteConvexMinimum.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <stdexcept>\n#include <type_traits>\n\
    \nnamespace eez::daily {\ntemplate<class T>\nstruct DiscreteConvexMinimum {\n\
    \    std::int64_t first,last;\n    T value;\n};\n\n// f must be discrete convex\
    \ on [lo,hi]: adjacent differences are nondecreasing.\n// Only comparisons of\
    \ f's values are used, not their differences.\ntemplate<class Eval>\nauto discrete_convex_minimum(std::int64_t\
    \ lo,std::int64_t hi,Eval&& f) {\n    using I=std::int64_t;\n    using T=std::remove_cvref_t<decltype(f(lo))>;\n\
    \    if(lo>hi) throw std::invalid_argument(\"empty discrete convex interval\"\
    );\n    const auto search=[&](I l,I r,bool right) {\n        while(l<r) {\n  \
    \          const auto m=std::midpoint(l,r);\n            const auto a=f(m),b=f(m+1);\n\
    \            const bool move_right=right?!(a<b):(b<a);\n            if(move_right)\
    \ l=m+1;\n            else r=m;\n        }\n        return l;\n    };\n    const\
    \ auto left=search(lo,hi,false),right=search(left,hi,true);\n    return DiscreteConvexMinimum<T>{left,right,f(left)};\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/DiscreteConvexMinimum.hpp
  requiredBy:
  - tests/daily_rank_carry_and_convex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/DiscreteConvexMinimum.hpp
layout: document
title: "\u6574\u6570\u533A\u9593\u4E0A\u306E\u96E2\u6563\u51F8\u6700\u5C0F\u5024"
---

## 問題

閉整数区間 $$[L,R]$$ と、隣接差分が非減少な関数が与えられる。最小値と、最小値をとる整数の閉区間を求める。

## API

`discrete_convex_minimum(lo,hi,f)`

`first,last` は最小点の両端、`value` は最小値。端点は符号付き 64 ビット整数。
関数値の順序には `operator<` を使い、値の差は計算しない。呼び出すたびに評価値が変わる関数や NaN を返す関数は前提を満たさない。$$L>R$$ は `std::invalid_argument`。
最小区間より前で厳密減少し、その後で厳密増加する関数にも使える。凸性やこの前提は検査しない。

## 計算量

要素数を数学上の整数 $$Q=R-L+1$$ とする。$$Q\ge2$$ で評価 $$O(\log Q)$$ 回、追加領域 $$O(1)$$。$$Q=1$$ は評価1回。区間長自体は型に収まらなくてもよく、符号付き64ビット全域も指定できる。

## 使用例

~~~cpp
#include "daily/optimization/DiscreteConvexMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    const auto r=eez::daily::discrete_convex_minimum(-20,50,[](auto x) {
        return x<3?3-x:x>8?x-8:0;
    });
    assert(r.first==3 && r.last==8 && r.value==0);
}
~~~
