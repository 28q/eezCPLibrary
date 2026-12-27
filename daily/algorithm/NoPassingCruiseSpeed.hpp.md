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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingCruiseSpeed.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingCruiseSpeed.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoPassingCruiseSpeed.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingCruiseSpeed.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoPassingCruiseSpeed.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct NoPassingCruiseSpeed {\n    using U=std::uint64_t;struct Leader{std::uint32_t\
    \ position,speed;};\n    static std::optional<std::pair<U,U>> maximum(std::uint32_t\
    \ goal,std::span<const Leader> leaders){\n        using transport_detail::check;check(goal>0);U\
    \ time_num=0,time_den=1;for(auto[x,s]:leaders){check(x<goal&&s>0);U d=goal-x;\n\
    \            if(d*time_den>time_num*s){time_num=d;time_den=s;}}\n        if(leaders.empty())return\
    \ {};\n        U u=U(goal)*time_den,g=std::gcd(u,time_num);return std::pair<U,U>{u/g,time_num/g};\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingCruiseSpeed.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingCruiseSpeed.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct NoPassingCruiseSpeed {\n\
    \    using U=std::uint64_t;struct Leader{std::uint32_t position,speed;};\n   \
    \ static std::optional<std::pair<U,U>> maximum(std::uint32_t goal,std::span<const\
    \ Leader> leaders){\n        using transport_detail::check;check(goal>0);U time_num=0,time_den=1;for(auto[x,s]:leaders){check(x<goal&&s>0);U\
    \ d=goal-x;\n            if(d*time_den>time_num*s){time_num=d;time_den=s;}}\n\
    \        if(leaders.empty())return {};\n        U u=U(goal)*time_den,g=std::gcd(u,time_num);return\
    \ std::pair<U,U>{u/g,time_num/g};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoPassingCruiseSpeed.hpp
  requiredBy:
  - tests/sequence_transport/official2_31.cpp
  - tests/sequence_transport/batch2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoPassingCruiseSpeed.hpp
layout: document
title: "\u524D\u306E\u8D70\u8005\u3092\u8FFD\u3044\u8D8A\u3055\u306A\u3044\u6700\u5927\
  \u4E00\u5B9A\u901F\u5EA6"
---

## 問題

終点、各先行走者の初期位置と上限速度が与えられる。先行者は追い付けば減速する。最後尾が終点まで一定速度で走って一度も追い越さない場合の最大速度を有理数で求める。

## API

`maximum(goal, leaders)`。始点は 0、終点は正、各 `Leader{position,speed}` は終点より手前で速度正。整数入力は 32 ビット符号なし。走者がいなければ `nullopt`、いれば既約の分子・分母を返す。

## 計算量

時間 $O(N+\log U)$、空間 $O(1)$。$U$ は返す分数の分子・分母の最大値。

## なぜ正しいか

先行者同士の合流は、いずれかの先行者の自由走行軌跡を追う形になる。最後尾が全ての自由走行軌跡より前に出ないことが必要十分。各軌跡は直線なので、その走者が終点に着くより早くゴールしない条件だけを確認すればよい。自由走行の所要時間が最大の走者が上限を決める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoPassingCruiseSpeed.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=NoPassingCruiseSpeed;std::vector<P::Leader> a{{80,100},{70,10}};
    auto r=P::maximum(100,a);assert(r && r->first==100 && r->second==3);
}
~~~
{% endraw %}
