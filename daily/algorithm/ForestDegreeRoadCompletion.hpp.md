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
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForestDegreeRoadCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestDegreeRoadCompletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForestDegreeRoadCompletion.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\
    \n#include <optional>\n#line 7 \"daily/algorithm/ForestDegreeRoadCompletion.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ complete_road_forest(std::span<const int> degree,std::span<const std::pair<int,int>>\
    \ roads){\n    using namespace transport_detail;int n=size(degree.size());check(n>0);\n\
    \    std::vector<int>d(degree.begin(),degree.end());std::int64_t sum=0;\n    for(int\
    \ x:d){check(x>=0);sum+=x;}\n    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);\n\
    \    if(sum!=2LL*(n-1)||roads.size()>std::size_t(n-1))return {};\n    UnionFind\
    \ uf(n);for(auto [u,v]:roads){if(!uf.merge(u,v)||--d[u]<0||--d[v]<0)return {};}\n\
    \    std::vector<std::pair<int,int>> ans;if(uf.component_count()==1)return ans;\n\
    \    std::vector<std::vector<int>>stubs(n);for(int v=0;v<n;++v)stubs[uf.leader(v)].insert(stubs[uf.leader(v)].end(),d[v],v);\n\
    \    std::vector<int> one,many;for(int i=0;i<n;++i)if(uf.leader(i)==i){\n    \
    \    if(stubs[i].empty())return {};\n        (stubs[i].size()==1?one:many).push_back(i);}\n\
    \    auto take=[&](int i){int v=stubs[i].back();stubs[i].pop_back();return v;};\n\
    \    while(!many.empty()){int u=one.back(),v=many.back();one.pop_back();ans.emplace_back(take(u),take(v));\n\
    \        if(stubs[v].size()==1){many.pop_back();one.push_back(v);}}\n    ans.emplace_back(take(one[0]),take(one[1]));return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForestDegreeRoadCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForestDegreeRoadCompletion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<std::pair<int,int>>>\
    \ complete_road_forest(std::span<const int> degree,std::span<const std::pair<int,int>>\
    \ roads){\n    using namespace transport_detail;int n=size(degree.size());check(n>0);\n\
    \    std::vector<int>d(degree.begin(),degree.end());std::int64_t sum=0;\n    for(int\
    \ x:d){check(x>=0);sum+=x;}\n    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);\n\
    \    if(sum!=2LL*(n-1)||roads.size()>std::size_t(n-1))return {};\n    UnionFind\
    \ uf(n);for(auto [u,v]:roads){if(!uf.merge(u,v)||--d[u]<0||--d[v]<0)return {};}\n\
    \    std::vector<std::pair<int,int>> ans;if(uf.component_count()==1)return ans;\n\
    \    std::vector<std::vector<int>>stubs(n);for(int v=0;v<n;++v)stubs[uf.leader(v)].insert(stubs[uf.leader(v)].end(),d[v],v);\n\
    \    std::vector<int> one,many;for(int i=0;i<n;++i)if(uf.leader(i)==i){\n    \
    \    if(stubs[i].empty())return {};\n        (stubs[i].size()==1?one:many).push_back(i);}\n\
    \    auto take=[&](int i){int v=stubs[i].back();stubs[i].pop_back();return v;};\n\
    \    while(!many.empty()){int u=one.back(),v=many.back();one.pop_back();ans.emplace_back(take(u),take(v));\n\
    \        if(stubs[v].size()==1){many.pop_back();one.push_back(v);}}\n    ans.emplace_back(take(one[0]),take(one[1]));return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/ForestDegreeRoadCompletion.hpp
  requiredBy:
  - tests/sequence_transport/official2_03.cpp
  - tests/sequence_transport/batch2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForestDegreeRoadCompletion.hpp
layout: document
title: "\u65E2\u8A2D\u9053\u8DEF\u3092\u7DAD\u6301\u3057\u3066\u6307\u5B9A\u6B21\u6570\
  \u306E\u9053\u8DEF\u6728\u3092\u5B8C\u6210\u3059\u308B"
---

## 問題

既設辺を残し、各街の目標次数を満たして全体を一つの木にする追加辺列。

## API

`complete_road_forest(degree,roads)`。次数は非負、頂点は 0 始まり。`nullopt` は不可能、空の辺列は既に完成を表す。1 頂点なら次数は 0。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

固定辺が森であることを調べ、各頂点の残り次数を対応する成分の端点リストに集める。成分が $C>1$ 個のとき、各リストは非空で全長は $2(C-1)$ でなければならない。長さ 1 の成分を長さ 2 以上の成分に接続して取り除くと同じ条件が保たれる。最後の二成分を結べばすべての端点をちょうど消費する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForestDegreeRoadCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>d{1,2,1};std::vector<std::pair<int,int>> e{{0,1}};
    auto x=complete_road_forest(d,e);assert(x && x->size()==1);
}
~~~
{% endraw %}
