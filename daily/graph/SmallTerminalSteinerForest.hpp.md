---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_small_terminal_steiner_forest.cpp
    title: tests/daily_small_terminal_steiner_forest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/small-terminal-steiner-forest-tree-projection.test.cpp
    title: verify/verify-yosupo-graph/small-terminal-steiner-forest-tree-projection.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalSteinerForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalSteinerForest.hpp
  bundledCode: "#line 2 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalSteinerForest.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/SmallTerminalSteinerForest.hpp\"\
    \n#include <bit>\n#line 7 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n#include\
    \ <functional>\n#line 9 \"daily/graph/SmallTerminalSteinerForest.hpp\"\n#include\
    \ <optional>\n#include <queue>\n#include <span>\n#line 15 \"daily/graph/SmallTerminalSteinerForest.hpp\"\
    \n\nnamespace eez::daily {\nstruct SteinerForestEdge { int u,v; std::uint64_t\
    \ weight; };\nstruct SmallTerminalSteinerForest { std::uint64_t weight; std::vector<std::size_t>\
    \ edges; };\n\ninline std::optional<SmallTerminalSteinerForest> minimum_small_terminal_steiner_forest(\n\
    \    int n,std::span<const SteinerForestEdge> edges,std::span<const std::pair<int,int>>\
    \ demands,\n    std::size_t max_states=2000000) {\n    using Id=std::size_t;\n\
    \    using U=std::uint64_t;\n    using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative Steiner forest size\");\n    auto check=[&](int\
    \ v) {if(v<0 || v>=n) throw std::out_of_range(\"Steiner forest vertex\");};\n\
    \    std::vector<std::vector<Id>> adj(n);\n    U total=0;\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        const auto [a,b,w]=edges[i];check(a);check(b);\n        if(w>limit-total)\
    \ throw std::overflow_error(\"Steiner forest edge weight sum\");\n        total+=w;\n\
    \        if(a!=b) {adj[a].push_back(i);adj[b].push_back(i);}\n    }\n    UnionFind\
    \ groups(n);\n    std::vector<bool> required(n);\n    for(auto [a,b]:demands)\
    \ {\n        check(a);check(b);\n        if(a!=b) {required[a]=required[b]=true;groups.merge(a,b);}\n\
    \    }\n    std::vector<int> terminals;\n    std::vector<Mask> by_group(n);\n\
    \    for(int v=0;v<n;++v) if(required[v]) {\n        if(terminals.size()==16)\
    \ throw std::length_error(\"at most 16 distinct Steiner terminals\");\n      \
    \  by_group[groups.leader(v)]|=Mask{1}<<terminals.size();\n        terminals.push_back(v);\n\
    \    }\n    if(terminals.empty()) return SmallTerminalSteinerForest{0,{}};\n \
    \   const Mask masks=Mask{1}<<terminals.size();\n    const Id width=n;\n    if(masks>max_states/width)\
    \ throw std::length_error(\"Steiner forest state budget\");\n    std::vector<Mask>\
    \ group_mask;\n    for(Mask m:by_group) if(m) group_mask.push_back(m);\n    auto\
    \ index=[&](Mask m,int v){return static_cast<Id>(m)*width+v;};\n    auto other=[&](Id\
    \ e,int a){return edges[e].u==a?edges[e].v:edges[e].u;};\n\n    struct Record\
    \ { U cost=inf;Id choice=0;bool move=false; };\n    std::vector<Record> dp(static_cast<Id>(masks)*width);\n\
    \    using Item=std::pair<U,int>;\n    for(Mask m=1;m<masks;++m) {\n        auto*\
    \ current=dp.data()+index(m,0);\n        if(std::has_single_bit(m)) current[terminals[std::countr_zero(m)]].cost=0;\n\
    \        else for(Mask a=(m-1)&m;a;a=(a-1)&m) {\n            const Mask b=m^a;\n\
    \            if(a>=b) continue;\n            const auto* left=dp.data()+index(a,0);\n\
    \            const auto* right=dp.data()+index(b,0);\n            for(int v=0;v<n;++v)\
    \ if(left[v].cost!=inf && right[v].cost!=inf) {\n                const U cost=left[v].cost+right[v].cost;\n\
    \                if(cost<=total && cost<current[v].cost) current[v]={cost,a,false};\n\
    \            }\n        }\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        for(int v=0;v<n;++v) if(current[v].cost!=inf) queue.emplace(current[v].cost,v);\n\
    \        while(!queue.empty()) {\n            auto [cost,u]=queue.top();queue.pop();\n\
    \            if(current[u].cost!=cost) continue;\n            for(Id id:adj[u])\
    \ {\n                const int v=other(id,u);\n                const U next=cost+edges[id].weight;\n\
    \                if(next<=total && next<current[v].cost) {\n                 \
    \   current[v]={next,id,true};queue.emplace(next,v);\n                }\n    \
    \        }\n        }\n    }\n\n    const Mask combinations=Mask{1}<<group_mask.size();\n\
    \    std::vector<Mask> combined(combinations),choice(combinations);\n    std::vector<U>\
    \ best(combinations,inf);\n    best[0]=0;\n    for(Mask g=1;g<combinations;++g)\
    \ {\n        combined[g]=combined[g&(g-1)]|group_mask[std::countr_zero(g)];\n\
    \        const Mask low=g&-g;\n        for(Mask sub=g;sub;sub=(sub-1)&g) if(sub&low)\
    \ {\n            const Mask terminals_here=combined[sub];\n            const int\
    \ root=terminals[std::countr_zero(terminals_here)];\n            const U tree=dp[index(terminals_here,root)].cost,tail=best[g^sub];\n\
    \            if(tree!=inf && tail!=inf && tree+tail<=total && tree+tail<best[g])\
    \ {\n                best[g]=tree+tail;choice[g]=sub;\n            }\n       \
    \ }\n    }\n    if(best.back()==inf) return std::nullopt;\n    std::vector<std::pair<Mask,int>>\
    \ pending;\n    for(Mask g=combinations-1;g;g^=choice[g]) {\n        const Mask\
    \ m=combined[choice[g]];\n        pending.emplace_back(m,terminals[std::countr_zero(m)]);\n\
    \    }\n    std::vector<bool> used_state(dp.size()),selected(edges.size());\n\
    \    while(!pending.empty()) {\n        const auto [m,v]=pending.back();pending.pop_back();\n\
    \        const Id at=index(m,v);\n        if(used_state[at]) continue;\n     \
    \   used_state[at]=true;\n        const auto [cost,take,move]=dp[at];(void)cost;\n\
    \        if(move) {selected[take]=true;pending.emplace_back(m,other(take,v));}\n\
    \        else if(take) {pending.emplace_back(static_cast<Mask>(take),v);pending.emplace_back(m^static_cast<Mask>(take),v);}\n\
    \    }\n    UnionFind forest(n);\n    SmallTerminalSteinerForest out{0,{}};\n\
    \    for(Id i=0;i<selected.size();++i) if(selected[i] && forest.merge(edges[i].u,edges[i].v))\
    \ {\n        out.edges.push_back(i);out.weight+=edges[i].weight;\n    }\n    if(out.weight!=best.back())\
    \ throw std::logic_error(\"Steiner forest witness invariant\");\n    return out;\n\
    }\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SmallTerminalSteinerForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalSteinerForest.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <bit>\n#include <cstddef>\n\
    #include <cstdint>\n#include <functional>\n#include <limits>\n#include <optional>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SteinerForestEdge { int u,v;\
    \ std::uint64_t weight; };\nstruct SmallTerminalSteinerForest { std::uint64_t\
    \ weight; std::vector<std::size_t> edges; };\n\ninline std::optional<SmallTerminalSteinerForest>\
    \ minimum_small_terminal_steiner_forest(\n    int n,std::span<const SteinerForestEdge>\
    \ edges,std::span<const std::pair<int,int>> demands,\n    std::size_t max_states=2000000)\
    \ {\n    using Id=std::size_t;\n    using U=std::uint64_t;\n    using Mask=std::uint32_t;\n\
    \    constexpr U inf=std::numeric_limits<U>::max();\n    constexpr U limit=std::numeric_limits<std::int64_t>::max();\n\
    \    if(n<0) throw std::invalid_argument(\"negative Steiner forest size\");\n\
    \    auto check=[&](int v) {if(v<0 || v>=n) throw std::out_of_range(\"Steiner\
    \ forest vertex\");};\n    std::vector<std::vector<Id>> adj(n);\n    U total=0;\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [a,b,w]=edges[i];check(a);check(b);\n\
    \        if(w>limit-total) throw std::overflow_error(\"Steiner forest edge weight\
    \ sum\");\n        total+=w;\n        if(a!=b) {adj[a].push_back(i);adj[b].push_back(i);}\n\
    \    }\n    UnionFind groups(n);\n    std::vector<bool> required(n);\n    for(auto\
    \ [a,b]:demands) {\n        check(a);check(b);\n        if(a!=b) {required[a]=required[b]=true;groups.merge(a,b);}\n\
    \    }\n    std::vector<int> terminals;\n    std::vector<Mask> by_group(n);\n\
    \    for(int v=0;v<n;++v) if(required[v]) {\n        if(terminals.size()==16)\
    \ throw std::length_error(\"at most 16 distinct Steiner terminals\");\n      \
    \  by_group[groups.leader(v)]|=Mask{1}<<terminals.size();\n        terminals.push_back(v);\n\
    \    }\n    if(terminals.empty()) return SmallTerminalSteinerForest{0,{}};\n \
    \   const Mask masks=Mask{1}<<terminals.size();\n    const Id width=n;\n    if(masks>max_states/width)\
    \ throw std::length_error(\"Steiner forest state budget\");\n    std::vector<Mask>\
    \ group_mask;\n    for(Mask m:by_group) if(m) group_mask.push_back(m);\n    auto\
    \ index=[&](Mask m,int v){return static_cast<Id>(m)*width+v;};\n    auto other=[&](Id\
    \ e,int a){return edges[e].u==a?edges[e].v:edges[e].u;};\n\n    struct Record\
    \ { U cost=inf;Id choice=0;bool move=false; };\n    std::vector<Record> dp(static_cast<Id>(masks)*width);\n\
    \    using Item=std::pair<U,int>;\n    for(Mask m=1;m<masks;++m) {\n        auto*\
    \ current=dp.data()+index(m,0);\n        if(std::has_single_bit(m)) current[terminals[std::countr_zero(m)]].cost=0;\n\
    \        else for(Mask a=(m-1)&m;a;a=(a-1)&m) {\n            const Mask b=m^a;\n\
    \            if(a>=b) continue;\n            const auto* left=dp.data()+index(a,0);\n\
    \            const auto* right=dp.data()+index(b,0);\n            for(int v=0;v<n;++v)\
    \ if(left[v].cost!=inf && right[v].cost!=inf) {\n                const U cost=left[v].cost+right[v].cost;\n\
    \                if(cost<=total && cost<current[v].cost) current[v]={cost,a,false};\n\
    \            }\n        }\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ queue;\n        for(int v=0;v<n;++v) if(current[v].cost!=inf) queue.emplace(current[v].cost,v);\n\
    \        while(!queue.empty()) {\n            auto [cost,u]=queue.top();queue.pop();\n\
    \            if(current[u].cost!=cost) continue;\n            for(Id id:adj[u])\
    \ {\n                const int v=other(id,u);\n                const U next=cost+edges[id].weight;\n\
    \                if(next<=total && next<current[v].cost) {\n                 \
    \   current[v]={next,id,true};queue.emplace(next,v);\n                }\n    \
    \        }\n        }\n    }\n\n    const Mask combinations=Mask{1}<<group_mask.size();\n\
    \    std::vector<Mask> combined(combinations),choice(combinations);\n    std::vector<U>\
    \ best(combinations,inf);\n    best[0]=0;\n    for(Mask g=1;g<combinations;++g)\
    \ {\n        combined[g]=combined[g&(g-1)]|group_mask[std::countr_zero(g)];\n\
    \        const Mask low=g&-g;\n        for(Mask sub=g;sub;sub=(sub-1)&g) if(sub&low)\
    \ {\n            const Mask terminals_here=combined[sub];\n            const int\
    \ root=terminals[std::countr_zero(terminals_here)];\n            const U tree=dp[index(terminals_here,root)].cost,tail=best[g^sub];\n\
    \            if(tree!=inf && tail!=inf && tree+tail<=total && tree+tail<best[g])\
    \ {\n                best[g]=tree+tail;choice[g]=sub;\n            }\n       \
    \ }\n    }\n    if(best.back()==inf) return std::nullopt;\n    std::vector<std::pair<Mask,int>>\
    \ pending;\n    for(Mask g=combinations-1;g;g^=choice[g]) {\n        const Mask\
    \ m=combined[choice[g]];\n        pending.emplace_back(m,terminals[std::countr_zero(m)]);\n\
    \    }\n    std::vector<bool> used_state(dp.size()),selected(edges.size());\n\
    \    while(!pending.empty()) {\n        const auto [m,v]=pending.back();pending.pop_back();\n\
    \        const Id at=index(m,v);\n        if(used_state[at]) continue;\n     \
    \   used_state[at]=true;\n        const auto [cost,take,move]=dp[at];(void)cost;\n\
    \        if(move) {selected[take]=true;pending.emplace_back(m,other(take,v));}\n\
    \        else if(take) {pending.emplace_back(static_cast<Mask>(take),v);pending.emplace_back(m^static_cast<Mask>(take),v);}\n\
    \    }\n    UnionFind forest(n);\n    SmallTerminalSteinerForest out{0,{}};\n\
    \    for(Id i=0;i<selected.size();++i) if(selected[i] && forest.merge(edges[i].u,edges[i].v))\
    \ {\n        out.edges.push_back(i);out.weight+=edges[i].weight;\n    }\n    if(out.weight!=best.back())\
    \ throw std::logic_error(\"Steiner forest witness invariant\");\n    return out;\n\
    }\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/graph/SmallTerminalSteinerForest.hpp
  requiredBy:
  - tests/daily_small_terminal_steiner_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/small-terminal-steiner-forest-tree-projection.test.cpp
