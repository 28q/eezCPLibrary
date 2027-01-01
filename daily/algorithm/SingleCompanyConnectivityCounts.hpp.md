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
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCompanyConnectivityCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCompanyConnectivityCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCompanyConnectivityCounts.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\
    \n#include <cmath>\n#include <map>\n#line 8 \"daily/algorithm/SingleCompanyConnectivityCounts.hpp\"\
    \n\nnamespace eez::daily {\nstruct SingleCompanyConnectivityCounts {\n    using\
    \ Pair=std::pair<int,int>;struct Road{int a,b,company;};\n    static std::vector<int>\
    \ count(int n,std::span<const Road> roads,std::span<const Pair> query){\n    \
    \    using namespace transport_detail;check(n>=0);(void)size(roads.size());std::map<int,std::vector<Pair>>\
    \ groups;std::map<Pair,int> answers;\n        for(auto[u,v,c]:roads){check(0<=u&&u<n&&0<=v&&v<n);groups[c].emplace_back(u,v);}auto\
    \ key=[&](int u,int v){return Pair{std::min(u,v),std::max(u,v)};};\n        for(auto[u,v]:query){check(0<=u&&u<n&&0<=v&&v<n&&u!=v);answers.emplace(key(u,v),0);}\n\
    \        auto threshold=std::size_t(std::sqrt(double(roads.size())))+1;for(auto&[c,e]:groups){(void)c;std::vector<int>\
    \ vs;for(auto[u,v]:e){vs.push_back(u);vs.push_back(v);}\n            std::sort(vs.begin(),vs.end());vs.erase(std::unique(vs.begin(),vs.end()),vs.end());UnionFind\
    \ uf(size(vs.size()));\n            auto idx=[&](int u){auto it=std::lower_bound(vs.begin(),vs.end(),u);return\
    \ it!=vs.end()&&*it==u?int(it-vs.begin()):-1;};\n            for(auto[u,v]:e)uf.merge(idx(u),idx(v));\n\
    \            if(e.size()<=threshold){std::vector<std::vector<int>>members(vs.size());for(std::size_t\
    \ i=0;i<vs.size();++i)members[uf.leader(int(i))].push_back(vs[i]);\n         \
    \       for(auto&v:members)for(std::size_t i=0;i<v.size();++i)for(std::size_t\
    \ j=0;j<i;++j){auto it=answers.find({v[j],v[i]});if(it!=answers.end())++it->second;}}\n\
    \            else{for(auto&[p,a]:answers){int u=idx(p.first),v=idx(p.second);if(u>=0&&v>=0&&uf.same(u,v))++a;}}}\n\
    \        std::vector<int>r;for(auto[u,v]:query)r.push_back(answers.at(key(u,v)));\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCompanyConnectivityCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCompanyConnectivityCounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <cmath>\n#include <map>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct SingleCompanyConnectivityCounts {\n    using Pair=std::pair<int,int>;struct\
    \ Road{int a,b,company;};\n    static std::vector<int> count(int n,std::span<const\
    \ Road> roads,std::span<const Pair> query){\n        using namespace transport_detail;check(n>=0);(void)size(roads.size());std::map<int,std::vector<Pair>>\
    \ groups;std::map<Pair,int> answers;\n        for(auto[u,v,c]:roads){check(0<=u&&u<n&&0<=v&&v<n);groups[c].emplace_back(u,v);}auto\
    \ key=[&](int u,int v){return Pair{std::min(u,v),std::max(u,v)};};\n        for(auto[u,v]:query){check(0<=u&&u<n&&0<=v&&v<n&&u!=v);answers.emplace(key(u,v),0);}\n\
    \        auto threshold=std::size_t(std::sqrt(double(roads.size())))+1;for(auto&[c,e]:groups){(void)c;std::vector<int>\
    \ vs;for(auto[u,v]:e){vs.push_back(u);vs.push_back(v);}\n            std::sort(vs.begin(),vs.end());vs.erase(std::unique(vs.begin(),vs.end()),vs.end());UnionFind\
    \ uf(size(vs.size()));\n            auto idx=[&](int u){auto it=std::lower_bound(vs.begin(),vs.end(),u);return\
    \ it!=vs.end()&&*it==u?int(it-vs.begin()):-1;};\n            for(auto[u,v]:e)uf.merge(idx(u),idx(v));\n\
    \            if(e.size()<=threshold){std::vector<std::vector<int>>members(vs.size());for(std::size_t\
    \ i=0;i<vs.size();++i)members[uf.leader(int(i))].push_back(vs[i]);\n         \
    \       for(auto&v:members)for(std::size_t i=0;i<v.size();++i)for(std::size_t\
    \ j=0;j<i;++j){auto it=answers.find({v[j],v[i]});if(it!=answers.end())++it->second;}}\n\
    \            else{for(auto&[p,a]:answers){int u=idx(p.first),v=idx(p.second);if(u>=0&&v>=0&&uf.same(u,v))++a;}}}\n\
    \        std::vector<int>r;for(auto[u,v]:query)r.push_back(answers.at(key(u,v)));\n\
    \        return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleCompanyConnectivityCounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_34.cpp
  - tests/sequence_transport/official2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleCompanyConnectivityCounts.hpp
layout: document
title: "\u5358\u4E00\u8FBA\u8272\u306E\u307F\u3067\u5404\u9802\u70B9\u5BFE\u304C\u9023\
  \u7D50\u3068\u306A\u308B\u8272\u306E\u500B\u6570"
---

## 問題

各道路に会社の番号が付いた無向網と駅対のクエリが与えられる。各駅対について、一社の道路だけを使って到達できる会社の数を求める。

## API

`count(n, roads, queries)` の各 `Road{a,b,company}` の会社ラベルは任意の整数。クエリは相異なる二駅の組。重複照会や同じ会社の多重辺を許す。

## 計算量

道路数 $M$、照会数 $Q$ として時間 $O((M+Q)\sqrt M\log(M+Q))$（$M\ge2$、$M<2$ なら $O(Q\log Q+1)$）、空間 $O(M+Q)$。

## なぜ正しいか

会社ごとに専用の DSU を作る。道路数が少ない会社は成分内の駅対を列挙して、実際に照会された対だけを加点する。多い会社は逆に照会を一巡して同成分を判定する。境界を平方根に置くと小成分の対列挙と大会社の照会走査がともに抑えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleCompanyConnectivityCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SingleCompanyConnectivityCounts;std::vector<P::Road>e{{0,1,3},{1,2,3},{0,2,7}};std::vector<P::Pair>q{{0,2},{1,2}};
    auto r=P::count(3,e,q);assert(r[0]==2 && r[1]==1);
}
~~~
{% endraw %}
