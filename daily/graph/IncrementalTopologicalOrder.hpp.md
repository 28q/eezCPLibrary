---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_incremental_topological_order.cpp
    title: tests/daily_incremental_topological_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IncrementalTopologicalOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalTopologicalOrder.hpp
  bundledCode: "#line 2 \"daily/graph/IncrementalTopologicalOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalTopologicalOrder.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/IncrementalTopologicalOrder.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#include <utility>\n#line 10 \"daily/graph/IncrementalTopologicalOrder.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TopologicalInsertion {\n    bool accepted;\n\
    \    std::vector<int> cycle; // On rejection: u, v, ..., u for the proposed u\
    \ -> v.\n};\n\nclass IncrementalTopologicalOrder {\n    std::vector<std::vector<int>>\
    \ out,in;\n    std::vector<int> permutation,position_,pred;\n    std::vector<bool>\
    \ forward_mark,backward_mark;\n    std::vector<int> forward,backward,slots;\n\n\
    \    static std::size_t checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative topological order size\");\n        return n;\n    }\n    void check(int\
    \ v) const {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n\
    \            throw std::out_of_range(\"incremental topological vertex\");\n  \
    \  }\n    void add(int u,int v) { out[u].push_back(v); in[v].push_back(u); }\n\
    \npublic:\n    IncrementalTopologicalOrder(int n,std::span<const std::pair<int,int>>\
    \ initial = {})\n        : out(checked(n)),in(n),position_(n),pred(n),forward_mark(n),backward_mark(n)\
    \ {\n        for (auto [u,v] : initial) { check(u); check(v); add(u,v); }\n  \
    \      auto init = topological_sort(out);\n        if (!init.acyclic()) throw\
    \ std::invalid_argument(\"initial topological graph is cyclic\");\n        permutation\
    \ = std::move(init.order);\n        for (int i = 0; i < n; ++i) position_[permutation[i]]\
    \ = i;\n    }\n    std::span<const int> order() const { return permutation; }\n\
    \    int rank(int v) const { check(v); return position_[v]; }\n\n    TopologicalInsertion\
    \ insert(int u,int v) {\n        check(u); check(v);\n        if (u == v) return\
    \ {false,{u,u}};\n        const int hi = position_[u],lo = position_[v];\n   \
    \     if (hi < lo) { add(u,v); return {true,{}}; }\n\n        forward.assign(1,v);\
    \ forward_mark[v] = true; pred[v] = -1;\n        for (std::size_t i = 0; i < forward.size()\
    \ && !forward_mark[u]; ++i) {\n            const int x = forward[i];\n       \
    \     for (int y : out[x]) if (position_[y] <= hi && !forward_mark[y]) {\n   \
    \             forward_mark[y] = true; pred[y] = x; forward.push_back(y);\n   \
    \         }\n        }\n        if (forward_mark[u]) {\n            std::vector<int>\
    \ cycle;\n            for (int x = u; x != -1; x = pred[x]) cycle.push_back(x);\n\
    \            cycle.push_back(u);\n            std::reverse(cycle.begin(),cycle.end());\n\
    \            for (int x : forward) forward_mark[x] = false;\n            return\
    \ {false,std::move(cycle)};\n        }\n\n        backward.assign(1,u); backward_mark[u]\
    \ = true;\n        for (std::size_t i = 0; i < backward.size(); ++i)\n       \
    \     for (int y : in[backward[i]]) if (position_[y] >= lo && !backward_mark[y])\
    \ {\n                backward_mark[y] = true; backward.push_back(y);\n       \
    \     }\n\n        auto by_position = [&](int a,int b) { return position_[a] <\
    \ position_[b]; };\n        std::sort(backward.begin(),backward.end(),by_position);\n\
    \        std::sort(forward.begin(),forward.end(),by_position);\n        slots.clear();\n\
    \        std::size_t b = 0,f = 0;\n        while (b < backward.size() || f < forward.size())\
    \ {\n            if (f == forward.size() || (b < backward.size() && by_position(backward[b],forward[f])))\n\
    \                slots.push_back(position_[backward[b++]]);\n            else\n\
    \                slots.push_back(position_[forward[f++]]);\n        }\n      \
    \  // The two reached sets are disjoint: an intersection would give v -> u.\n\
    \        // Move ancestors earlier, then descendants later, leaving other ranks\
    \ alone.\n        std::size_t i = 0;\n        for (int x : backward) {\n     \
    \       backward_mark[x] = false;\n            position_[x] = slots[i++]; permutation[position_[x]]\
    \ = x;\n        }\n        for (int x : forward) {\n            forward_mark[x]\
    \ = false;\n            position_[x] = slots[i++]; permutation[position_[x]] =\
    \ x;\n        }\n        add(u,v);\n        return {true,{}};\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalTopologicalOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IncrementalTopologicalOrder.hpp.html\n\
    #include \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct TopologicalInsertion {\n    bool accepted;\n    std::vector<int>\
    \ cycle; // On rejection: u, v, ..., u for the proposed u -> v.\n};\n\nclass IncrementalTopologicalOrder\
    \ {\n    std::vector<std::vector<int>> out,in;\n    std::vector<int> permutation,position_,pred;\n\
    \    std::vector<bool> forward_mark,backward_mark;\n    std::vector<int> forward,backward,slots;\n\
    \n    static std::size_t checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative topological order size\");\n        return n;\n    }\n    void check(int\
    \ v) const {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n\
    \            throw std::out_of_range(\"incremental topological vertex\");\n  \
    \  }\n    void add(int u,int v) { out[u].push_back(v); in[v].push_back(u); }\n\
    \npublic:\n    IncrementalTopologicalOrder(int n,std::span<const std::pair<int,int>>\
    \ initial = {})\n        : out(checked(n)),in(n),position_(n),pred(n),forward_mark(n),backward_mark(n)\
    \ {\n        for (auto [u,v] : initial) { check(u); check(v); add(u,v); }\n  \
    \      auto init = topological_sort(out);\n        if (!init.acyclic()) throw\
    \ std::invalid_argument(\"initial topological graph is cyclic\");\n        permutation\
    \ = std::move(init.order);\n        for (int i = 0; i < n; ++i) position_[permutation[i]]\
    \ = i;\n    }\n    std::span<const int> order() const { return permutation; }\n\
    \    int rank(int v) const { check(v); return position_[v]; }\n\n    TopologicalInsertion\
    \ insert(int u,int v) {\n        check(u); check(v);\n        if (u == v) return\
    \ {false,{u,u}};\n        const int hi = position_[u],lo = position_[v];\n   \
    \     if (hi < lo) { add(u,v); return {true,{}}; }\n\n        forward.assign(1,v);\
    \ forward_mark[v] = true; pred[v] = -1;\n        for (std::size_t i = 0; i < forward.size()\
    \ && !forward_mark[u]; ++i) {\n            const int x = forward[i];\n       \
    \     for (int y : out[x]) if (position_[y] <= hi && !forward_mark[y]) {\n   \
    \             forward_mark[y] = true; pred[y] = x; forward.push_back(y);\n   \
    \         }\n        }\n        if (forward_mark[u]) {\n            std::vector<int>\
    \ cycle;\n            for (int x = u; x != -1; x = pred[x]) cycle.push_back(x);\n\
    \            cycle.push_back(u);\n            std::reverse(cycle.begin(),cycle.end());\n\
    \            for (int x : forward) forward_mark[x] = false;\n            return\
    \ {false,std::move(cycle)};\n        }\n\n        backward.assign(1,u); backward_mark[u]\
    \ = true;\n        for (std::size_t i = 0; i < backward.size(); ++i)\n       \
    \     for (int y : in[backward[i]]) if (position_[y] >= lo && !backward_mark[y])\
    \ {\n                backward_mark[y] = true; backward.push_back(y);\n       \
    \     }\n\n        auto by_position = [&](int a,int b) { return position_[a] <\
    \ position_[b]; };\n        std::sort(backward.begin(),backward.end(),by_position);\n\
    \        std::sort(forward.begin(),forward.end(),by_position);\n        slots.clear();\n\
    \        std::size_t b = 0,f = 0;\n        while (b < backward.size() || f < forward.size())\
    \ {\n            if (f == forward.size() || (b < backward.size() && by_position(backward[b],forward[f])))\n\
    \                slots.push_back(position_[backward[b++]]);\n            else\n\
    \                slots.push_back(position_[forward[f++]]);\n        }\n      \
    \  // The two reached sets are disjoint: an intersection would give v -> u.\n\
    \        // Move ancestors earlier, then descendants later, leaving other ranks\
    \ alone.\n        std::size_t i = 0;\n        for (int x : backward) {\n     \
    \       backward_mark[x] = false;\n            position_[x] = slots[i++]; permutation[position_[x]]\
    \ = x;\n        }\n        for (int x : forward) {\n            forward_mark[x]\
    \ = false;\n            position_[x] = slots[i++]; permutation[position_[x]] =\
    \ x;\n        }\n        add(u,v);\n        return {true,{}};\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/IncrementalTopologicalOrder.hpp
  requiredBy:
  - tests/daily_incremental_topological_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IncrementalTopologicalOrder.hpp
