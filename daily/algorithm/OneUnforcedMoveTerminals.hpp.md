---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnforcedMoveTerminals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnforcedMoveTerminals.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneUnforcedMoveTerminals.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnforcedMoveTerminals.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneUnforcedMoveTerminals.hpp\"\
    \n#include <array>\n#include <utility>\n\nnamespace eez::daily {\nstruct OneUnforcedMoveTerminals\
    \ {\n    static std::vector<int> possible(const std::vector<int>& next,const std::vector<std::pair<int,int>>&\
    \ extra,int s){\n        int n=transport_detail::size(next.size());auto legal=[n](int\
    \ v){return 0<=v&&v<n;};\n        transport_detail::check(legal(s));for(int v:next)transport_detail::check(v==-1||legal(v));\n\
    \        std::vector<std::vector<int>> g(n);for(auto [a,b]:extra){transport_detail::check(legal(a)&&legal(b));g[a].push_back(b);}\n\
    \        std::vector<std::array<bool,2>> seen(n);std::vector<std::pair<int,int>>\
    \ q;\n        auto put=[&](int v,int u){if(!seen[v][u]){seen[v][u]=true;q.emplace_back(v,u);}};put(s,0);\n\
    \        for(std::size_t i=0;i<q.size();++i){auto [v,u]=q[i];if(next[v]>=0)put(next[v],u);if(!u)for(int\
    \ w:g[v])put(w,1);}\n        std::vector<int> out;for(int v=0;v<n;++v)if(next[v]<0&&(seen[v][0]||seen[v][1]))out.push_back(v);return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnforcedMoveTerminals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnforcedMoveTerminals.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct OneUnforcedMoveTerminals {\n    static std::vector<int>\
    \ possible(const std::vector<int>& next,const std::vector<std::pair<int,int>>&\
    \ extra,int s){\n        int n=transport_detail::size(next.size());auto legal=[n](int\
    \ v){return 0<=v&&v<n;};\n        transport_detail::check(legal(s));for(int v:next)transport_detail::check(v==-1||legal(v));\n\
    \        std::vector<std::vector<int>> g(n);for(auto [a,b]:extra){transport_detail::check(legal(a)&&legal(b));g[a].push_back(b);}\n\
    \        std::vector<std::array<bool,2>> seen(n);std::vector<std::pair<int,int>>\
    \ q;\n        auto put=[&](int v,int u){if(!seen[v][u]){seen[v][u]=true;q.emplace_back(v,u);}};put(s,0);\n\
    \        for(std::size_t i=0;i<q.size();++i){auto [v,u]=q[i];if(next[v]>=0)put(next[v],u);if(!u)for(int\
    \ w:g[v])put(w,1);}\n        std::vector<int> out;for(int v=0;v<n;++v)if(next[v]<0&&(seen[v][0]||seen[v][1]))out.push_back(v);return\
    \ out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneUnforcedMoveTerminals.hpp
  requiredBy:
  - tests/sequence_transport/batch2_42.cpp
  - tests/sequence_transport/official2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneUnforcedMoveTerminals.hpp
layout: document
title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306B\u4E00\u5EA6\u3060\u3051\u8FFD\u52A0\u8FBA\
  \u306E\u5229\u7528\u3092\u8A31\u3059\u5230\u9054\u7D42\u7AEF\u96C6\u5408"
---

## 問題

各地点で通常は決まった次の駅へ進み、指定がなければ止まる。一度だけ別の有向辺を使ってよいとき、停止し得る全駅を求める。

## API

`possible(next,extra,s)`。`next[v]=-1` は通常停止、その他は強制遷移先。`extra` は一度だけ許される辺の一覧。停止駅でも予定外の辺を使える。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

通常遷移は使用有無を変えず、予定外の辺は未使用から使用済みへ進む。二層の到達性を探索し、どちらかの層で着ける通常終端だけが停止候補になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUnforcedMoveTerminals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((OneUnforcedMoveTerminals::possible({1,0,-1},{{1,2}},0)==std::vector<int>{2}));
}
~~~
{% endraw %}
