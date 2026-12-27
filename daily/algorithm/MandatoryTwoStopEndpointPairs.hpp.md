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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MandatoryTwoStopEndpointPairs\
    \ {\n    std::vector<int> left,right;\n    std::uint64_t count() const {return\
    \ std::uint64_t(left.size())*right.size();}\n    static MandatoryTwoStopEndpointPairs\
    \ solve(int n,std::span<const std::pair<int,int>> e,int a,int b) {\n        using\
    \ transport_detail::check;\n        check(0<=a&&a<n&&0<=b&&b<n&&a!=b); std::vector<std::vector<int>>\
    \ g(n);\n        for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto visit=[&](int start,int skip){\n            std::vector<char> used(n);std::vector<int>\
    \ q{start};used[start]=1;\n            for(std::size_t i=0;i<q.size();++i) for(int\
    \ v:g[q[i]]) if(v!=skip&&!used[v]){used[v]=1;q.push_back(v);}\n            return\
    \ used;\n        };\n        auto all=visit(a,-1);check(std::find(all.begin(),all.end(),0)==all.end());\n\
    \        auto x=visit(b,a),y=visit(a,b);MandatoryTwoStopEndpointPairs out;\n \
    \       for(int v=0;v<n;++v) if(v!=a&&v!=b){if(!x[v])out.left.push_back(v);if(!y[v])out.right.push_back(v);}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryTwoStopEndpointPairs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MandatoryTwoStopEndpointPairs {\n    std::vector<int> left,right;\n\
    \    std::uint64_t count() const {return std::uint64_t(left.size())*right.size();}\n\
    \    static MandatoryTwoStopEndpointPairs solve(int n,std::span<const std::pair<int,int>>\
    \ e,int a,int b) {\n        using transport_detail::check;\n        check(0<=a&&a<n&&0<=b&&b<n&&a!=b);\
    \ std::vector<std::vector<int>> g(n);\n        for(auto [u,v]:e){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \        auto visit=[&](int start,int skip){\n            std::vector<char> used(n);std::vector<int>\
    \ q{start};used[start]=1;\n            for(std::size_t i=0;i<q.size();++i) for(int\
    \ v:g[q[i]]) if(v!=skip&&!used[v]){used[v]=1;q.push_back(v);}\n            return\
    \ used;\n        };\n        auto all=visit(a,-1);check(std::find(all.begin(),all.end(),0)==all.end());\n\
    \        auto x=visit(b,a),y=visit(a,b);MandatoryTwoStopEndpointPairs out;\n \
    \       for(int v=0;v<n;++v) if(v!=a&&v!=b){if(!x[v])out.left.push_back(v);if(!y[v])out.right.push_back(v);}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MandatoryTwoStopEndpointPairs.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6307\u5B9A\u99C5\u304C\u3069\u306E\u884C\u7A0B\u306B\u3082\
  \u542B\u307E\u308C\u308B\u8D77\u7D42\u70B9\u6570"
---

## 問題

連結な無向道路網と異なる指定駅 A,B に対し、他の二駅間の全ての道が A と B をともに経由するような順序なし駅対の個数を求める。

## API

`MandatoryTwoStopEndpointPairs::solve(n, roads, a, b)`。駅は 0 始まり。多重辺可。`left` と `right` の直積がちょうど答えで、`count()` は順序なし対の総数を返す。非連結や指定駅の重複は `invalid_argument`。

## 計算量

駅数 $N$、道路数 $M$ に対し、時間・空間とも $O(N+M)$。

## なぜ正しいか

A を除いたとき B から届かない駅を左、B を除いたとき A から届かない駅を右とする。左から右へは必ず A、B の順に通る。逆に A と B がともにある起終点の単純路を選ぶと、先に出会う指定駅を A として、始点から B を A なしで結ぶ道は存在しない（あれば終点まで A を避けられる）。終点についても同様。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryTwoStopEndpointPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    assert(MandatoryTwoStopEndpointPairs::solve(4,e,1,2).count()==1);
}
~~~
{% endraw %}
