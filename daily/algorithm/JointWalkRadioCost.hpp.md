---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/JointWalkRadioCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointWalkRadioCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/JointWalkRadioCost.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/JointWalkRadioCost.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/JointWalkRadioCost.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ joint_walk_radio_cost(std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ a,std::span<const std::pair<std::int32_t,std::int32_t>> b){\n    using namespace\
    \ transport_detail;check(!a.empty()&&!b.empty());if(a.size()<b.size())std::swap(a,b);constexpr\
    \ U hi=std::numeric_limits<U>::max();\n    std::vector<std::optional<U>> d(b.size());for(std::size_t\
    \ i=0;i<a.size();++i){std::optional<U> diag;\n        for(std::size_t j=0;j<b.size();++j){auto\
    \ above=d[j];if(i==0&&j==0)d[j]=0;else {\n            auto prev=above;auto take=[&](std::optional<U>\
    \ x){if(x&&(!prev||*x<*prev))prev=x;};take(diag);if(j)take(d[j-1]);d[j].reset();\n\
    \            auto sq=[](std::int32_t x,std::int32_t y){auto e=std::int64_t(x)-y;U\
    \ abs=U(e<0?-e:e);return abs*abs;};\n            U x=sq(a[i].first,b[j].first),y=sq(a[i].second,b[j].second);\n\
    \            if(prev&&x<=hi-y&&*prev<=hi-x-y)d[j]=*prev+x+y;}\n            diag=above;}}\n\
    \    if(!d.back())throw std::overflow_error(\"joint walk cost\");\n    return\
    \ *d.back();\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/JointWalkRadioCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/JointWalkRadioCost.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::uint64_t joint_walk_radio_cost(std::span<const\
    \ std::pair<std::int32_t,std::int32_t>> a,std::span<const std::pair<std::int32_t,std::int32_t>>\
    \ b){\n    using namespace transport_detail;check(!a.empty()&&!b.empty());if(a.size()<b.size())std::swap(a,b);constexpr\
    \ U hi=std::numeric_limits<U>::max();\n    std::vector<std::optional<U>> d(b.size());for(std::size_t\
    \ i=0;i<a.size();++i){std::optional<U> diag;\n        for(std::size_t j=0;j<b.size();++j){auto\
    \ above=d[j];if(i==0&&j==0)d[j]=0;else {\n            auto prev=above;auto take=[&](std::optional<U>\
    \ x){if(x&&(!prev||*x<*prev))prev=x;};take(diag);if(j)take(d[j-1]);d[j].reset();\n\
    \            auto sq=[](std::int32_t x,std::int32_t y){auto e=std::int64_t(x)-y;U\
    \ abs=U(e<0?-e:e);return abs*abs;};\n            U x=sq(a[i].first,b[j].first),y=sq(a[i].second,b[j].second);\n\
    \            if(prev&&x<=hi-y&&*prev<=hi-x-y)d[j]=*prev+x+y;}\n            diag=above;}}\n\
    \    if(!d.back())throw std::overflow_error(\"joint walk cost\");\n    return\
    \ *d.back();\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/JointWalkRadioCost.hpp
  requiredBy:
  - tests/sequence_transport/batch2_04.cpp
  - tests/sequence_transport/official2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/JointWalkRadioCost.hpp
layout: document
title: "\u4E8C\u4EBA\u304C\u6240\u5B9A\u30EB\u30FC\u30C8\u4E0A\u3067\u5F85\u3061\u5408\
  \u308F\u305B\u306A\u304C\u3089\u901A\u4FE1\u8CBB\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

## 問題

二人に各自の順序付き座標列がある。一手で一人または二人が次へ進むとき、その後の距離二乗の総和を最小化する。

## API

`joint_walk_radio_cost(left,right)`。各ルートは初期位置を含む空でない `pair<int32_t,int32_t>` の列。最後の移動も含め、移動後のユークリッド距離の二乗を足す。最適総和が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

長さを $N,M$ として時間 $O(NM)$、空間 $O(\min(N,M))$。

## なぜ正しいか

状態を二つの列の進度とすると、一手前は左だけ、右だけ、両方の三通り。二人とも待機する手は非負費用を追加するだけなので不要。現在の距離の二乗を三候補の最小に足す漸化式を一行ずつ計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/JointWalkRadioCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=std::pair<std::int32_t,std::int32_t>;std::vector<P>a{{0,0},{1,0},{2,0}},b{{1,0},{2,0}};
    assert(joint_walk_radio_cost(a,b)==0);
}
~~~
{% endraw %}
