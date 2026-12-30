---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeafJoinedStarDepots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafJoinedStarDepots.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeafJoinedStarDepots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafJoinedStarDepots.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LeafJoinedStarDepots.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct LeafJoinedStarDepots {\n\
    \    struct Plan{std::vector<int> centers,owner;};\n    static std::optional<Plan>\
    \ solve(std::span<const int> p){\n        transport_detail::Tree t(p);int n=t.n;if(n<3)return\
    \ {};\n        std::vector<std::vector<int>> g=t.child;for(int i=0;i<n;++i)if(p[i]>=0)g[i].push_back(p[i]);\n\
    \        int leaf=0;while(g[leaf].size()!=1)++leaf;std::vector<int>d(n,-1),q{leaf};d[leaf]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \        Plan a{{},std::vector<int>(n,-1)};for(int i=0;i<n;++i)if(d[i]%3==1){if(g[i].size()<2)return\
    \ {};a.centers.push_back(i);a.owner[i]=i;}\n        for(int i=0;i<n;++i)if(d[i]%3!=1){if(g[i].size()>2)return\
    \ {};\n            for(int v:g[i])if(d[v]%3==1){if(a.owner[i]>=0)return {};a.owner[i]=v;}\n\
    \            if(a.owner[i]<0)return {};\n        }\n        return a;\n    }\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafJoinedStarDepots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeafJoinedStarDepots.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct LeafJoinedStarDepots {\n    struct Plan{std::vector<int> centers,owner;};\n\
    \    static std::optional<Plan> solve(std::span<const int> p){\n        transport_detail::Tree\
    \ t(p);int n=t.n;if(n<3)return {};\n        std::vector<std::vector<int>> g=t.child;for(int\
    \ i=0;i<n;++i)if(p[i]>=0)g[i].push_back(p[i]);\n        int leaf=0;while(g[leaf].size()!=1)++leaf;std::vector<int>d(n,-1),q{leaf};d[leaf]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}\n\
    \        Plan a{{},std::vector<int>(n,-1)};for(int i=0;i<n;++i)if(d[i]%3==1){if(g[i].size()<2)return\
    \ {};a.centers.push_back(i);a.owner[i]=i;}\n        for(int i=0;i<n;++i)if(d[i]%3!=1){if(g[i].size()>2)return\
    \ {};\n            for(int v:g[i])if(d[v]%3==1){if(a.owner[i]>=0)return {};a.owner[i]=v;}\n\
    \            if(a.owner[i]<0)return {};\n        }\n        return a;\n    }\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LeafJoinedStarDepots.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeafJoinedStarDepots.hpp
layout: document
title: "\u6728\u306E\u9802\u70B9\u7D20\u306A\u661F\u30B0\u30E9\u30D5\u5206\u5272\u3068\
  \u7570\u306A\u308B\u661F\u306E\u8449\u9593\u63A5\u7D9A\u5236\u7D04"
---

## 問題

木の各駅を中心と隣接駅からなる互いに素な星型路線区に分割する。各中心には二葉以上、異なる路線区の連絡辺は葉同士を結び各葉一回までとし、分割可能性と中心・所属を求める。

## API

`solve(parent)` は `optional<Plan>`。根が `-1` の木に対し各駅の所属中心 `owner` と中心一覧 `centers` を返す。各区のレベルは、中心を除く所属駅数。整形式の木で区分けがないときは `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

完成した木の葉は連絡辺を持たず、隣は必ず区の中心である。隣接する区の中心間距離は三なので、この葉からの距離が $1\bmod3$ の駅だけが中心になる。各非中心が中心ちょうど一つに隣接し、非中心同士の連絡が各葉高々一つ、各中心の次数が二以上かを確認すれば、この候補が実際の分割であることも保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeafJoinedStarDepots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3,4}; auto a=LeafJoinedStarDepots::solve(p);
    assert(a && a->centers.size()==2 && a->owner[2]!=a->owner[3]);
}
~~~
{% endraw %}