documentation_of: daily/graph/SmallTerminalSteinerForest.hpp
layout: document
title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u30B7\u30E5\u30BF\u30A4\u30CA\u30FC\
  \u68EE (SmallTerminalSteinerForest)"
---

非負重み付き無向グラフと、互いに連結にする必要のある頂点対の列が与えられる。対の順序は関係なく、選んだ同じ辺を何組で共用しても費用は一度だけ支払う。すべての対を連結にする最小重みの辺部分集合を求める。

## 問題例

複数の通信ペアを回線で結ぶ。ペアごとに別の木にするか、一部のペアで回線を共用するかも選び、全体の設置費用を最小にする。

## API

- `minimum_small_terminal_steiner_forest(n,edges,demands,max_states=2000000)`: `SteinerForestEdge{u,v,weight}` と連結を求める端点対の列を渡す。
- `SmallTerminalSteinerForest{weight,edges}`: 最小総重みと選んだ入力辺 ID の昇順列。連結要求を満たせなければ `nullopt`。
- 各需要対は連結にするが、無関係なグループを分離する必要はない。同一頂点同士の要求は無視する。
- 異なる実質端点（端点が異なる要求に一度でも現れる頂点）の数 $K$ は 16 以下。要求の重複や並び順は端点数を増やさない。状態数 $N\cdot 2^K$ が `max_states` 以下であること（超過は std::length_error）。実質端点が 0 なら検査後に費用 0・空集合を返し、状態表を作らない。
  同一頂点同士の要求でも端点 ID は検査する。辺・要求の範囲外の頂点は `std::out_of_range`。辺重みの総和は `INT64_MAX` 以下（使用しない自己ループも含み、超過は `std::overflow_error`）。
