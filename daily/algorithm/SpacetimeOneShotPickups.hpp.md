---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SpacetimeOneShotPickups.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacetimeOneShotPickups.hpp
  bundledCode: "#line 2 \"daily/algorithm/SpacetimeOneShotPickups.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SpacetimeOneShotPickups.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SpacetimeOneShotPickups.hpp\"\
    \n#include <map>\n#include <tuple>\n\nnamespace eez::daily {\nstruct SpacetimeOneShotPickups\
    \ {\n    struct Event{std::uint32_t time;std::int32_t position;std::uint32_t count;bool\
    \ worker;};\n    static std::uint64_t maximum(std::span<const Event> events){\n\
    \        using I=std::int64_t;using U=std::uint64_t;(void)transport_detail::size(events.size());std::vector<std::tuple<I,bool,I,U>>\
    \ a;\n        for(auto[t,x,q,w]:events)a.emplace_back(I(t)+x,!w,I(t)-x,q);\n \
    \       std::sort(a.begin(),a.end());std::map<I,U> available;U ans=0;\n      \
    \  for(auto[u,item,v,count]:a){(void)u;if(!item){available[v]+=count;continue;}\n\
    \            while(count){auto it=available.upper_bound(v);if(it==available.begin())break;--it;\n\
    \                U z=std::min(count,it->second);count-=z;it->second-=z;ans+=z;if(!it->second)available.erase(it);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpacetimeOneShotPickups.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SpacetimeOneShotPickups.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <tuple>\n\nnamespace\
    \ eez::daily {\nstruct SpacetimeOneShotPickups {\n    struct Event{std::uint32_t\
    \ time;std::int32_t position;std::uint32_t count;bool worker;};\n    static std::uint64_t\
    \ maximum(std::span<const Event> events){\n        using I=std::int64_t;using\
    \ U=std::uint64_t;(void)transport_detail::size(events.size());std::vector<std::tuple<I,bool,I,U>>\
    \ a;\n        for(auto[t,x,q,w]:events)a.emplace_back(I(t)+x,!w,I(t)-x,q);\n \
    \       std::sort(a.begin(),a.end());std::map<I,U> available;U ans=0;\n      \
    \  for(auto[u,item,v,count]:a){(void)u;if(!item){available[v]+=count;continue;}\n\
    \            while(count){auto it=available.upper_bound(v);if(it==available.begin())break;--it;\n\
    \                U z=std::min(count,it->second);count-=z;it->second-=z;ans+=z;if(!it->second)available.erase(it);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SpacetimeOneShotPickups.hpp
  requiredBy:
  - tests/sequence_transport/batch2_33.cpp
  - tests/sequence_transport/official2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SpacetimeOneShotPickups.hpp
layout: document
title: "\u4E00\u6B21\u5143\u6642\u7A7A\u306E\u5230\u9054\u53EF\u80FD\u6027\u3092\u8FBA\
  \u3068\u3059\u308B\u6700\u5927\u4E00\u5BFE\u4E00\u30DE\u30C3\u30C1\u30F3\u30B0"
---

## 問題

直線上の地点と時刻に作業員と荷物の出現イベントが与えられる。一人は出現後に速さ一以下で移動し一件だけ扱える。出現時刻にちょうど引き取れる総件数を最大化する。

## API

`maximum(events)`。`Event{time,position,count,worker}` は同型の作業員または荷物の出現。時刻は非負 32 ビット、座標は符号付き 32 ビット、同時刻同地点での引取りが可能。

## 計算量

イベント数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。人数・荷物数を一件ずつ展開しない。

## なぜ正しいか

座標を $u=t+x, v=t-x$ に変えると、作業員が荷物に間に合う条件はその両座標が荷物以下であること。$u$ 昇順に走査し、各荷物に対して使える $v$ の中で最大の在庫から割り当てる。小さい $v$ の作業員を将来のより小さい上限に残す交換で最適性が保たれる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SpacetimeOneShotPickups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SpacetimeOneShotPickups;std::vector<P::Event> e{{0,0,8,true},{3,3,5,false},{1,4,7,false}};
    assert(P::maximum(e)==5);
}
~~~
{% endraw %}
