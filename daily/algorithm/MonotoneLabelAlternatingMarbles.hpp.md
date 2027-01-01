---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MonotoneLabelAlternatingMarbles\
    \ {\n    struct Road{int from,to,label;};\n    static std::vector<std::vector<int>>\
    \ solve(int n,std::span<const Road> roads){\n        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        std::vector<int> indeg(n),q;for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&w>=0);g[u].emplace_back(v,w);++indeg[v];}\n\
    \        for(int u=0;u<n;++u)if(!indeg[u])q.push_back(u);\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(auto [v,w]:g[q[i]]){(void)w;if(!--indeg[v])q.push_back(v);}\n\
    \        check(size(q.size())==n);std::vector<std::vector<int>> ans(n,std::vector<int>(n,-1));\n\
    \        for(long long s=2LL*n-2;s>=0;--s)for(long long i=std::max(0LL,s-n+1);i<n&&i<=s;++i){\n\
    \            int u=q[i],v=q[s-i];for(auto [x,w]:g[u])if(w>ans[v][x])ans[u][v]=std::max(ans[u][v],w);\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneLabelAlternatingMarbles.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MonotoneLabelAlternatingMarbles {\n    struct Road{int from,to,label;};\n\
    \    static std::vector<std::vector<int>> solve(int n,std::span<const Road> roads){\n\
    \        using namespace transport_detail;check(n>=0);size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        std::vector<int> indeg(n),q;for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&w>=0);g[u].emplace_back(v,w);++indeg[v];}\n\
    \        for(int u=0;u<n;++u)if(!indeg[u])q.push_back(u);\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(auto [v,w]:g[q[i]]){(void)w;if(!--indeg[v])q.push_back(v);}\n\
    \        check(size(q.size())==n);std::vector<std::vector<int>> ans(n,std::vector<int>(n,-1));\n\
    \        for(long long s=2LL*n-2;s>=0;--s)for(long long i=std::max(0LL,s-n+1);i<n&&i<=s;++i){\n\
    \            int u=q[i],v=q[s-i];for(auto [x,w]:g[u])if(w>ans[v][x])ans[u][v]=std::max(ans[u][v],w);\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonotoneLabelAlternatingMarbles.hpp
layout: document
title: "\u8FBA\u30E9\u30D9\u30EB\u975E\u6E1B\u5C11\u5236\u7D04\u4ED8\u304D\u4E8C\u99D2\
  \u4EA4\u4E92\u79FB\u52D5\u30B2\u30FC\u30E0\u306E\u52DD\u6557\u8868"
---

## 問題

文字ラベル付き DAG に二駒を置き、各手番で自分の駒だけを進める。直前の手のラベル未満を使えず、動けないと負けのときの全初期対の勝敗を求める。

## API

`MonotoneLabelAlternatingMarbles::solve(n, edges)`。`Road{from,to,label}` のラベルは非負整数。戻り値 `[u][v]` は手番の駒が `u`、相手が `v` のとき勝てる直前ラベルの最大値（常に負けなら `-1`）。開始時は `>=0` なら勝ち。DAG 限定。

## 計算量

時間 $O(N^2+NM)$、空間 $O(N^2+M)$。

## なぜ正しいか

前手のラベルが小さいほど手が増えるので、勝てるラベルの集合は初期区間。ラベル $w$ で $u$ から $x$ へ動いて勝てるのは、相手視点 $(v,x)$ の上限が $w$ 未満のとき。両駒のトポロジカル順位の和が必ず増えるので、その和の降順に確定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneLabelAlternatingMarbles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=MonotoneLabelAlternatingMarbles;
    const std::vector<R::Road> e{{0,1,2}};
    auto r=R::solve(2,e);
    assert(r[0][1]==2 && r[1][0]==-1);
}
~~~
{% endraw %}
