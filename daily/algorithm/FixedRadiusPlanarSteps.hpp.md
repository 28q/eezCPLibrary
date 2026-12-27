---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_07.cpp
    title: tests/sequence_transport/batch2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_07.cpp
    title: tests/sequence_transport/official2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRadiusPlanarSteps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRadiusPlanarSteps.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedRadiusPlanarSteps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRadiusPlanarSteps.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FixedRadiusPlanarSteps.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t fixed_radius_steps(std::uint32_t\
    \ radius,std::int32_t x,std::int32_t y){\n    using namespace transport_detail;check(radius>0);auto\
    \ sq=[](std::int32_t a){U v=U(a<0?-std::int64_t(a):a);return v*v;};\n    U d=sq(x)+sq(y),r=U(radius)*radius;if(!d)return\
    \ 0;if(d==r)return 1;if(d<r)return 2;\n    U lo=0,hi=U(1)<<32;while(hi-lo>1){U\
    \ m=(lo+hi)/2;if(m*m>=d)hi=m;else lo=m;}\n    return (hi+radius-1)/radius;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRadiusPlanarSteps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRadiusPlanarSteps.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ fixed_radius_steps(std::uint32_t radius,std::int32_t x,std::int32_t y){\n  \
    \  using namespace transport_detail;check(radius>0);auto sq=[](std::int32_t a){U\
    \ v=U(a<0?-std::int64_t(a):a);return v*v;};\n    U d=sq(x)+sq(y),r=U(radius)*radius;if(!d)return\
    \ 0;if(d==r)return 1;if(d<r)return 2;\n    U lo=0,hi=U(1)<<32;while(hi-lo>1){U\
    \ m=(lo+hi)/2;if(m*m>=d)hi=m;else lo=m;}\n    return (hi+radius-1)/radius;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FixedRadiusPlanarSteps.hpp
  requiredBy:
  - tests/sequence_transport/official2_07.cpp
  - tests/sequence_transport/batch2_07.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedRadiusPlanarSteps.hpp
layout: document
title: "\u6B69\u5E45\u304C\u4E00\u5B9A\u306E\u5E73\u9762\u79FB\u52D5\u3067\u6307\u5B9A\
  \u306E\u6574\u6570\u5EA7\u6A19\u306B\u7ACB\u3064\u6700\u5C11\u6B69\u6570"
---

## 問題

平面で任意の向きにちょうどRだけ進む操作を繰り返す。原点から指定整数座標に至る最少回数を丸め誤差なく求める。

## API

`fixed_radius_steps(radius,x,y)`。歩幅は正の `uint32_t`、目標は `int32_t` 二座標。原点は 0 歩。平方根は使わず完全に整数計算する。

## 計算量

座標の最大絶対値を $C$ として時間 $O(\log(C+2))$ 以下（実装は固定 32 回）、空間 $O(1)$。

## なぜ正しいか

一歩で届く距離はちょうど $R$ だけ。二歩で届く距離は連続な区間 $[0,2R]$、以降は一歩増やすたび到達半径が $R$ 増え、内側もすべて埋まる。よって一歩未満の正距離だけ特別扱いし、それ以外は必要半径を超える最小整数歩数を二乗比較で厳密に求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FixedRadiusPlanarSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(fixed_radius_steps(5,3,4)==1 && fixed_radius_steps(5,0,1)==2);
}
~~~
{% endraw %}
