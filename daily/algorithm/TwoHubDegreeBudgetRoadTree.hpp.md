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
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp\"\
    \n#include <optional>\n#line 7 \"daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp\"\
    \n\nnamespace eez::daily {\nstruct TwoHubDegreeBudgetRoadTree {\n    static std::optional<std::vector<int>>\
    \ solve(int n,std::span<const std::pair<int,int>> roads,int s,int t,int ds,int\
    \ dt){\n        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n&&s!=t&&ds>=0&&dt>=0);int\
    \ m=size(roads.size());\n        UnionFind d(n);std::vector<int> ans,sa(n,-1),ta(n,-1),either;int\
    \ direct=-1;\n        for(int i=0;i<m;++i){auto [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);\n\
    \            if(a!=s&&b!=s&&a!=t&&b!=t&&d.merge(a,b))ans.push_back(i);}\n    \
    \    for(int i=0;i<m;++i){auto [a,b]=roads[i];if(a==b)continue;if(b==s||b==t)std::swap(a,b);\n\
    \            if((a==s&&b==t)||(a==t&&b==s))direct=i;\n            else if(a==s)sa[d.leader(b)]=i;else\
    \ if(a==t)ta[d.leader(b)]=i;}\n        for(int i=0;i<n;++i)if(i!=s&&i!=t&&d.leader(i)==i){\n\
    \            if(sa[i]<0&&ta[i]<0)return {};\n            if(sa[i]>=0&&ta[i]>=0)either.push_back(i);\n\
    \            else if(sa[i]>=0){--ds;ans.push_back(sa[i]);}else{--dt;ans.push_back(ta[i]);}}\n\
    \        if(ds<=0||dt<=0)return {};\n        --ds;--dt;\n        if(either.empty()){if(direct<0)return\
    \ {};ans.push_back(direct);}\n        else{int x=either.back();either.pop_back();ans.push_back(sa[x]);ans.push_back(ta[x]);}\n\
    \        if(static_cast<long long>(either.size())>static_cast<long long>(ds)+dt)return\
    \ {};\n        for(int x:either){if(ds>0){--ds;ans.push_back(sa[x]);}else ans.push_back(ta[x]);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct TwoHubDegreeBudgetRoadTree\
    \ {\n    static std::optional<std::vector<int>> solve(int n,std::span<const std::pair<int,int>>\
    \ roads,int s,int t,int ds,int dt){\n        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n&&s!=t&&ds>=0&&dt>=0);int\
    \ m=size(roads.size());\n        UnionFind d(n);std::vector<int> ans,sa(n,-1),ta(n,-1),either;int\
    \ direct=-1;\n        for(int i=0;i<m;++i){auto [a,b]=roads[i];check(0<=a&&a<n&&0<=b&&b<n);\n\
    \            if(a!=s&&b!=s&&a!=t&&b!=t&&d.merge(a,b))ans.push_back(i);}\n    \
    \    for(int i=0;i<m;++i){auto [a,b]=roads[i];if(a==b)continue;if(b==s||b==t)std::swap(a,b);\n\
    \            if((a==s&&b==t)||(a==t&&b==s))direct=i;\n            else if(a==s)sa[d.leader(b)]=i;else\
    \ if(a==t)ta[d.leader(b)]=i;}\n        for(int i=0;i<n;++i)if(i!=s&&i!=t&&d.leader(i)==i){\n\
    \            if(sa[i]<0&&ta[i]<0)return {};\n            if(sa[i]>=0&&ta[i]>=0)either.push_back(i);\n\
    \            else if(sa[i]>=0){--ds;ans.push_back(sa[i]);}else{--dt;ans.push_back(ta[i]);}}\n\
    \        if(ds<=0||dt<=0)return {};\n        --ds;--dt;\n        if(either.empty()){if(direct<0)return\
    \ {};ans.push_back(direct);}\n        else{int x=either.back();either.pop_back();ans.push_back(sa[x]);ans.push_back(ta[x]);}\n\
    \        if(static_cast<long long>(either.size())>static_cast<long long>(ds)+dt)return\
    \ {};\n        for(int x:either){if(ds>0){--ds;ans.push_back(sa[x]);}else ans.push_back(ta[x]);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp
layout: document
title: "\u4E8C\u6307\u5B9A\u9802\u70B9\u306E\u6B21\u6570\u4E0A\u9650\u4ED8\u304D\u5168\
  \u57DF\u6728\u306E\u69CB\u6210"
---

## 問題

無向道路網と異なる二駅に次数上限が与えられる。全駅をつなぎ二駅の制限を満たす全域木を一つ求める。

## API

`TwoHubDegreeBudgetRoadTree::solve(n, edges, s, t, ds, dt)` は `optional<vector<int>>`。二駅は異なり、駅・道路は 0 始まり。自己辺は採用しない。不可能なら空の optional。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

二駅を除いた各成分内は全域木を取る。一方としか隣接しない成分は接続先が確定。両駅に隣接する成分があれば一つで二駅をつなぎ、残りを各予算の範囲で振り分ける。二駅を直接結ぶ代わりに両隣接成分を橋渡しに使うと必要な接続辺が一本減り、各駅の上限を悪化させない。そうした成分がなければ直結辺が必須。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{0,2}};
    auto r=TwoHubDegreeBudgetRoadTree::solve(3,e,0,2,1,1);
    assert(r && r->size()==2);
}
~~~
{% endraw %}
