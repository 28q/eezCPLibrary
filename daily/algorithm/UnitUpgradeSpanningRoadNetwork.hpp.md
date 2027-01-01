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
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\
    \n#include <bit>\n#include <numeric>\n#include <optional>\n#line 9 \"daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\"\
    \n\nnamespace eez::daily {\nstruct UnitUpgradeSpanningRoadNetwork {\n    struct\
    \ Road{int u,v;std::int32_t price;std::uint32_t unit;};struct Plan{std::int64_t\
    \ total;std::vector<int> edges;int discounted;std::uint32_t amount;};\n    static\
    \ std::optional<Plan> minimum(int n,std::span<const Road> e,std::uint32_t budget){\n\
    \        using namespace transport_detail;check(n>=1);int m=size(e.size());std::vector<int>\
    \ ids(m);std::iota(ids.begin(),ids.end(),0);\n        for(auto x:e)check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n&&x.u!=x.v&&x.unit!=0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b){return e[a].price!=e[b].price?e[a].price<e[b].price:a<b;});\n\
    \        UnionFind uf(n);std::vector<bool>used(m);std::vector<std::vector<std::pair<int,int>>>g(n);std::int64_t\
    \ base=0;\n        for(int i:ids)if(uf.merge(e[i].u,e[i].v)){base+=e[i].price;used[i]=true;g[e[i].u].emplace_back(e[i].v,i);g[e[i].v].emplace_back(e[i].u,i);}\n\
    \        if(uf.component_count()!=1)return {};\n        if(n==1)return Plan{0,{},-1,0};\n\
    \        int h=int(std::bit_width(unsigned(n)));std::vector<std::vector<int>>\
    \ up(h,std::vector<int>(n)),mx(h,std::vector<int>(n,-1));\n        std::vector<int>depth(n),q{0};for(std::size_t\
    \ j=0;j<q.size();++j){int u=q[j];for(auto[v,k]:g[u])if(v!=up[0][u]){up[0][v]=u;mx[0][v]=k;depth[v]=depth[u]+1;q.push_back(v);}}\n\
    \        auto maxe=[&](int a,int b){return b<0||(a>=0&&e[a].price>=e[b].price)?a:b;};\n\
    \        for(int j=1;j<h;++j)for(int v=0;v<n;++v){int u=up[j-1][v];up[j][v]=up[j-1][u];mx[j][v]=maxe(mx[j-1][v],mx[j-1][u]);}\n\
    \        auto maxpath=[&](int a,int b){int out=-1;if(depth[a]<depth[b])std::swap(a,b);int\
    \ diff=depth[a]-depth[b];\n            for(int j=0;diff;++j,diff>>=1)if(diff&1){out=maxe(out,mx[j][a]);a=up[j][a];}\n\
    \            if(a==b)return out;\n            for(int j=h;j-->0;)if(up[j][a]!=up[j][b]){out=maxe(out,maxe(mx[j][a],mx[j][b]));a=up[j][a];b=up[j][b];}\n\
    \            return maxe(out,maxe(mx[0][a],mx[0][b]));};\n        Plan ans{std::numeric_limits<std::int64_t>::max(),{},-1,0};int\
    \ remove=-1;\n        for(int i=0;i<m;++i){int x=used[i]?i:maxpath(e[i].u,e[i].v);auto\
    \ save=budget/e[i].unit;\n            auto cost=base+e[i].price-e[x].price-save;if(cost<ans.total){ans.total=cost;ans.discounted=i;ans.amount=save;remove=x;}}\n\
    \        used[remove]=false;used[ans.discounted]=true;for(int i=0;i<m;++i)if(used[i])ans.edges.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <bit>\n#include <numeric>\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct UnitUpgradeSpanningRoadNetwork {\n    struct\
    \ Road{int u,v;std::int32_t price;std::uint32_t unit;};struct Plan{std::int64_t\
    \ total;std::vector<int> edges;int discounted;std::uint32_t amount;};\n    static\
    \ std::optional<Plan> minimum(int n,std::span<const Road> e,std::uint32_t budget){\n\
    \        using namespace transport_detail;check(n>=1);int m=size(e.size());std::vector<int>\
    \ ids(m);std::iota(ids.begin(),ids.end(),0);\n        for(auto x:e)check(0<=x.u&&x.u<n&&0<=x.v&&x.v<n&&x.u!=x.v&&x.unit!=0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b){return e[a].price!=e[b].price?e[a].price<e[b].price:a<b;});\n\
    \        UnionFind uf(n);std::vector<bool>used(m);std::vector<std::vector<std::pair<int,int>>>g(n);std::int64_t\
    \ base=0;\n        for(int i:ids)if(uf.merge(e[i].u,e[i].v)){base+=e[i].price;used[i]=true;g[e[i].u].emplace_back(e[i].v,i);g[e[i].v].emplace_back(e[i].u,i);}\n\
    \        if(uf.component_count()!=1)return {};\n        if(n==1)return Plan{0,{},-1,0};\n\
    \        int h=int(std::bit_width(unsigned(n)));std::vector<std::vector<int>>\
    \ up(h,std::vector<int>(n)),mx(h,std::vector<int>(n,-1));\n        std::vector<int>depth(n),q{0};for(std::size_t\
    \ j=0;j<q.size();++j){int u=q[j];for(auto[v,k]:g[u])if(v!=up[0][u]){up[0][v]=u;mx[0][v]=k;depth[v]=depth[u]+1;q.push_back(v);}}\n\
    \        auto maxe=[&](int a,int b){return b<0||(a>=0&&e[a].price>=e[b].price)?a:b;};\n\
    \        for(int j=1;j<h;++j)for(int v=0;v<n;++v){int u=up[j-1][v];up[j][v]=up[j-1][u];mx[j][v]=maxe(mx[j-1][v],mx[j-1][u]);}\n\
    \        auto maxpath=[&](int a,int b){int out=-1;if(depth[a]<depth[b])std::swap(a,b);int\
    \ diff=depth[a]-depth[b];\n            for(int j=0;diff;++j,diff>>=1)if(diff&1){out=maxe(out,mx[j][a]);a=up[j][a];}\n\
    \            if(a==b)return out;\n            for(int j=h;j-->0;)if(up[j][a]!=up[j][b]){out=maxe(out,maxe(mx[j][a],mx[j][b]));a=up[j][a];b=up[j][b];}\n\
    \            return maxe(out,maxe(mx[0][a],mx[0][b]));};\n        Plan ans{std::numeric_limits<std::int64_t>::max(),{},-1,0};int\
    \ remove=-1;\n        for(int i=0;i<m;++i){int x=used[i]?i:maxpath(e[i].u,e[i].v);auto\
    \ save=budget/e[i].unit;\n            auto cost=base+e[i].price-e[x].price-save;if(cost<ans.total){ans.total=cost;ans.discounted=i;ans.amount=save;remove=x;}}\n\
    \        used[remove]=false;used[ans.discounted]=true;for(int i=0;i<m;++i)if(used[i])ans.edges.push_back(i);\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
  requiredBy:
  - tests/sequence_transport/batch2_35.cpp
  - tests/sequence_transport/official2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
layout: document
title: "\u4E88\u7B97\u3068\u8FBA\u5225\u6E1B\u984D\u5358\u4FA1\u306E\u3042\u308B\u6700\
  \u5C0F\u5168\u57DF\u6728\u306E\u8CBB\u7528\u6700\u5C0F\u5316"
---

## 問題

各候補道路の基本費と一単位値下げに必要な予算、全予算が与えられる。基本費は負まで下げられる。全駅を結ぶ木を選んだ後の最少総費用と値下げ対象を求める。

## API

`minimum(n, edges, budget)`。各 `Road{u,v,price,unit}` は符号付き 32 ビット基本費と正の 32 ビット削減単価。予算は非負 32 ビット。`Plan` は選んだ辺 ID と、値下げする辺 `discounted`・値下げ幅 `amount` を持つ。非連結なら `nullopt`。

## 計算量

時間 $O(M\log M+(N+M)\log N)$、空間 $O(M+N\log N)$。

## なぜ正しいか

木を固定すると単価が一番安い辺に予算を集中してよい。よって値下げ先 $e$ を全て試し、$e$ を必須とした最安木から削減額を引いて比較する。基本費の最小全域木で $e$ の両端間の最重辺を入れ替えると $e$ 必須の最安木になる。最大辺は二分持ち上げで照会できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=UnitUpgradeSpanningRoadNetwork;std::vector<P::Road>e{{0,1,4,10},{1,2,4,10},{0,2,7,1}};
    auto a=P::minimum(3,e,10);assert(a && a->total==1 && a->discounted==2);
}
~~~
{% endraw %}
