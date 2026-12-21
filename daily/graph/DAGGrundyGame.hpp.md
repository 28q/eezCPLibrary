---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dag_grundy_game.cpp
    title: tests/daily_dag_grundy_game.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DAGGrundyGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGGrundyGame.hpp
  bundledCode: "#line 2 \"daily/graph/DAGGrundyGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGGrundyGame.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DAGGrundyGame.hpp\"\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#line\
    \ 10 \"daily/graph/DAGGrundyGame.hpp\"\n\nnamespace eez::daily {\nstruct GrundyTransition\
    \ { int to; std::size_t edge; };\nstruct GrundyWinningMove { std::size_t token;\
    \ int from,to; std::size_t edge; };\n\nclass DAGGrundyGame {\n    using Id=std::size_t;\n\
    \    std::vector<unsigned> value_;\n    std::vector<std::vector<GrundyTransition>>\
    \ lower_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<Id>(v)>=value_.size())\
    \ throw std::out_of_range(\"Grundy position\");\n    }\n\npublic:\n    DAGGrundyGame(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if(n<0) throw std::invalid_argument(\"\
    negative Grundy graph size\");\n        value_.resize(n);lower_.resize(n);\n \
    \       std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<Id>>\
    \ outgoing(n);\n        for(Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i];check(u);check(v);\n\
    \            g[u].push_back(v);outgoing[u].push_back(i);\n        }\n        const\
    \ auto topo=topological_sort(g);\n        if(!topo.acyclic()) throw std::invalid_argument(\"\
    Grundy game requires a DAG\");\n        std::vector<int> stamp(n,-1);\n      \
    \  std::vector<GrundyTransition> witness(n);\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            for(Id e:outgoing[u]) {\n     \
    \           const int v=edges[e].second;\n                const unsigned d=value_[v];\n\
    \                if(stamp[d]!=u) {stamp[d]=u;witness[d]={v,e};}\n            }\n\
    \            unsigned d=0;\n            while(stamp[d]==u) {lower_[u].push_back(witness[d]);++d;}\n\
    \            value_[u]=d;\n        }\n    }\n\n    unsigned grundy(int v) const\
    \ {check(v);return value_[v];}\n    const std::vector<unsigned>& values() const\
    \ {return value_;}\n\n    // Every strictly lower nimber is reachable in one move\
    \ by the mex property.\n    std::optional<GrundyTransition> reducing_move(int\
    \ v,unsigned target) const {\n        if(target>=grundy(v)) return std::nullopt;\n\
    \        return lower_[v][target];\n    }\n\n    unsigned nim_sum(std::span<const\
    \ int> tokens) const {\n        unsigned result=0;\n        for(int v:tokens)\
    \ result^=grundy(v);\n        return result;\n    }\n\n    std::optional<GrundyWinningMove>\
    \ winning_move(std::span<const int> tokens) const {\n        const unsigned sum=nim_sum(tokens);\n\
    \        if(!sum) return std::nullopt;\n        for(Id i=0;i<tokens.size();++i)\
    \ {\n            const int u=tokens[i];\n            const unsigned target=value_[u]^sum;\n\
    \            if(target<value_[u]) {\n                const auto [v,e]=lower_[u][target];\n\
    \                return GrundyWinningMove{i,u,v,e};\n            }\n        }\n\
    \        throw std::logic_error(\"nonzero nim sum has no reduction\");\n    }\n\
    };\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGGrundyGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DAGGrundyGame.hpp.html\n#include\
    \ \"TopologicalSort.hpp\"\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct GrundyTransition { int to; std::size_t edge; };\nstruct GrundyWinningMove\
    \ { std::size_t token; int from,to; std::size_t edge; };\n\nclass DAGGrundyGame\
    \ {\n    using Id=std::size_t;\n    std::vector<unsigned> value_;\n    std::vector<std::vector<GrundyTransition>>\
    \ lower_;\n\n    void check(int v) const {\n        if(v<0 || static_cast<Id>(v)>=value_.size())\
    \ throw std::out_of_range(\"Grundy position\");\n    }\n\npublic:\n    DAGGrundyGame(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if(n<0) throw std::invalid_argument(\"\
    negative Grundy graph size\");\n        value_.resize(n);lower_.resize(n);\n \
    \       std::vector<std::vector<int>> g(n);\n        std::vector<std::vector<Id>>\
    \ outgoing(n);\n        for(Id i=0;i<edges.size();++i) {\n            auto [u,v]=edges[i];check(u);check(v);\n\
    \            g[u].push_back(v);outgoing[u].push_back(i);\n        }\n        const\
    \ auto topo=topological_sort(g);\n        if(!topo.acyclic()) throw std::invalid_argument(\"\
    Grundy game requires a DAG\");\n        std::vector<int> stamp(n,-1);\n      \
    \  std::vector<GrundyTransition> witness(n);\n        for(auto it=topo.order.rbegin();it!=topo.order.rend();++it)\
    \ {\n            const int u=*it;\n            for(Id e:outgoing[u]) {\n     \
    \           const int v=edges[e].second;\n                const unsigned d=value_[v];\n\
    \                if(stamp[d]!=u) {stamp[d]=u;witness[d]={v,e};}\n            }\n\
    \            unsigned d=0;\n            while(stamp[d]==u) {lower_[u].push_back(witness[d]);++d;}\n\
    \            value_[u]=d;\n        }\n    }\n\n    unsigned grundy(int v) const\
    \ {check(v);return value_[v];}\n    const std::vector<unsigned>& values() const\
    \ {return value_;}\n\n    // Every strictly lower nimber is reachable in one move\
    \ by the mex property.\n    std::optional<GrundyTransition> reducing_move(int\
    \ v,unsigned target) const {\n        if(target>=grundy(v)) return std::nullopt;\n\
    \        return lower_[v][target];\n    }\n\n    unsigned nim_sum(std::span<const\
    \ int> tokens) const {\n        unsigned result=0;\n        for(int v:tokens)\
    \ result^=grundy(v);\n        return result;\n    }\n\n    std::optional<GrundyWinningMove>\
    \ winning_move(std::span<const int> tokens) const {\n        const unsigned sum=nim_sum(tokens);\n\
    \        if(!sum) return std::nullopt;\n        for(Id i=0;i<tokens.size();++i)\
    \ {\n            const int u=tokens[i];\n            const unsigned target=value_[u]^sum;\n\
    \            if(target<value_[u]) {\n                const auto [v,e]=lower_[u][target];\n\
    \                return GrundyWinningMove{i,u,v,e};\n            }\n        }\n\
    \        throw std::logic_error(\"nonzero nim sum has no reduction\");\n    }\n\
    };\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/DAGGrundyGame.hpp
  requiredBy:
  - tests/daily_dag_grundy_game.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DAGGrundyGame.hpp