- 平行辺・自己ループ・非連結グラフに対応。復元の最後に閉路を取り除くので、戻り値の辺集合は森。同じ費用の複数解の中で、辺数最小や ID 列の辞書順最小を保証するわけではない。

実行可能な森の各連結成分は、要求グループの分割を一つ定めます。逆に分割の各組を結ぶ最小木を合併すれば、全要求を満たします。共通の辺は一度だけ残し、不要な閉路も取り除けます。

## 計算量

時間 $O(N3^K+2^K(N+M)\log(N+M+2)+3^G+P\alpha(N))$、領域 $O(N2^K+M+2^G)$。
$N,M$ は頂点数・辺数、$K$ は実質的な要求端点数、$G$ は要求の推移的なグループ数、$P$ は重複と同一頂点の組も含む要求数。実質端点がなければ時間 $O(N+M+P)$、追加領域 $O(N+M)$ で返る。全端点を一つのグループとする場合は、[Library Checker: Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) に対応します。 C++20、AVX2 不要です。

連結を要求する頂点対をグループ化する。端点部分集合ごとの最小シュタイナー木を前処理し、どのグループを同じ木にまとめるかを部分集合 DP で決める。

```cpp
#include "daily/graph/SmallTerminalSteinerForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<SteinerForestEdge> edges{ {0, 1, 1}, {2, 3, 1}, {1, 2, 100} };
    const std::vector<std::pair<int,int>> demands{ {0, 1}, {2, 3} };
    const auto result = minimum_small_terminal_steiner_forest(4, edges, demands);
    assert(result && result->weight == 2 && result->edges.size() == 2);
}
```
