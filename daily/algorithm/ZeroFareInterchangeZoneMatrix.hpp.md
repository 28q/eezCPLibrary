---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
  bundledCode: "#line 2 \"daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct ZeroFareInterchangeZoneMatrix\
    \ {\n    struct Road {int u,v;std::uint32_t fare;};\n    using Matrix=std::vector<std::vector<std::int64_t>>;\n\
    \    static std::optional<Matrix> build(const std::vector<int>& zone,int k,const\
    \ std::vector<Road>& e) {\n        using namespace transport_detail;int n=size(zone.size());check(k>0&&k<=n);UnionFind\
    \ f(n);for(int z:zone)check(0<=z&&z<k);\n        for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(!w)f.merge(u,v);}\n\
    \        std::vector<int> rep(k,-1);bool ok=true;for(int v=0;v<n;++v){int& r=rep[zone[v]];if(r<0)r=v;else\
    \ if(!f.same(r,v))ok=false;}\n        check(std::find(rep.begin(),rep.end(),-1)==rep.end());if(!ok)return\
    \ std::nullopt;\n        Matrix d(k,std::vector<std::int64_t>(k,-1));for(int i=0;i<k;++i)d[i][i]=0;\n\
    \        for(auto [u,v,w]:e){int a=zone[u],b=zone[v];if(d[a][b]<0||w<d[a][b])d[a][b]=d[b][a]=w;}\n\
    \        for(int t=0;t<k;++t)for(int i=0;i<k;++i)if(d[i][t]>=0)for(int j=0;j<k;++j)if(d[t][j]>=0){\n\
    \            U x=static_cast<U>(d[i][t])+static_cast<U>(d[t][j]);if(x<=static_cast<U>(std::numeric_limits<std::int64_t>::max())&&(d[i][j]<0||x<static_cast<U>(d[i][j])))d[i][j]=static_cast<std::int64_t>(x);}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\nstruct ZeroFareInterchangeZoneMatrix\
    \ {\n    struct Road {int u,v;std::uint32_t fare;};\n    using Matrix=std::vector<std::vector<std::int64_t>>;\n\
    \    static std::optional<Matrix> build(const std::vector<int>& zone,int k,const\
    \ std::vector<Road>& e) {\n        using namespace transport_detail;int n=size(zone.size());check(k>0&&k<=n);UnionFind\
    \ f(n);for(int z:zone)check(0<=z&&z<k);\n        for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(!w)f.merge(u,v);}\n\
    \        std::vector<int> rep(k,-1);bool ok=true;for(int v=0;v<n;++v){int& r=rep[zone[v]];if(r<0)r=v;else\
    \ if(!f.same(r,v))ok=false;}\n        check(std::find(rep.begin(),rep.end(),-1)==rep.end());if(!ok)return\
    \ std::nullopt;\n        Matrix d(k,std::vector<std::int64_t>(k,-1));for(int i=0;i<k;++i)d[i][i]=0;\n\
    \        for(auto [u,v,w]:e){int a=zone[u],b=zone[v];if(d[a][b]<0||w<d[a][b])d[a][b]=d[b][a]=w;}\n\
    \        for(int t=0;t<k;++t)for(int i=0;i<k;++i)if(d[i][t]>=0)for(int j=0;j<k;++j)if(d[t][j]>=0){\n\
    \            U x=static_cast<U>(d[i][t])+static_cast<U>(d[t][j]);if(x<=static_cast<U>(std::numeric_limits<std::int64_t>::max())&&(d[i][j]<0||x<static_cast<U>(d[i][j])))d[i][j]=static_cast<std::int64_t>(x);}\n\
    \        return d;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
  requiredBy:
  - tests/sequence_transport/batch2_36.cpp
  - tests/sequence_transport/official2_36.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
layout: document
title: "\u6240\u5C5E\u96C6\u5408\u3054\u3068\u306E\u91CD\u307F0\u9023\u7D50\u6027\u5224\
  \u5B9A\u3068\u7E2E\u7D04\u30B0\u30E9\u30D5\u306E\u5168\u5BFE\u6700\u77ED\u8DEF"
---

## 問題

道路ごとの非負運賃と各駅の所属区域が与えられる。各区域内の全駅が無料で往来可能であるか調べ、可能なら全区域対の最少運賃表を求める。

## API

`ZeroFareInterchangeZoneMatrix::build(zone,k,roads)` は区域内無料連結に失敗すれば `nullopt`、成功時は $K\times K$ の `int64_t` 行列を返す。到達不能は `-1`。区域 ID は $[0,K)$、全区域を非空とする。`Road{u,v,fare}` は無向、運賃は `uint32_t`。

## 計算量

時間 $O((N+M)\alpha(N)+K^3)$、空間 $O(N+K^2)$。

## なぜ正しいか

無料辺だけの連結成分で、同一区域のすべての駅が同成分であることを確認する。判定に他区域を経由する無料路も含める。一旦これが成立すれば同一区域内でどの乗換駅へも無料で移れ、区域ごとに縮約しても全運賃が保存される。区域間辺の最小運賃を置き、経由区域を順次許した全対最短路を計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> z{0,1,0,2};
    using Road=ZeroFareInterchangeZoneMatrix::Road;
    std::vector<Road> e{{0,1,0},{1,2,0},{2,3,5}};
    auto d=ZeroFareInterchangeZoneMatrix::build(z,3,e);
    assert(d && (*d)[0][2]==5);
}
~~~
{% endraw %}
