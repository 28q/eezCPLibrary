---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTransferExitOnLine.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTransferExitOnLine.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTransferExitOnLine.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneWayTransferExitOnLine.hpp\"\
    \n#include <cstdlib>\n#include <utility>\n\nnamespace eez::daily {\nstruct OneWayTransferExitOnLine\
    \ {\n    using I=std::int64_t;using Trip=std::pair<std::int32_t,std::int32_t>;struct\
    \ Result{I total,exit;};\n    static Result minimum(std::span<const Trip> trips){\n\
    \        (void)transport_detail::size(trips.size());std::vector<std::pair<I,int>>\
    \ events;I base=0;\n        for(auto[a,b]:trips){I d=std::abs(I(a)-b),h=d-std::abs(I(a));base+=d;if(h>0){events.emplace_back(I(b)-h,1);events.emplace_back(b,-2);events.emplace_back(I(b)+h,1);}}\n\
    \        std::sort(events.begin(),events.end());I pos=0,last=0,slope=0,value=0,best=0;for(auto[x,change]:events){value+=slope*(x-last);\n\
    \            if(value>best){best=value;pos=x;}slope+=change;last=x;}\n       \
    \ return {base-best,pos};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayTransferExitOnLine.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayTransferExitOnLine.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cstdlib>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct OneWayTransferExitOnLine {\n    using I=std::int64_t;using\
    \ Trip=std::pair<std::int32_t,std::int32_t>;struct Result{I total,exit;};\n  \
    \  static Result minimum(std::span<const Trip> trips){\n        (void)transport_detail::size(trips.size());std::vector<std::pair<I,int>>\
    \ events;I base=0;\n        for(auto[a,b]:trips){I d=std::abs(I(a)-b),h=d-std::abs(I(a));base+=d;if(h>0){events.emplace_back(I(b)-h,1);events.emplace_back(b,-2);events.emplace_back(I(b)+h,1);}}\n\
    \        std::sort(events.begin(),events.end());I pos=0,last=0,slope=0,value=0,best=0;for(auto[x,change]:events){value+=slope*(x-last);\n\
    \            if(value>best){best=value;pos=x;}slope+=change;last=x;}\n       \
    \ return {base-best,pos};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneWayTransferExitOnLine.hpp
  requiredBy:
  - tests/sequence_transport/official2_31.cpp
  - tests/sequence_transport/batch2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneWayTransferExitOnLine.hpp
layout: document
title: "\u6570\u76F4\u7DDA\u4E0A\u306E\u59CB\u7D42\u70B9\u5BFE\u306E\u7121\u6599\u8EE2\
  \u9001\u5148\u3092\u5171\u901A\u306B\u9078\u3076\u8DDD\u96E2\u548C\u6700\u5C0F\u5316"
---

## 問題

数直線上の複数の輸送元と配送先が与えられる。原点から一つの共通出口まで無料の片道転送を使えるとき、各荷物を直送するか転送するかを選んだ総移動距離の最小値と出口位置を求める。

## API

`minimum(trips)` に 32 ビット整数の `(出発,到着)` の列を渡す。返り値は `total` と最適な出口 `exit`。入口は 0 で転送方向は固定。何も得しない時は `exit=0`。

## 計算量

輸送件数を $N$ として時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

一件の直送距離から入口への距離を引いた値を $h$、配送先を $b$ とする。出口 $y$ による節約は $\max(0,h-|y-b|)$。正の $h$ だけが寄与し、勾配は $b-h,b,b+h$ の三点で変化する。各山形関数の折れ点を並べて傾きを積分すれば、最大の総節約額とそれを達成する出口が求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayTransferExitOnLine.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OneWayTransferExitOnLine;std::vector<P::Trip> a{{-5,-7},{-3,10},{-2,7}};
    assert(P::minimum(a).total==10);
}
~~~
{% endraw %}
