---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_forest_domination.cpp
    title: tests/daily_weighted_forest_domination.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/WeightedForestDomination.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/WeightedForestDomination.hpp
  bundledCode: "#line 2 \"daily/tree/WeightedForestDomination.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/WeightedForestDomination.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class DominationSite { Free,\
    \ Required, Forbidden };\nstruct ForestDominationVertex {\n    std::int64_t cost;\n\
    \    bool must_be_covered=true;\n    DominationSite site=DominationSite::Free;\n\
    };\nstruct WeightedForestDomination { std::int64_t cost; std::vector<int> selected;\
    \ };\n\ninline std::optional<WeightedForestDomination> minimum_weight_forest_domination(\n\
    \    std::span<const ForestDominationVertex> vertices,std::span<const std::pair<int,int>>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Cost=std::optional<I>;\n\
    \    if(vertices.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n  \
    \      throw std::length_error(\"weighted forest domination size\");\n    const\
    \ int n=static_cast<int>(vertices.size());\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    I magnitude=0;\n    for(const auto& x:vertices) {\n        if(x.cost< -max)\
    \ throw std::overflow_error(\"domination absolute cost\");\n        const I a=x.cost<0?-x.cost:x.cost;\n\
    \        if(a>max-magnitude) throw std::overflow_error(\"domination absolute sum\"\
    );\n        magnitude+=a;\n        if(x.site!=DominationSite::Free && x.site!=DominationSite::Required\
    \ && x.site!=DominationSite::Forbidden)\n            throw std::invalid_argument(\"\
    unknown domination site rule\");\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ g(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"domination edge\
    \ vertex\");\n        g[u].emplace_back(v,id);g[v].emplace_back(u,id);\n    }\n\
    \    std::vector<std::vector<int>> children(n);\n    std::vector<int> order,roots;\n\
    \    std::vector<bool> seen(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    for(int s=0;s<n;++s) if(!seen[s]) {\n        const Id start=order.size();\n\
    \        roots.push_back(s);order.push_back(s);seen[s]=true;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto [v,e]:g[u]) if(e!=incoming[u])\
    \ {\n                if(seen[v]) throw std::invalid_argument(\"domination requires\
    \ forest edges\");\n                seen[v]=true;incoming[v]=e;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n\n    enum { Picked,Covered,Pending };\n   \
    \ using State=std::array<Cost,3>;\n    std::vector<State> dp(n);\n    std::vector<int>\
    \ covered_flag(n);\n    struct Choice {int old_flag,child_state;};\n    std::vector<std::array<Choice,2>>\
    \ decisions(n);\n    auto best=[](const auto& costs,int limit) {\n        int\
    \ k=-1;\n        for(int j=0;j<limit;++j) if(costs[j] && (k<0 || *costs[j]<*costs[k]))\
    \ k=j;\n        return k;\n    };\n    auto add=[](Cost a,Cost b)->Cost {if(a\
    \ && b) return *a+*b;return std::nullopt;};\n    for(auto it=order.rbegin();it!=order.rend();++it)\
    \ {\n        const int u=*it;\n        Cost picked=vertices[u].cost;\n       \
    \ std::array<Cost,2> no_pick{I{0},std::nullopt};\n        for(int v:children[u])\
    \ {\n            const State& d=dp[v];\n            const int j=best(d,3);\n \
    \           picked=add(picked,j<0?Cost{}:d[j]);\n            std::array<Cost,2>\
    \ next;\n            for(int flag=0;flag<2;++flag) if(no_pick[flag])\n       \
    \         for(int st=0;st<2;++st) if(d[st]) {\n                    const int updated=flag\
    \ || st==Picked;\n                    const I val=*no_pick[flag]+*d[st];\n   \
    \                 if(!next[updated] || val<*next[updated]) {\n               \
    \         next[updated]=val;\n                        decisions[v][updated]={flag,st};\n\
    \                    }\n                }\n            no_pick=next;\n       \
    \ }\n        if(vertices[u].site!=DominationSite::Forbidden) dp[u][Picked]=picked;\n\
    \        if(vertices[u].site!=DominationSite::Required) {\n            const int\
    \ c=vertices[u].must_be_covered?1:best(no_pick,2);\n            if(c>=0) { dp[u][Covered]=no_pick[c];covered_flag[u]=c;\
    \ }\n            if(vertices[u].must_be_covered) dp[u][Pending]=no_pick[0];\n\
    \        }\n    }\n    WeightedForestDomination ans{0,{}};\n    std::vector<int>\
    \ state(n);\n    for(int s:roots) {\n        const int q=best(dp[s],2);\n    \
    \    if(q<0) return std::nullopt;\n        state[s]=q;ans.cost+=*dp[s][q];\n \
    \   }\n    for(int u:order) {\n        if(state[u]==Picked) {\n            for(int\
    \ v:children[u]) state[v]=best(dp[v],3);\n        } else {\n            int flag=state[u]==Pending?0:covered_flag[u];\n\
    \            for(auto it=children[u].rbegin();it!=children[u].rend();++it) {\n\
    \                auto [old,st]=decisions[*it][flag];\n                state[*it]=st;flag=old;\n\
    \            }\n        }\n    }\n    for(int u=0;u<n;++u) if(state[u]==Picked)\
    \ ans.selected.push_back(u);\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/WeightedForestDomination.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/WeightedForestDomination.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nenum class DominationSite { Free,\
    \ Required, Forbidden };\nstruct ForestDominationVertex {\n    std::int64_t cost;\n\
    \    bool must_be_covered=true;\n    DominationSite site=DominationSite::Free;\n\
    };\nstruct WeightedForestDomination { std::int64_t cost; std::vector<int> selected;\
    \ };\n\ninline std::optional<WeightedForestDomination> minimum_weight_forest_domination(\n\
    \    std::span<const ForestDominationVertex> vertices,std::span<const std::pair<int,int>>\
    \ edges) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Cost=std::optional<I>;\n\
    \    if(vertices.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n  \
    \      throw std::length_error(\"weighted forest domination size\");\n    const\
    \ int n=static_cast<int>(vertices.size());\n    constexpr I max=std::numeric_limits<I>::max();\n\
    \    I magnitude=0;\n    for(const auto& x:vertices) {\n        if(x.cost< -max)\
    \ throw std::overflow_error(\"domination absolute cost\");\n        const I a=x.cost<0?-x.cost:x.cost;\n\
    \        if(a>max-magnitude) throw std::overflow_error(\"domination absolute sum\"\
    );\n        magnitude+=a;\n        if(x.site!=DominationSite::Free && x.site!=DominationSite::Required\
    \ && x.site!=DominationSite::Forbidden)\n            throw std::invalid_argument(\"\
    unknown domination site rule\");\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ g(n);\n    for(Id id=0;id<edges.size();++id) {\n        const auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"domination edge\
    \ vertex\");\n        g[u].emplace_back(v,id);g[v].emplace_back(u,id);\n    }\n\
    \    std::vector<std::vector<int>> children(n);\n    std::vector<int> order,roots;\n\
    \    std::vector<bool> seen(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    for(int s=0;s<n;++s) if(!seen[s]) {\n        const Id start=order.size();\n\
    \        roots.push_back(s);order.push_back(s);seen[s]=true;\n        for(Id i=start;i<order.size();++i)\
    \ {\n            const int u=order[i];\n            for(auto [v,e]:g[u]) if(e!=incoming[u])\
    \ {\n                if(seen[v]) throw std::invalid_argument(\"domination requires\
    \ forest edges\");\n                seen[v]=true;incoming[v]=e;children[u].push_back(v);order.push_back(v);\n\
    \            }\n        }\n    }\n\n    enum { Picked,Covered,Pending };\n   \
    \ using State=std::array<Cost,3>;\n    std::vector<State> dp(n);\n    std::vector<int>\
    \ covered_flag(n);\n    struct Choice {int old_flag,child_state;};\n    std::vector<std::array<Choice,2>>\
    \ decisions(n);\n    auto best=[](const auto& costs,int limit) {\n        int\
    \ k=-1;\n        for(int j=0;j<limit;++j) if(costs[j] && (k<0 || *costs[j]<*costs[k]))\
    \ k=j;\n        return k;\n    };\n    auto add=[](Cost a,Cost b)->Cost {if(a\
    \ && b) return *a+*b;return std::nullopt;};\n    for(auto it=order.rbegin();it!=order.rend();++it)\
    \ {\n        const int u=*it;\n        Cost picked=vertices[u].cost;\n       \
    \ std::array<Cost,2> no_pick{I{0},std::nullopt};\n        for(int v:children[u])\
    \ {\n            const State& d=dp[v];\n            const int j=best(d,3);\n \
    \           picked=add(picked,j<0?Cost{}:d[j]);\n            std::array<Cost,2>\
    \ next;\n            for(int flag=0;flag<2;++flag) if(no_pick[flag])\n       \
    \         for(int st=0;st<2;++st) if(d[st]) {\n                    const int updated=flag\
    \ || st==Picked;\n                    const I val=*no_pick[flag]+*d[st];\n   \
    \                 if(!next[updated] || val<*next[updated]) {\n               \
    \         next[updated]=val;\n                        decisions[v][updated]={flag,st};\n\
    \                    }\n                }\n            no_pick=next;\n       \
    \ }\n        if(vertices[u].site!=DominationSite::Forbidden) dp[u][Picked]=picked;\n\
    \        if(vertices[u].site!=DominationSite::Required) {\n            const int\
    \ c=vertices[u].must_be_covered?1:best(no_pick,2);\n            if(c>=0) { dp[u][Covered]=no_pick[c];covered_flag[u]=c;\
    \ }\n            if(vertices[u].must_be_covered) dp[u][Pending]=no_pick[0];\n\
    \        }\n    }\n    WeightedForestDomination ans{0,{}};\n    std::vector<int>\
    \ state(n);\n    for(int s:roots) {\n        const int q=best(dp[s],2);\n    \
    \    if(q<0) return std::nullopt;\n        state[s]=q;ans.cost+=*dp[s][q];\n \
    \   }\n    for(int u:order) {\n        if(state[u]==Picked) {\n            for(int\
    \ v:children[u]) state[v]=best(dp[v],3);\n        } else {\n            int flag=state[u]==Pending?0:covered_flag[u];\n\
    \            for(auto it=children[u].rbegin();it!=children[u].rend();++it) {\n\
    \                auto [old,st]=decisions[*it][flag];\n                state[*it]=st;flag=old;\n\
    \            }\n        }\n    }\n    for(int u=0;u<n;++u) if(state[u]==Picked)\
    \ ans.selected.push_back(u);\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/WeightedForestDomination.hpp
  requiredBy:
  - tests/daily_weighted_forest_domination.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/WeightedForestDomination.hpp
