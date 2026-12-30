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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNetworkRelabelingEdits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNetworkRelabelingEdits.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNetworkRelabelingEdits.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WeightedNetworkRelabelingEdits.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\nstruct WeightedNetworkRelabelingEdits\
    \ {\n    struct Result{std::uint64_t cost;std::vector<int> mapping;std::vector<std::pair<int,int>>\
    \ edits;};\n    static Result solve(const std::vector<std::vector<int>>& target,const\
    \ std::vector<std::vector<int>>& editable,\n                        const std::vector<std::vector<std::uint32_t>>&\
    \ cost){\n        using transport_detail::check;int n=transport_detail::size(target.size());check(n<=10&&editable.size()==target.size()&&cost.size()==target.size());\n\
    \        for(int i=0;i<n;++i){check(target[i].size()==target.size()&&editable[i].size()==target.size()&&cost[i].size()==target.size());\n\
    \            transport_detail::bits(target[i]);transport_detail::bits(editable[i]);check(target[i][i]==0&&editable[i][i]==0);}\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<i;++j)check(target[i][j]==target[j][i]&&editable[i][j]==editable[j][i]&&cost[i][j]==cost[j][i]);\n\
    \        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);Result best{std::numeric_limits<std::uint64_t>::max(),{},{}};\n\
    \        do{std::uint64_t sum=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[a[i]][a[j]])sum+=cost[a[i]][a[j]];\n\
    \            if(sum<best.cost){best.cost=sum;best.mapping=a;}}while(std::next_permutation(a.begin(),a.end()));\n\
    \        auto& p=best.mapping;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[p[i]][p[j]])best.edits.emplace_back(p[i],p[j]);\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNetworkRelabelingEdits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNetworkRelabelingEdits.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <numeric>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct WeightedNetworkRelabelingEdits {\n    struct\
    \ Result{std::uint64_t cost;std::vector<int> mapping;std::vector<std::pair<int,int>>\
    \ edits;};\n    static Result solve(const std::vector<std::vector<int>>& target,const\
    \ std::vector<std::vector<int>>& editable,\n                        const std::vector<std::vector<std::uint32_t>>&\
    \ cost){\n        using transport_detail::check;int n=transport_detail::size(target.size());check(n<=10&&editable.size()==target.size()&&cost.size()==target.size());\n\
    \        for(int i=0;i<n;++i){check(target[i].size()==target.size()&&editable[i].size()==target.size()&&cost[i].size()==target.size());\n\
    \            transport_detail::bits(target[i]);transport_detail::bits(editable[i]);check(target[i][i]==0&&editable[i][i]==0);}\n\
    \        for(int i=0;i<n;++i)for(int j=0;j<i;++j)check(target[i][j]==target[j][i]&&editable[i][j]==editable[j][i]&&cost[i][j]==cost[j][i]);\n\
    \        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);Result best{std::numeric_limits<std::uint64_t>::max(),{},{}};\n\
    \        do{std::uint64_t sum=0;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[a[i]][a[j]])sum+=cost[a[i]][a[j]];\n\
    \            if(sum<best.cost){best.cost=sum;best.mapping=a;}}while(std::next_permutation(a.begin(),a.end()));\n\
    \        auto& p=best.mapping;for(int i=0;i<n;++i)for(int j=0;j<i;++j)if(target[i][j]!=editable[p[i]][p[j]])best.edits.emplace_back(p[i],p[j]);\n\
    \        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WeightedNetworkRelabelingEdits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedNetworkRelabelingEdits.hpp
layout: document
title: "\u9802\u70B9\u306E\u7F6E\u63DB\u3068\u91CD\u307F\u4ED8\u304D\u8FBA\u7DE8\u96C6\
  \u306B\u3088\u308B\u30B0\u30E9\u30D5\u4E00\u81F4\u306E\u6700\u5C0F\u8CBB\u7528"
---

## 問題

二つの単純無向網を与える。第二の網の頂点対別の価格を払って辺の有無を変え、番号を付け直して第一の網に一致させる最少費用を求める。

## API

`solve(target, editable, cost)`。3 枚の対称な正方表を指定（0/1 隣接、費用は非負）。`mapping[i]` は target の駅 i に対応する editable の駅。$N\le 10$。

## 計算量

時間 $O(N!N^2)$、空間 $O(N^2)$（出力を含む）。

## なぜ正しいか

対応を固定すると、隣接が異なる頂点対だけを一度ずつ反転するのが最適。全単射のうち最も安いものを選び、不一致対をもう一度列挙して証拠を返す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedNetworkRelabelingEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=WeightedNetworkRelabelingEdits;
    auto r=W::solve({{0,1},{1,0}},{{0,0},{0,0}},{{0,7},{7,0}});
    assert(r.cost==7 && r.edits.size()==1);
}
~~~
{% endraw %}