layout: document
title: "\u8FBA\u306E\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u30C8\u30DD\u30ED\u30B8\
  \u30AB\u30EB\u9806\u5E8F (IncrementalTopologicalOrder)"
---

有向非巡回グラフと、順番に試す辺追加が与えられる。閉路を作らない辺だけを追加し、各時点のトポロジカル順序を求める。拒否された追加には、その辺を含む閉路を返す。

## 問題例

処理の依存関係を順に追加する。既存の作業順序を必要な箇所だけ修正し、循環する依存関係を提案された場合は循環を示して拒否する。

## API

- `IncrementalTopologicalOrder(n,initial={})`: 初期の有向非巡回グラフを渡す。負の頂点数・初期入力の閉路は `std::invalid_argument`。入力・照会の範囲外の頂点は `std::out_of_range`。
- `insert(u,v)`: 追加できれば `accepted` が真。閉路ができる場合は順序・辺集合を変えず、`cycle` に `u,v,...,u` の頂点列を返す。自己ループは `u,u`。同じ辺の複数追加は許す。
- `rank(v)` は現在の順位、`order()` は現在の頂点列への `std::span<const int>` を返す。同じビューを保持していると追加で並べ替えた後の順序を参照する。変更前の順序を残すにはコピーし、管理器の破棄・置換後にはビューを使わない。辞書順最小の順序は保証しない。

