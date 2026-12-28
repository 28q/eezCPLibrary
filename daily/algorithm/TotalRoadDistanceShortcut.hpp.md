---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TotalRoadDistanceShortcut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalRoadDistanceShortcut.hpp
  bundledCode: "#line 2 \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalRoadDistanceShortcut.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TotalRoadDistanceShortcut.hpp\"\
    \n#include <optional>\n#include <cmath>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct TotalRoadDistanceShortcut {\n    using Point=std::pair<int,int>;struct\
    \ Result{int u,v;long double saving,length;};\n    static std::optional<Result>\
    \ choose(const std::vector<Point>& p,const std::vector<std::pair<int,int>>& roads,\n\
    \                                        long double minimum_saving=1,long double\
    \ eps=1e-12L){\n        using transport_detail::check;check(std::isfinite(minimum_saving)&&minimum_saving>=0&&std::isfinite(eps)&&eps>=0);\n\
    \        int n=transport_detail::size(p.size());using F=long double;\n       \
    \ std::vector<std::vector<F>> d(n,std::vector<F>(n,std::numeric_limits<F>::infinity()));\n\
    \        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n       \
    \ auto length=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int i=0;i<n;++i)d[i][i]=0;\n        for(auto [u,v]:roads){check(u>=0&&v>=0&&u<n&&v<n);d[u][v]=d[v][u]=length(u,v);adj[u][v]=adj[v][u]=true;}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        if(n)for(F x:d[0])check(std::isfinite(x));\n        std::optional<Result>\
    \ best;\n        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(!adj[u][v]){\n \
    \           F l=length(u,v),save=0;\n            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){\n\
    \                F via=l+std::min(d[i][u]+d[v][j],d[i][v]+d[u][j]);save+=std::max(F(0),d[i][j]-via);\n\
    \            }\n            if(save>minimum_saving+eps && (!best || save>best->saving+eps\
    \ ||\n               (std::abs(save-best->saving)<=eps && l+eps<best->length)))best=Result{u,v,save,l};\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalRoadDistanceShortcut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TotalRoadDistanceShortcut.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <cmath>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct TotalRoadDistanceShortcut\
    \ {\n    using Point=std::pair<int,int>;struct Result{int u,v;long double saving,length;};\n\
    \    static std::optional<Result> choose(const std::vector<Point>& p,const std::vector<std::pair<int,int>>&\
    \ roads,\n                                        long double minimum_saving=1,long\
    \ double eps=1e-12L){\n        using transport_detail::check;check(std::isfinite(minimum_saving)&&minimum_saving>=0&&std::isfinite(eps)&&eps>=0);\n\
    \        int n=transport_detail::size(p.size());using F=long double;\n       \
    \ std::vector<std::vector<F>> d(n,std::vector<F>(n,std::numeric_limits<F>::infinity()));\n\
    \        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));\n       \
    \ auto length=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int i=0;i<n;++i)d[i][i]=0;\n        for(auto [u,v]:roads){check(u>=0&&v>=0&&u<n&&v<n);d[u][v]=d[v][u]=length(u,v);adj[u][v]=adj[v][u]=true;}\n\
    \        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \        if(n)for(F x:d[0])check(std::isfinite(x));\n        std::optional<Result>\
    \ best;\n        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(!adj[u][v]){\n \
    \           F l=length(u,v),save=0;\n            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){\n\
    \                F via=l+std::min(d[i][u]+d[v][j],d[i][v]+d[u][j]);save+=std::max(F(0),d[i][j]-via);\n\
    \            }\n            if(save>minimum_saving+eps && (!best || save>best->saving+eps\
    \ ||\n               (std::abs(save-best->saving)<=eps && l+eps<best->length)))best=Result{u,v,save,l};\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TotalRoadDistanceShortcut.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TotalRoadDistanceShortcut.hpp
layout: document
title: "\u5168\u99C5\u5BFE\u306E\u7DCF\u79FB\u52D5\u8DDD\u96E2\u3092\u6700\u3082\u7E2E\
  \u3081\u308B\u65B0\u8A2D\u9053\u8DEF\u3092\u9078\u3076"
---

## 問題

平面上の駅と既存の道路が与えられる。未接続の二駅を一本の直線道路で結んだとき、駅対間の最短距離の総減少が最大となる候補を求める。

## API

`choose(points, roads, minimum_saving=1, eps=1e-12L)`。整数座標、連結な無向道路網に限る。未接続対から選び `Result{u,v,saving,length}` を返す。有意な短縮（下限を超える）がなければ `nullopt`。絶対誤差 `eps` 内の同率は新道が短い順、次に辞書順。

## 計算量

地点数 $N$ のとき時間 $O(N^4+M)$、空間 $O(N^2)$。

## なぜ正しいか

新道の追加で最短路が短くなるなら、非負長なので新道を一度だけ通る最短路が存在する。各駅対で古い距離と新道を両向きに使う二候補の最小を取り、順不同の全駅対でその改善を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TotalRoadDistanceShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=TotalRoadDistanceShortcut;
    auto r=R::choose({{0,0},{2,3},{4,0}},{{0,1},{1,2}});
    assert(r && r->u==0 && r->v==2 && r->saving>3);
}
~~~
{% endraw %}
