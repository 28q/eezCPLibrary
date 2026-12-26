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
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedPortalNetworkUpgrades.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedPortalNetworkUpgrades.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedPortalNetworkUpgrades.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/PairedPortalNetworkUpgrades.hpp\"\
    \n#include <array>\n#include <numeric>\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct FourPortalStation{std::array<int,4>portal;std::uint32_t price;};\n\
    struct PortalUpgradePlan{std::uint64_t cost;std::vector<int>stations;};\ninline\
    \ std::optional<PortalUpgradePlan> paired_portal_network_upgrades(const std::vector<FourPortalStation>&stations){\n\
    \    using namespace transport_detail;int n=size(stations.size());if(n>std::numeric_limits<int>::max()/2)throw\
    \ std::length_error(\"portal count\");int m=2*n;\n    std::vector<int>count(m);UnionFind\
    \ uf(m);for(auto st:stations){auto p=st.portal;for(int i=0;i<4;++i){\n       \
    \     check(p[i]>=0&&p[i]<m&&count[p[i]]<2);for(int j=0;j<i;++j)check(p[i]!=p[j]);++count[p[i]];}\n\
    \        uf.merge(p[0],p[1]);uf.merge(p[2],p[3]);}\n    for(int x:count)check(x==2);\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){\n        return stations[i].price!=stations[j].price?stations[i].price<stations[j].price:i<j;});\n\
    \    PortalUpgradePlan r{0,{}};for(int i:order){auto st=stations[i];if(uf.merge(st.portal[0],st.portal[2])){r.cost+=st.price;r.stations.push_back(i);}}\n\
    \    if(n&&uf.component_count()!=1)return std::nullopt;\n    return r;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedPortalNetworkUpgrades.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedPortalNetworkUpgrades.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <array>\n#include <numeric>\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct FourPortalStation{std::array<int,4>portal;std::uint32_t price;};\n\
    struct PortalUpgradePlan{std::uint64_t cost;std::vector<int>stations;};\ninline\
    \ std::optional<PortalUpgradePlan> paired_portal_network_upgrades(const std::vector<FourPortalStation>&stations){\n\
    \    using namespace transport_detail;int n=size(stations.size());if(n>std::numeric_limits<int>::max()/2)throw\
    \ std::length_error(\"portal count\");int m=2*n;\n    std::vector<int>count(m);UnionFind\
    \ uf(m);for(auto st:stations){auto p=st.portal;for(int i=0;i<4;++i){\n       \
    \     check(p[i]>=0&&p[i]<m&&count[p[i]]<2);for(int j=0;j<i;++j)check(p[i]!=p[j]);++count[p[i]];}\n\
    \        uf.merge(p[0],p[1]);uf.merge(p[2],p[3]);}\n    for(int x:count)check(x==2);\n\
    \    std::vector<int>order(n);std::iota(order.begin(),order.end(),0);std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){\n        return stations[i].price!=stations[j].price?stations[i].price<stations[j].price:i<j;});\n\
    \    PortalUpgradePlan r{0,{}};for(int i:order){auto st=stations[i];if(uf.merge(st.portal[0],st.portal[2])){r.cost+=st.price;r.stations.push_back(i);}}\n\
    \    if(n&&uf.component_count()!=1)return std::nullopt;\n    return r;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/PairedPortalNetworkUpgrades.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedPortalNetworkUpgrades.hpp
layout: document
title: "\u901A\u8DEF\u306E\u30DA\u30A2\u30EA\u30F3\u30B0\u5909\u66F4\u3067\u5168\u30DD\
  \u30FC\u30BF\u30EB\u3092\u5F80\u6765\u53EF\u80FD\u306B\u3059\u308B\u6700\u5C0F\u8CBB\
  \u7528"
---

## 問題

各駅で四ポータルを二対につなぐネットワークに対し、一部の駅で有料の再ペアリングを行い全域を巡回可能にする。

## API

`paired_portal_network_upgrades(stations)`。`FourPortalStation{array<int,4> portal, uint32_t price}`。$N$ 駅で $2N$ 個のポータルを 0 から採番し、各ポータルは異なる二駅に一回ずつ現れる。配列の位置 `(0,1)` と `(2,3)` が対。戻り値の駅では位置 1 と 2 を入れ替える。全体を一周できなければ `nullopt`。

## 計算量

$N$ 駅に対し時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各ポータルを頂点とし、その両端駅で対になる別ポータルへつなぐと全頂点の次数は 2 で、初期状態は閉路の集まりになる。一駅の二対が異なる閉路に属するとき交差接続に変更すると二閉路を一閉路にできる。支払う駅の集合は初期閉路をつなぐ必要があり、逆に初期閉路上の全域木の各辺を順に切り替えれば必ず未結合の二閉路を統合できる。ゆえに費用順の Kruskal 法で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairedPortalNetworkUpgrades.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<FourPortalStation> s{{{0,1,2,3},5},{{0,1,2,3},4}};
    auto r=paired_portal_network_upgrades(s);
    assert(r && r->cost==4 && r->stations==std::vector<int>({1}));
}
~~~
{% endraw %}