## 計算量

構築 $O(N+M)$、前向き追加は償却 $O(1)$、逆向き追加は償却 $O(E_A+A\log A)$、領域 $O(N+M)$。到達頂点数が $1$ 以下のときは $O(E_A)$ に定数時間を加える。
$N$ は頂点数、$M$ は現在の辺数、$A$ は探索で到達した頂点数、$E_A$ はその操作で走査した辺数。成功追加の上界は隣接配列の再確保について償却（ある一回の再確保では既存要素のコピーが発生し得る）。拒否された逆向き追加ではソートせず、探索と閉路復元に $O(E_A+A)$。自己ループの拒否は定数時間。順序の参照と順位取得は定数時間。 C++20、AVX2 不要です。

前向きの辺はそのまま追加する。逆向きの辺では、両端の間の順位に探索を絞り、終点から出る道と始点へ入る道を調べる。閉路がなければ探索で見つかった頂点だけを置き換える。[Pearce–Kelly の手法](https://www.doc.ic.ac.uk/~phjk/Publications/DynamicTopoSortAlg-JEA-07.pdf)。

```cpp
#include "daily/graph/IncrementalTopologicalOrder.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalTopologicalOrder x(3);
        assert(x.insert(2,0).accepted && x.insert(0,1).accepted);
        const auto a = x.insert(1,2);
        assert(!a.accepted && a.cycle.front() == 1 && a.cycle.back() == 1);
}
```
