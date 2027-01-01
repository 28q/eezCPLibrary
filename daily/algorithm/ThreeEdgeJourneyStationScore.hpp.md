---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_36.cpp
    title: tests/sequence_transport/batch2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_36.cpp
    title: tests/sequence_transport/official2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeEdgeJourneyStationScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeEdgeJourneyStationScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeEdgeJourneyStationScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeEdgeJourneyStationScore.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ThreeEdgeJourneyStationScore.hpp\"\
    \n#include <array>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct ThreeEdgeJourneyStationScore {\n    struct Result {std::int64_t score;std::array<int,4>\
    \ stops;};\n    static std::optional<Result> best(const std::vector<std::int32_t>&\
    \ weight,const std::vector<std::pair<int,int>>& roads) {\n        using namespace\
    \ transport_detail;int n=size(weight.size());std::vector<std::array<int,3>> adj(n,{-1,-1,-1});\n\
    \        auto keep=[&](int u,int v){auto& top=adj[u];if(std::find(top.begin(),top.end(),v)!=top.end())return;\n\
    \            for(int& x:top)if(x<0||weight[v]>weight[x]){std::swap(x,v);if(v<0)break;}};\n\
    \        for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);keep(a,b);keep(b,a);}\n\
    \        std::optional<Result> r;for(auto [b,c]:roads)for(int a:adj[b])if(a>=0&&a!=c)\n\
    \            for(int d:adj[c])if(d>=0&&d!=a&&d!=b){std::int64_t sum=std::int64_t(weight[a])+weight[b]+weight[c]+weight[d];\n\
    \                if(!r||sum>r->score)r=Result{sum,{a,b,c,d}};}\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeEdgeJourneyStationScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeEdgeJourneyStationScore.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct ThreeEdgeJourneyStationScore\
    \ {\n    struct Result {std::int64_t score;std::array<int,4> stops;};\n    static\
    \ std::optional<Result> best(const std::vector<std::int32_t>& weight,const std::vector<std::pair<int,int>>&\
    \ roads) {\n        using namespace transport_detail;int n=size(weight.size());std::vector<std::array<int,3>>\
    \ adj(n,{-1,-1,-1});\n        auto keep=[&](int u,int v){auto& top=adj[u];if(std::find(top.begin(),top.end(),v)!=top.end())return;\n\
    \            for(int& x:top)if(x<0||weight[v]>weight[x]){std::swap(x,v);if(v<0)break;}};\n\
    \        for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);keep(a,b);keep(b,a);}\n\
    \        std::optional<Result> r;for(auto [b,c]:roads)for(int a:adj[b])if(a>=0&&a!=c)\n\
    \            for(int d:adj[c])if(d>=0&&d!=a&&d!=b){std::int64_t sum=std::int64_t(weight[a])+weight[b]+weight[c]+weight[d];\n\
    \                if(!r||sum>r->score)r=Result{sum,{a,b,c,d}};}\n        return\
    \ r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ThreeEdgeJourneyStationScore.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeEdgeJourneyStationScore.hpp
layout: document
title: "\u9577\u30553\u306E\u5358\u7D14\u8DEF\u306E\u6700\u5927\u9802\u70B9\u91CD\u307F\
  \u548C"
---

## 問題

単純無向道路網と各駅の整数得点が与えられる。四つの異なる駅を三本の道路で順に訪れるとき、合計得点が最大の駅列を求める。

## API

`ThreeEdgeJourneyStationScore::best(weight,roads)` は `optional<Result{score,stops}>` を返す。駅番号は 0 始まり、得点は符号付き 32 bit。自己ループは禁止、同じ道路の重複入力は答えを変えない。

## 計算量

時間 $O(N+M)$、空間 $O(N)$（入力を除く）。

## なぜ正しいか

中央道路 $bc$ を固定する。始点 $a$ を選ぶときは $c$ と終点以外の二駅だけを避ければよい。したがって両端それぞれで得点上位三つの異なる隣駅を保存すれば、最適解が残る。候補を総当たりして四駅の相異性を検査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeEdgeJourneyStationScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> w{-1,5,2,4};
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    auto r=ThreeEdgeJourneyStationScore::best(w,e);
    assert(r && r->score==10);
}
~~~
{% endraw %}
