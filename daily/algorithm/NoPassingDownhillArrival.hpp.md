---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingDownhillArrival.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingDownhillArrival.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoPassingDownhillArrival.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingDownhillArrival.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoPassingDownhillArrival.hpp\"\
    \n#include <cmath>\n\nnamespace eez::daily {\nclass NoPassingDownhillArrival {\n\
    public:\n    struct Observation{long double time,position;};\nprivate:\n    long\
    \ double end_;std::vector<Observation> points_;\npublic:\n    NoPassingDownhillArrival(long\
    \ double distance,const std::vector<Observation>& observations):end_(distance)\
    \ {\n        using transport_detail::check;check(std::isfinite(distance)&&distance>0&&!observations.empty()&&observations.front().time==0);\n\
    \        for(std::size_t i=0;i<observations.size();++i){auto [t,x]=observations[i];check(std::isfinite(t)&&std::isfinite(x)&&x>=0);\n\
    \            if(i)check(observations[i-1].time<t&&observations[i-1].position<=x);}\n\
    \        check(observations.back().position>=distance);\n        for(auto z:observations){if(z.position<distance){points_.push_back(z);continue;}\n\
    \            if(points_.empty())points_.push_back({0,distance});else{auto p=points_.back();long\
    \ double f=(distance-p.position)/(z.position-p.position);points_.push_back({p.time+f*(z.time-p.time),distance});}break;}\n\
    \    }\n    long double earliest(long double acceleration) const {\n        using\
    \ transport_detail::check;check(std::isfinite(acceleration)&&acceleration>0);\n\
    \        long double scale=std::sqrt(2.L)/std::sqrt(acceleration),anim=std::sqrt(end_)*scale,delay=0;\n\
    \        for(auto [t,x]:points_)delay=std::max(delay,t-std::sqrt(x)*scale);\n\
    \        long double out=delay+anim;if(!std::isfinite(out))throw std::overflow_error(\"\
    travel time\");return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoPassingDownhillArrival.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoPassingDownhillArrival.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n\nnamespace eez::daily\
    \ {\nclass NoPassingDownhillArrival {\npublic:\n    struct Observation{long double\
    \ time,position;};\nprivate:\n    long double end_;std::vector<Observation> points_;\n\
    public:\n    NoPassingDownhillArrival(long double distance,const std::vector<Observation>&\
    \ observations):end_(distance) {\n        using transport_detail::check;check(std::isfinite(distance)&&distance>0&&!observations.empty()&&observations.front().time==0);\n\
    \        for(std::size_t i=0;i<observations.size();++i){auto [t,x]=observations[i];check(std::isfinite(t)&&std::isfinite(x)&&x>=0);\n\
    \            if(i)check(observations[i-1].time<t&&observations[i-1].position<=x);}\n\
    \        check(observations.back().position>=distance);\n        for(auto z:observations){if(z.position<distance){points_.push_back(z);continue;}\n\
    \            if(points_.empty())points_.push_back({0,distance});else{auto p=points_.back();long\
    \ double f=(distance-p.position)/(z.position-p.position);points_.push_back({p.time+f*(z.time-p.time),distance});}break;}\n\
    \    }\n    long double earliest(long double acceleration) const {\n        using\
    \ transport_detail::check;check(std::isfinite(acceleration)&&acceleration>0);\n\
    \        long double scale=std::sqrt(2.L)/std::sqrt(acceleration),anim=std::sqrt(end_)*scale,delay=0;\n\
    \        for(auto [t,x]:points_)delay=std::max(delay,t-std::sqrt(x)*scale);\n\
    \        long double out=delay+anim;if(!std::isfinite(out))throw std::overflow_error(\"\
    travel time\");return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoPassingDownhillArrival.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoPassingDownhillArrival.hpp
layout: document
title: "\u533A\u5206\u7DDA\u5F62\u306A\u4F4D\u7F6E\u4E0A\u9650\u3068\u52A0\u901F\u5EA6\
  \u4E0A\u9650\u306E\u6700\u65E9\u5230\u9054\u6642\u523B"
---

## 問題

時刻と位置を結ぶ区分線形な先行車の観測列が与えられる。初速 0、指定の加速度上限の下で先行車を追い越さず目的地点へ着く最早時刻を求める。

## API

`NoPassingDownhillArrival(distance,observations)` に時刻 0 からの非減少の先行車位置と狭義増加の時刻を渡す。最終観測で目的位置以上に達する必要がある。`earliest(acceleration)` が各加速度に答える。すべて有限、距離と加速度は正。途中での減速・停止は自由。

## 計算量

観測数を $N$ として構築・一照会とも $O(N)$、空間 $O(N)$。

## なぜ正しいか

位置 $x$ で可能な速さは $\sqrt{2ax}$ 以下である。したがって時刻 $t$ に位置が $x$ 以下という制約は、到着時刻に $t+\sqrt{2D/a}-\sqrt{2x/a}$ の下界を与える。各区間の先行車位置は線形なので、その区間内では両端を確認すればよい。この下界の最大に達するまで出発を遅らせ、その後一定加速度で走ればすべての制約を守る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoPassingDownhillArrival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=NoPassingDownhillArrival;
    std::vector<A::Observation> lead{{0,0},{10,100}};
    A p(100,lead);
    assert(std::abs(p.earliest(8)-10)<1e-12L);
}
~~~
{% endraw %}
