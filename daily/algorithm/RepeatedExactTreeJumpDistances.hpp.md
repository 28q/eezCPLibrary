---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedExactTreeJumpDistances.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedExactTreeJumpDistances.hpp
  bundledCode: "#line 2 \"daily/algorithm/RepeatedExactTreeJumpDistances.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedExactTreeJumpDistances.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RepeatedExactTreeJumpDistances.hpp\"\
    \n#include <queue>\n\nnamespace eez::daily {\nstruct RepeatedExactTreeJumpDistances\
    \ {\n    static std::vector<int> minimum(const std::vector<int>& p,int s,int k){\n\
    \        transport_detail::Tree t(p);int n=t.n;transport_detail::check(s>=0&&s<n&&k>0);\n\
    \        std::vector<int> ans(n,-1);ans[s]=0;if(k>=n)return ans;\n        std::vector<std::vector<int>>\
    \ g(n);for(int u:t.order)if(p[u]>=0){g[u].push_back(p[u]);g[p[u]].push_back(u);}\n\
    \        struct State{int v,from,step,jumps;};std::queue<State> q;q.push({s,-1,0,0});\n\
    \        std::vector<std::vector<int>> first(n,std::vector<int>(k,-2));\n    \
    \    while(!q.empty()){auto [u,from,r,jumps]=q.front();q.pop();int& old=first[u][r];\n\
    \            auto push=[&](int x){bool end=r+1==k;q.push({x,u,end?0:r+1,jumps+int(end)});};\n\
    \            if(old==-2){old=(r?from:-3);if(!r)ans[u]=jumps;\n               \
    \ for(int v:g[u])if(!r||v!=from)push(v);}\n            else if(old>=0&&old!=from){int\
    \ v=old;old=-3;push(v);}\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedExactTreeJumpDistances.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedExactTreeJumpDistances.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n\nnamespace eez::daily\
    \ {\nstruct RepeatedExactTreeJumpDistances {\n    static std::vector<int> minimum(const\
    \ std::vector<int>& p,int s,int k){\n        transport_detail::Tree t(p);int n=t.n;transport_detail::check(s>=0&&s<n&&k>0);\n\
    \        std::vector<int> ans(n,-1);ans[s]=0;if(k>=n)return ans;\n        std::vector<std::vector<int>>\
    \ g(n);for(int u:t.order)if(p[u]>=0){g[u].push_back(p[u]);g[p[u]].push_back(u);}\n\
    \        struct State{int v,from,step,jumps;};std::queue<State> q;q.push({s,-1,0,0});\n\
    \        std::vector<std::vector<int>> first(n,std::vector<int>(k,-2));\n    \
    \    while(!q.empty()){auto [u,from,r,jumps]=q.front();q.pop();int& old=first[u][r];\n\
    \            auto push=[&](int x){bool end=r+1==k;q.push({x,u,end?0:r+1,jumps+int(end)});};\n\
    \            if(old==-2){old=(r?from:-3);if(!r)ans[u]=jumps;\n               \
    \ for(int v:g[u])if(!r||v!=from)push(v);}\n            else if(old>=0&&old!=from){int\
    \ v=old;old=-3;push(v);}\n        }\n        return ans;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RepeatedExactTreeJumpDistances.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedExactTreeJumpDistances.hpp
layout: document
title: "\u6728\u4E0A\u3067\u4E00\u5B9A\u8DDD\u96E2\u3060\u3051\u7E70\u308A\u8FD4\u3059\
  \u5404\u99C5\u3078\u306E\u6700\u5C11\u30B8\u30E3\u30F3\u30D7\u6570"
---

## 問題

木で現在地から距離がちょうど指定値の頂点へ跳べる。始点から各駅に着くまでの最少ジャンプ数を求める。

## API

`minimum(parent,source,k)`。単位辺の木で $K\ge1$。始点は 0 回。

## 計算量

$K<N$ の場合は時間・空間 $O(NK)$。$K\ge N$ は $O(N)$。

## なぜ正しいか

距離 $K$ の一跳躍は木上の $K$ 歩の即時折返しのない行程と等しい。駅・跳躍内の歩数ごとに、最初に到着した方向から許される全辺を一度展開する。別方向から着く機会があれば、最初の到着で禁止された一辺だけを追加展開すれば十分。跳躍境界では折返しも許し、幅優先で最少手数を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatedExactTreeJumpDistances.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((RepeatedExactTreeJumpDistances::minimum({-1,0,1,2,3},0,2)==std::vector<int>{0,-1,1,-1,2}));
}
~~~
{% endraw %}