layout: document
title: "DAG \u4E0A\u306E Grundy \u6570\u3068\u5FC5\u52DD\u624B (DAGGrundyGame)"
---

有向非巡回グラフと各駒の位置が与えられる。毎手一つの駒を有向辺に沿って動かし、動かせない側が負けるとき、勝敗と勝てる次の一手を求める。

## 問題例

別々の状態にある複数の駒から一つを選んで動かすゲームで、相手を必敗状態へ移す駒と遷移を求める。

## API

- `DAGGrundyGame(n,edges)`: 頂点数と有向辺の端点列。平行辺を許すが、自己ループを含む閉路は std::invalid_argument。負の頂点数も同じ例外。範囲外の端点や照会頂点は std::out_of_range。
- `grundy(v)` は頂点 $v$ の Grundy 数。`values()` は頂点 ID 順の列。
- `reducing_move(v,target)`: target は頂点番号ではなく移動先に求める Grundy 数。現在値より小さければその値に移す `{to,edge}` を返し、それ以外は `nullopt`。
  現在より大きい値への辺があっても、Grundy 数を厳密に下げる場合だけを扱う。同じ目標値へ進める辺が複数なら入力 ID が最小の辺です。
- `nim_sum(tokens)`: 駒の位置列から得られる XOR。0 が必敗。
- `winning_move(tokens)`: `{token,from,to,edge}`（駒の添字・移動元・移動先・入力辺 ID）。XOR を $0$ にでき、かつ Grundy 数を下げられる駒のうち最初の駒を選びます。必敗なら `nullopt`。
- 各駒は独立し、同じ頂点に複数置ける。駒が一つもなければ XOR は 0 で、必勝手なし。最後に動けない側が負ける通常規則に限る。

## 計算量

構築・領域 $O(N+M)$、Grundy 数・指定の減少手 $O(1)$、直和の XOR・必勝手 $O(K)$。
$N,M$ は頂点数・辺数、$K$ は駒数です。各頂点で Grundy 数より小さい値への辺を一つずつ記録します。 C++20、AVX2 不要です。

各頂点の Grundy 数を遷移先に現れない最小の非負整数として逆トポロジカル順に求める。直和では XOR が 0 になる手を選ぶ。

```cpp
#include "daily/graph/DAGGrundyGame.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> moves{ {2, 1}, {2, 0}, {1, 0} };
    const DAGGrundyGame game(3, moves);
    const std::vector<int> tokens{2, 1};
    const auto winning = game.winning_move(tokens);
    assert(winning && winning->token == 0 && winning->to == 1);
}
```