layout: document
title: "\u68EE\u306E\u8CBB\u7528\u4ED8\u304D\u652F\u914D\u9802\u70B9\u96C6\u5408 (WeightedForestDomination)"
---

各頂点の選択費用と、被覆が必要な頂点、選択を強制・禁止する頂点が与えられる。指定頂点が選択済みかその隣にあるようにし、総費用を最小化する。

## 問題例

拠点の設置費用と設置可否が異なる木状の道路網で、各指定集落の場所か隣に拠点を置く最小費用を求める。

## API

- `minimum_weight_forest_domination(vertices,edges)`: 頂点列と無向森の辺を受け取る。
- `ForestDominationVertex{cost,must_be_covered,site}`。被覆要否の既定は真、設置ルールの既定は `DominationSite::Free`。
- `site` は `Required`（必ず選ぶ）、`Forbidden`（選べない）も指定可能。選べない頂点も隣の頂点から被覆できる。must_be_covered=false でも選択可能で、Required なら選択必須。被覆義務だけを外す指定で、設置可否は site で決める。
- `WeightedForestDomination{cost,selected}`: 最小費用と選んだ頂点 ID の昇順列。正しい森と指定で実現できない場合は `nullopt`。空の森は費用 0・空集合。森でない入力や未知の設置ルールは std::invalid_argument。
- 負の費用も許す。被覆に不要な頂点でも、選ぶと最適費用が下がることがある。費用の絶対値の総和が `int64_t` に収まること。設置を禁止した頂点もこの合計の対象で、超える場合は `std::overflow_error`。被覆距離は辺数 0 または 1。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N,M$ は頂点数・辺数です。森の根や頂点の番号付けは任意です。 C++20、AVX2 不要です。

根を選ぶ状態、根の条件を部分木の中で満たす状態、根の被覆を親に委ねる状態を比較する。対応する子の状態から選んだ頂点を復元する。

```cpp
#include "daily/tree/WeightedForestDomination.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ForestDominationVertex> vertices{ {4}, {1}, {3} };
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const auto result = minimum_weight_forest_domination(vertices, edges);
    assert(result && result->cost == 1 && result->selected == std::vector<int>{1});
}
```
