---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_39.cpp
    title: tests/sequence_transport/batch2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_39.cpp
    title: tests/sequence_transport/official2_39.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadCostsPlusLargestStationFee.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadCostsPlusLargestStationFee.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadCostsPlusLargestStationFee.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RoadCostsPlusLargestStationFee.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/RoadCostsPlusLargestStationFee.hpp\"\
    \n#include <numeric>\n\nnamespace eez::daily {\nstruct RoadCostsPlusLargestStationFee\
    \ {\n    struct Road{int u,v;std::uint32_t cost;};\n    static std::vector<std::vector<std::int64_t>>\
    \ costs(const std::vector<std::uint32_t>& fee,const std::vector<Road>& e) {\n\
    \        using namespace transport_detail;using I=std::int64_t;int n=size(fee.size());std::vector<std::vector<I>>d(n,std::vector<I>(n,-1)),ans=d;\n\
    \        for(int i=0;i<n;++i){d[i][i]=0;ans[i][i]=fee[i];}for(auto[u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(d[u][v]<0||w<d[u][v])d[u][v]=d[v][u]=w;}\n\
    \        std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return fee[a]<fee[b];});\n        for(int h:order){for(int i=0;i<n;++i)if(d[i][h]>=0)for(int\
    \ j=0;j<n;++j)if(d[h][j]>=0){\n                    U z=U(d[i][h])+U(d[h][j]);if(z<=U(std::numeric_limits<I>::max())&&(d[i][j]<0||z<U(d[i][j])))d[i][j]=I(z);}\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto w=std::max({fee[i],fee[j],fee[h]});U\
    \ val=U(d[i][j])+w;\n                    if(val<=U(std::numeric_limits<I>::max())&&(ans[i][j]<0||val<U(ans[i][j])))ans[i][j]=I(val);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadCostsPlusLargestStationFee.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadCostsPlusLargestStationFee.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n\nnamespace eez::daily\
    \ {\nstruct RoadCostsPlusLargestStationFee {\n    struct Road{int u,v;std::uint32_t\
    \ cost;};\n    static std::vector<std::vector<std::int64_t>> costs(const std::vector<std::uint32_t>&\
    \ fee,const std::vector<Road>& e) {\n        using namespace transport_detail;using\
    \ I=std::int64_t;int n=size(fee.size());std::vector<std::vector<I>>d(n,std::vector<I>(n,-1)),ans=d;\n\
    \        for(int i=0;i<n;++i){d[i][i]=0;ans[i][i]=fee[i];}for(auto[u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(d[u][v]<0||w<d[u][v])d[u][v]=d[v][u]=w;}\n\
    \        std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ a,int b){return fee[a]<fee[b];});\n        for(int h:order){for(int i=0;i<n;++i)if(d[i][h]>=0)for(int\
    \ j=0;j<n;++j)if(d[h][j]>=0){\n                    U z=U(d[i][h])+U(d[h][j]);if(z<=U(std::numeric_limits<I>::max())&&(d[i][j]<0||z<U(d[i][j])))d[i][j]=I(z);}\n\
    \            for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto w=std::max({fee[i],fee[j],fee[h]});U\
    \ val=U(d[i][j])+w;\n                    if(val<=U(std::numeric_limits<I>::max())&&(ans[i][j]<0||val<U(ans[i][j])))ans[i][j]=I(val);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadCostsPlusLargestStationFee.hpp
  requiredBy:
  - tests/sequence_transport/batch2_39.cpp
  - tests/sequence_transport/official2_39.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadCostsPlusLargestStationFee.hpp
layout: document
title: "\u9053\u8DEF\u8CBB\u306E\u7DCF\u548C\u3068\u6700\u5927\u306E\u4E00\u99C5\u6599\
  \u91D1\u3092\u5408\u308F\u305B\u305F\u6700\u5C0F\u8CBB\u7528"
---

## 問題

道路ごとの運賃と駅ごとの付加料金が与えられる。各駅対について、道路費の和に経路で最も高い一駅の料金を一度だけ加えた費用の最小値を求める。

## API

`RoadCostsPlusLargestStationFee::costs(fee,roads)` は `vector<vector<int64_t>>`。`Road{u,v,cost}` は無向。駅・道路料金は `uint32_t`。同一駅の費用はその駅の料金。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2)$。

## なぜ正しいか

経由を許す駅を駅料金の昇順に増やし、道路費の最短値を更新する。新たな経由駅の料金と両端料金の最大を加えて答え候補にする。任意の最適行程について、その最も高い経由駅が許された段階で候補費用は最適値以下になり、元の経路より安く誤評価することもない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadCostsPlusLargestStationFee.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=RoadCostsPlusLargestStationFee;
    std::vector<std::uint32_t> f{2,20,5};
    std::vector<A::Road> e{{0,1,1},{1,2,1},{0,2,9}};
    assert(A::costs(f,e)[0][2]==14);
}
~~~
{% endraw %}
