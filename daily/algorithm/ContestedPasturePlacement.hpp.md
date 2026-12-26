---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_08.cpp
    title: tests/sequence_transport/batch2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_08.cpp
    title: tests/sequence_transport/official2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ContestedPasturePlacement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestedPasturePlacement.hpp
  bundledCode: "#line 2 \"daily/algorithm/ContestedPasturePlacement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ContestedPasturePlacement.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ContestedPasturePlacement.hpp\"\
    \n#include <functional>\n#include <utility>\n\nnamespace eez::daily {\ninline\
    \ std::uint64_t contested_pasture_placement(std::vector<std::pair<std::int32_t,std::uint32_t>>\
    \ patches,\n                                                 std::vector<std::int32_t>\
    \ rivals, std::size_t k) {\n    using transport_detail::U; using transport_detail::add;\n\
    \    std::sort(patches.begin(),patches.end()); std::sort(rivals.begin(),rivals.end());\n\
    \    rivals.erase(std::unique(rivals.begin(),rivals.end()),rivals.end());\n  \
    \  if(!k) return 0;\n    std::vector<U> gain; std::size_t p=0; U group=0;\n  \
    \  if(rivals.empty()){for(auto [x,w]:patches){(void)x;group=add(group,w);}return\
    \ group;}\n    while(p<patches.size()&&patches[p].first<rivals.front()) group=add(group,patches[p++].second);\n\
    \    gain.push_back(group);\n    for(std::size_t j=0;j+1<rivals.size();++j){\n\
    \        while(p<patches.size()&&patches[p].first==rivals[j]) ++p;\n        std::size_t\
    \ start=p; U best=0,sum=0,total=0;\n        while(p<patches.size()&&patches[p].first<rivals[j+1]){\n\
    \            sum=add(sum,patches[p].second);total=add(total,patches[p].second);\n\
    \            while(2*(std::int64_t(patches[p].first)-patches[start].first)>=std::int64_t(rivals[j+1])-rivals[j])\n\
    \                sum-=patches[start++].second;\n            best=std::max(best,sum);++p;\n\
    \        }\n        gain.push_back(best);gain.push_back(total-best);\n    }\n\
    \    group=0; while(p<patches.size()){if(patches[p].first!=rivals.back()) group=add(group,patches[p].second);++p;}\n\
    \    gain.push_back(group);std::sort(gain.begin(),gain.end(),std::greater<U>{});U\
    \ ans=0;\n    for(std::size_t i=0;i<std::min(k,gain.size());++i) ans=add(ans,gain[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContestedPasturePlacement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ContestedPasturePlacement.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::uint64_t contested_pasture_placement(std::vector<std::pair<std::int32_t,std::uint32_t>>\
    \ patches,\n                                                 std::vector<std::int32_t>\
    \ rivals, std::size_t k) {\n    using transport_detail::U; using transport_detail::add;\n\
    \    std::sort(patches.begin(),patches.end()); std::sort(rivals.begin(),rivals.end());\n\
    \    rivals.erase(std::unique(rivals.begin(),rivals.end()),rivals.end());\n  \
    \  if(!k) return 0;\n    std::vector<U> gain; std::size_t p=0; U group=0;\n  \
    \  if(rivals.empty()){for(auto [x,w]:patches){(void)x;group=add(group,w);}return\
    \ group;}\n    while(p<patches.size()&&patches[p].first<rivals.front()) group=add(group,patches[p++].second);\n\
    \    gain.push_back(group);\n    for(std::size_t j=0;j+1<rivals.size();++j){\n\
    \        while(p<patches.size()&&patches[p].first==rivals[j]) ++p;\n        std::size_t\
    \ start=p; U best=0,sum=0,total=0;\n        while(p<patches.size()&&patches[p].first<rivals[j+1]){\n\
    \            sum=add(sum,patches[p].second);total=add(total,patches[p].second);\n\
    \            while(2*(std::int64_t(patches[p].first)-patches[start].first)>=std::int64_t(rivals[j+1])-rivals[j])\n\
    \                sum-=patches[start++].second;\n            best=std::max(best,sum);++p;\n\
    \        }\n        gain.push_back(best);gain.push_back(total-best);\n    }\n\
    \    group=0; while(p<patches.size()){if(patches[p].first!=rivals.back()) group=add(group,patches[p].second);++p;}\n\
    \    gain.push_back(group);std::sort(gain.begin(),gain.end(),std::greater<U>{});U\
    \ ans=0;\n    for(std::size_t i=0;i<std::min(k,gain.size());++i) ans=add(ans,gain[i]);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ContestedPasturePlacement.hpp
  requiredBy:
  - tests/sequence_transport/batch2_08.cpp
  - tests/sequence_transport/official2_08.cpp
  timestamp: '2026-12-27 02:42:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ContestedPasturePlacement.hpp
layout: document
title: "\u7AF6\u5408\u3059\u308B\u56FA\u5B9A\u62E0\u70B9\u3088\u308A\u8FD1\u304F\u306A\
  \u308B\u3088\u3046\u65B0\u62E0\u70B9\u3092\u7F6E\u3044\u3066\u7372\u5F97\u91CF\u3092\
  \u6700\u5927\u5316\u3059\u308B"
---

## 問題

数直線上の重み付き地点と既設の競合拠点から、任意実座標に置ける新拠点K個でより近くにできる総重み。距離同点は相手側。

## API

`contested_pasture_placement(patches, rivals, k)` は各地点の `(int32_t 座標, uint32_t 重み)`、競合の座標列、新拠点数から `uint64_t` の最大獲得量を返す。競合と同じ座標の重みは獲得できない。競合がない場合は 1 拠点で全量を獲得する。

## 計算量

地点数を $N$、競合数を $M$ とすると時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

隣接する競合の間を $(l,r)$ とする。新拠点一つで左端 $a$、右端 $b$ の草地を両方獲得できる条件は $2(b-a)<r-l$。各地点の許容位置は開区間で、両端の制約が最も厳しいためである。二つの拠点を両競合のすぐ内側に置けば全量を取れる。よってこの区間の限界利益は左からの尺取りで求めた最大量と残量の順で非増加になる。両外側は一拠点で全量。全区間の限界利益の大きい順に採用すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ContestedPasturePlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(contested_pasture_placement({{1,3},{9,4}},{0,10},1)==4);
}
~~~
{% endraw %}
