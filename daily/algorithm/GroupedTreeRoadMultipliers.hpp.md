---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedTreeRoadMultipliers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedTreeRoadMultipliers.hpp
  bundledCode: "#line 2 \"daily/algorithm/GroupedTreeRoadMultipliers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedTreeRoadMultipliers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/GroupedTreeRoadMultipliers.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t grouped_tree_road_multipliers(const\
    \ std::vector<int>&parent,std::vector<std::uint32_t>factors,std::uint32_t mod=1000000007){\n\
    \    using namespace transport_detail;check(mod>0);for(auto x:factors)check(x>=2);Tree\
    \ t(parent);check(t.n>=2);\n    std::vector<int>sz(t.n,1);std::vector<U>contrib;for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(parent[v]>=0){contrib.push_back(U(sz[v])*(t.n-sz[v]));sz[parent[v]]+=sz[v];}}\n\
    \    std::sort(contrib.begin(),contrib.end());std::sort(factors.begin(),factors.end());std::size_t\
    \ e=contrib.size(),m=factors.size(),ones=e>m?e-m:0;U out=0;\n    for(std::size_t\
    \ i=0;i<e;++i){U mult=1;if(i>=ones){std::size_t j=i-ones;if(i+1==e){for(;j<m;++j)mult=(mult*factors[j])%mod;}else\
    \ mult=factors[j];}\n        out=(out+(contrib[i]%mod)*mult)%mod;}\n    return\
    \ static_cast<std::uint32_t>(out);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedTreeRoadMultipliers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedTreeRoadMultipliers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ grouped_tree_road_multipliers(const std::vector<int>&parent,std::vector<std::uint32_t>factors,std::uint32_t\
    \ mod=1000000007){\n    using namespace transport_detail;check(mod>0);for(auto\
    \ x:factors)check(x>=2);Tree t(parent);check(t.n>=2);\n    std::vector<int>sz(t.n,1);std::vector<U>contrib;for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(parent[v]>=0){contrib.push_back(U(sz[v])*(t.n-sz[v]));sz[parent[v]]+=sz[v];}}\n\
    \    std::sort(contrib.begin(),contrib.end());std::sort(factors.begin(),factors.end());std::size_t\
    \ e=contrib.size(),m=factors.size(),ones=e>m?e-m:0;U out=0;\n    for(std::size_t\
    \ i=0;i<e;++i){U mult=1;if(i>=ones){std::size_t j=i-ones;if(i+1==e){for(;j<m;++j)mult=(mult*factors[j])%mod;}else\
    \ mult=factors[j];}\n        out=(out+(contrib[i]%mod)*mult)%mod;}\n    return\
    \ static_cast<std::uint32_t>(out);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GroupedTreeRoadMultipliers.hpp
  requiredBy:
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GroupedTreeRoadMultipliers.hpp
layout: document
title: "\u9053\u8DEF\u306E\u6B63\u4E57\u6570\u3092\u914D\u5206\u3057\u3066\u5168\u90FD\
  \u5E02\u5BFE\u306E\u8DDD\u96E2\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

## 問題

与えられた乗数を木の各辺へ積として配分する。空群を最少にしてから、すべての都市対の距離和を最大にする。

## API

`grouped_tree_road_multipliers(parent, factors, mod=1000000007)`。$N\ge2$、個々の `uint32_t` 乗数は 2 以上で不可分の品とみなす。各辺の長さは配った値の積、空なら 1。任意の正の 32 bit 法を指定可。

## 計算量

$N$ 都市、$M$ 乗数に対し時間 $O(N\log N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

辺を切った片側の大きさが $s$ なら、この辺を通る頂点対は $s(N-s)$ 組。大きい辺長を大きい寄与に対応させるのが最適。乗数が多すぎるとき、複数個を持つ小さいグループから最大グループへ一個移しても値は減らない。さらに最大グループには大きい乗数から集めるのがよい。まとめた積は巨大なので、数学的に最大であることを保ったまま最後の辺に割り当て、値だけを法で計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GroupedTreeRoadMultipliers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(grouped_tree_road_multipliers({-1,0,1},{2,3,5},1000)==34);
}
~~~
{% endraw %}
