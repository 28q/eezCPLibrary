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
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalTeamMergeWinCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalTeamMergeWinCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalTeamMergeWinCounts.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/ProportionalTeamMergeWinCounts.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> proportional_team_merge_win_counts(int\
    \ n,const std::vector<std::pair<int,int>>& matches){\n    using namespace transport_detail;constexpr\
    \ U mod=998244353;check(n>=0 && U(n)<mod);UnionFind uf(n);std::vector<U> inv(static_cast<std::size_t>(n)+1);if(n)inv[1]=1;for(int\
    \ j=2;j<=n;++j)inv[j]=(mod-mod/U(j))*inv[mod%j]%mod;\n    std::vector<int> node(n),weight(n,1),parent(n,-1);std::iota(node.begin(),node.end(),0);std::vector<U>\
    \ value(n);\n    for(auto[a,b]:matches){check(a>=0 && a<n && b>=0 && b<n);int\
    \ x=uf.leader(a),y=uf.leader(b);check(x!=y);int left=node[x],right=node[y],size_new=weight[left]+weight[right],z=size(weight.size());\n\
    \        parent[left]=parent[right]=z;value[left]=U(weight[left])*inv[size_new]%mod;value[right]=U(weight[right])*inv[size_new]%mod;\n\
    \        uf.merge(x,y);node[uf.leader(x)]=z;parent.push_back(-1);weight.push_back(size_new);value.push_back(0);}\n\
    \    for(std::size_t i=value.size();i-->0;)if(parent[i]>=0)value[i]=(value[i]+value[parent[i]])%mod;\n\
    \    return std::vector<std::uint32_t>(value.begin(),value.begin()+n);\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalTeamMergeWinCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalTeamMergeWinCounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ proportional_team_merge_win_counts(int n,const std::vector<std::pair<int,int>>&\
    \ matches){\n    using namespace transport_detail;constexpr U mod=998244353;check(n>=0\
    \ && U(n)<mod);UnionFind uf(n);std::vector<U> inv(static_cast<std::size_t>(n)+1);if(n)inv[1]=1;for(int\
    \ j=2;j<=n;++j)inv[j]=(mod-mod/U(j))*inv[mod%j]%mod;\n    std::vector<int> node(n),weight(n,1),parent(n,-1);std::iota(node.begin(),node.end(),0);std::vector<U>\
    \ value(n);\n    for(auto[a,b]:matches){check(a>=0 && a<n && b>=0 && b<n);int\
    \ x=uf.leader(a),y=uf.leader(b);check(x!=y);int left=node[x],right=node[y],size_new=weight[left]+weight[right],z=size(weight.size());\n\
    \        parent[left]=parent[right]=z;value[left]=U(weight[left])*inv[size_new]%mod;value[right]=U(weight[right])*inv[size_new]%mod;\n\
    \        uf.merge(x,y);node[uf.leader(x)]=z;parent.push_back(-1);weight.push_back(size_new);value.push_back(0);}\n\
    \    for(std::size_t i=value.size();i-->0;)if(parent[i]>=0)value[i]=(value[i]+value[parent[i]])%mod;\n\
    \    return std::vector<std::uint32_t>(value.begin(),value.begin()+n);\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/ProportionalTeamMergeWinCounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProportionalTeamMergeWinCounts.hpp
layout: document
title: "\u30B5\u30A4\u30BA\u6BD4\u4F8B\u306E\u52DD\u7387\u306E\u6210\u5206\u4F75\u5408\
  \u306B\u304A\u3051\u308B\u5404\u8981\u7D20\u306E\u671F\u5F85\u52DD\u6570"
---

## 問題

選手を各一人のチームに分ける。指定した二選手のチームが人数比例の確率で勝ち、その後必ず合併する。全試合後の各選手の期待勝利数を求める。

## API

`proportional_team_merge_win_counts(n,matches)`。対戦駅対に現在所属するチームは異なること。すべて合併し切らない日程でもよい。$0\le N<998244353$。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

各試合の勝ち分は所属選手全員に、チーム人数を合計人数で割った値だけ加算される。新しい合併節点から左右の旧チームへこの重みを付ける。最後に合併木を根から葉へたどると、各選手に該当する全試合の期待値を一度で足せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ProportionalTeamMergeWinCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=proportional_team_merge_win_counts(2,{{0,1}});
    assert(a[0]==499122177 && a[1]==a[0]);
}
~~~
{% endraw %}
