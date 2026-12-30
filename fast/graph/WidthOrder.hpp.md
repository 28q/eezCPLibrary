---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/width_order.cpp
    title: tests/width_order.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
    title: verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WidthOrder.hpp
  bundledCode: "#line 2 \"fast/graph/WidthOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast::width_order {\nenum class Status { found, impossible,\
    \ unknown };\nstruct Result {\n    Status status;\n    std::vector<int> order;\
    \             // first eliminated to last\n    std::vector<std::vector<int>> bags;\
    \ // indexed by eliminated vertex\n    std::vector<int> parent;            //\
    \ -1 at root\n    std::size_t states;                 // expanded search nodes\
    \ after peeling\n};\n\nnamespace detail {\nusing Mask = std::uint64_t;\nusing\
    \ Graph = std::array<Mask,64>;\n\ninline Mask bit(int i) { return Mask(1) << i;\
    \ }\n\n// Test whether a neighborhood becomes a clique by deleting <=1 vertex.\n\
    // Any exceptional vertex must be an endpoint of the first missing edge.\ntemplate<class\
    \ Clique>\nint exception(int x,int y,Clique clique_without) {\n    if (clique_without(x))\
    \ return x;\n    if (clique_without(y)) return y;\n    return -1;\n}\n\nstruct\
    \ Search {\n    int k;\n    std::size_t limit, states = 0;\n    std::set<Mask>\
    \ failed;\n    std::vector<int> path;\n    Search(int k_,std::size_t limit_) :\
    \ k(k_), limit(limit_) {}\n\n    static bool complete(const Graph& g,Mask set)\
    \ {\n        for (Mask v = set; v; v &= v-1) {\n            int x = std::countr_zero(v);\n\
    \            if ((set & ~bit(x) & ~g[x]) != 0) return false;\n        }\n    \
    \    return true;\n    }\n\n    Status solve(const Graph& g,Mask live) {\n   \
    \     if (!live) return Status::found;\n        if (failed.contains(live)) return\
    \ Status::impossible;\n        if (states >= limit) return Status::unknown;\n\
    \        ++states;\n        int best = -1, score = 5000;\n        Mask choices\
    \ = 0;\n        for (Mask todo = live; todo; todo &= todo-1) {\n            int\
    \ v = std::countr_zero(todo);\n            Mask h = g[v];\n            if (std::popcount(h)\
    \ > k) continue;\n            // Equivalent by swapping twin vertices in the residual\
    \ graph.\n            bool twin = false;\n            for (Mask c = choices; c;\
    \ c &= c-1) {\n                int w = std::countr_zero(c);\n                if\
    \ ((h ^ g[w]) & ~(bit(v)|bit(w))) continue;\n                twin = true;\n  \
    \              break;\n            }\n            if (twin) continue;\n      \
    \      int fill = 0, x = -1, y = -1;\n            for (Mask a = h; a; a &= a-1)\
    \ {\n                int u = std::countr_zero(a);\n                Mask misses\
    \ = h & ~bit(u) & ~g[u];\n                fill += std::popcount(misses);\n   \
    \             if (x == -1 && misses) {\n                    x = u;\n         \
    \           y = std::countr_zero(misses);\n                }\n            }\n\
    \            if (!fill || exception(x,y,[&](int u) { return complete(g,h & ~bit(u));\
    \ }) >= 0) {\n                choices = bit(v);\n                best = v;\n \
    \               break;\n            }\n            choices |= bit(v);\n      \
    \      if (fill < score) best = v, score = fill;\n        }\n        while (choices)\
    \ {\n            int v = best == -1 ? std::countr_zero(choices) : best;\n    \
    \        best = -1;\n            choices ^= bit(v);\n            auto next = g;\n\
    \            for (Mask h = g[v]; h; h &= h-1) {\n                int w = std::countr_zero(h);\n\
    \                next[w] = (g[w] | g[v]) & ~bit(w) & ~bit(v);\n            }\n\
    \            path.push_back(v);\n            Status result = solve(next,live ^\
    \ bit(v));\n            if (result != Status::impossible) return result;\n   \
    \         path.pop_back();\n        }\n        // For a given live set, two vertices\
    \ are adjacent iff the input\n        // has a path between them with only eliminated\
    \ internal vertices.\n        failed.insert(live);\n        return Status::impossible;\n\
    \    }\n};\n} // namespace detail\n\n// Exact for k<=2. For larger k, \"unknown\"\
    \ is not a negative certificate.\ninline Result find(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int k,\n                   std::size_t state_limit = 100000) {\n    if\
    \ (n < 0 || k < 0 || k > 63) throw std::invalid_argument(\"invalid size or width\"\
    );\n    using V = std::vector<int>;\n    std::vector<std::set<int>> adj(n);\n\
    \    for (auto [u,v] : edges) {\n        if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"vertex index\");\n        if (u == v || !adj[u].insert(v).second)\
    \ throw std::invalid_argument(\"not a simple graph\");\n        adj[v].insert(u);\n\
    \    }\n    Result answer{Status::found,{},std::vector<V>(n),V(n,-1),0};\n   \
    \ answer.order.reserve(n);\n    std::vector<unsigned char> removed(n), queued(n,1);\n\
    \    V work;\n    work.reserve(n);\n    for (int v = 0; v < n; ++v) work.push_back(v);\n\
    \n    auto eliminate = [&](int v,bool enqueue) {\n        answer.order.push_back(v);\n\
    \        auto& bag = answer.bags[v];\n        bag.reserve(1+adj[v].size());\n\
    \        bag.push_back(v);\n        for (int u : adj[v]) {\n            adj[u].erase(v);\n\
    \            for (int w : bag) if (w != v && !adj[u].contains(w)) {\n        \
    \        adj[u].insert(w);\n                adj[w].insert(u);\n            }\n\
    \            bag.push_back(u);\n            if (enqueue && !queued[u]) {\n   \
    \             queued[u] = 1;\n                work.push_back(u);\n           \
    \ }\n        }\n        adj[v].clear();\n        removed[v] = 1;\n    };\n   \
    \ auto missing = [&](int v,int omit)->std::pair<int,int> {\n        for (int a\
    \ : adj[v]) if (a != omit)\n            for (int b : adj[v]) if (b != omit &&\
    \ a < b && !adj[a].contains(b))\n                return {a,b};\n        return\
    \ {-1,-1};\n    };\n    while (!work.empty()) {\n        int v = work.back();\n\
    \        work.pop_back();\n        queued[v] = 0;\n        if (int(adj[v].size())\
    \ > k) continue;\n        if (adj[v].size() > 2) {\n            auto [x,y] = missing(v,-1);\n\
    \            if (x != -1 && detail::exception(x,y,[&](int z) {\n             \
    \       return missing(v,z).first == -1;\n                }) < 0) continue;\n\
    \        }\n        // If all missing edges meet one neighbor x, filling N(v)\
    \ and\n        // deleting v gives exactly the minor contracting v into x.\n \
    \       eliminate(v,true);\n    }\n\n    detail::Search solver(k,state_limit);\n\
    \    auto fail = [&](Status status) { return Result{status,{},{},{},solver.states};\
    \ };\n    V index(n,-1);\n    for (int start = 0; start < n; ++start) if (!removed[start])\
    \ {\n        V comp{start};\n        index[start] = 0;\n        bool candidate\
    \ = false;\n        for (std::size_t i = 0; i < comp.size(); ++i) {\n        \
    \    int v = comp[i];\n            candidate |= int(adj[v].size()) <= k;\n   \
    \         for (int u : adj[v]) if (index[u] < 0) {\n                index[u] =\
    \ int(comp.size());\n                comp.push_back(u);\n            }\n     \
    \   }\n        if (!candidate) return fail(Status::impossible);\n        if (comp.size()\
    \ > 64) return fail(Status::unknown);\n        detail::Graph g{};\n        for\
    \ (int v : comp) for (int u : adj[v]) g[index[v]] |= detail::bit(index[u]);\n\
    \        solver.failed.clear();\n        solver.path.clear();\n        detail::Mask\
    \ live = comp.size() == 64 ? ~detail::Mask(0) : detail::bit(int(comp.size()))-1;\n\
    \        auto status = solver.solve(g,live);\n        if (status != Status::found)\
    \ return fail(status);\n        for (int i : solver.path) eliminate(comp[i],false);\n\
    \    }\n    answer.states = solver.states;\n    for (int i = 0; i < n; ++i) index[answer.order[i]]\
    \ = i;\n    for (int v = 0; v < n; ++v) {\n        int p = answer.order.back();\n\
    \        for (int u : answer.bags[v]) if (u != v && index[u] < index[p]) p = u;\n\
    \        if (v != p) answer.parent[v] = p;\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::width_order\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/WidthOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast::width_order {\nenum class Status { found, impossible,\
    \ unknown };\nstruct Result {\n    Status status;\n    std::vector<int> order;\
    \             // first eliminated to last\n    std::vector<std::vector<int>> bags;\
    \ // indexed by eliminated vertex\n    std::vector<int> parent;            //\
    \ -1 at root\n    std::size_t states;                 // expanded search nodes\
    \ after peeling\n};\n\nnamespace detail {\nusing Mask = std::uint64_t;\nusing\
    \ Graph = std::array<Mask,64>;\n\ninline Mask bit(int i) { return Mask(1) << i;\
    \ }\n\n// Test whether a neighborhood becomes a clique by deleting <=1 vertex.\n\
    // Any exceptional vertex must be an endpoint of the first missing edge.\ntemplate<class\
    \ Clique>\nint exception(int x,int y,Clique clique_without) {\n    if (clique_without(x))\
    \ return x;\n    if (clique_without(y)) return y;\n    return -1;\n}\n\nstruct\
    \ Search {\n    int k;\n    std::size_t limit, states = 0;\n    std::set<Mask>\
    \ failed;\n    std::vector<int> path;\n    Search(int k_,std::size_t limit_) :\
    \ k(k_), limit(limit_) {}\n\n    static bool complete(const Graph& g,Mask set)\
    \ {\n        for (Mask v = set; v; v &= v-1) {\n            int x = std::countr_zero(v);\n\
    \            if ((set & ~bit(x) & ~g[x]) != 0) return false;\n        }\n    \
    \    return true;\n    }\n\n    Status solve(const Graph& g,Mask live) {\n   \
    \     if (!live) return Status::found;\n        if (failed.contains(live)) return\
    \ Status::impossible;\n        if (states >= limit) return Status::unknown;\n\
    \        ++states;\n        int best = -1, score = 5000;\n        Mask choices\
    \ = 0;\n        for (Mask todo = live; todo; todo &= todo-1) {\n            int\
    \ v = std::countr_zero(todo);\n            Mask h = g[v];\n            if (std::popcount(h)\
    \ > k) continue;\n            // Equivalent by swapping twin vertices in the residual\
    \ graph.\n            bool twin = false;\n            for (Mask c = choices; c;\
    \ c &= c-1) {\n                int w = std::countr_zero(c);\n                if\
    \ ((h ^ g[w]) & ~(bit(v)|bit(w))) continue;\n                twin = true;\n  \
    \              break;\n            }\n            if (twin) continue;\n      \
    \      int fill = 0, x = -1, y = -1;\n            for (Mask a = h; a; a &= a-1)\
    \ {\n                int u = std::countr_zero(a);\n                Mask misses\
    \ = h & ~bit(u) & ~g[u];\n                fill += std::popcount(misses);\n   \
    \             if (x == -1 && misses) {\n                    x = u;\n         \
    \           y = std::countr_zero(misses);\n                }\n            }\n\
    \            if (!fill || exception(x,y,[&](int u) { return complete(g,h & ~bit(u));\
    \ }) >= 0) {\n                choices = bit(v);\n                best = v;\n \
    \               break;\n            }\n            choices |= bit(v);\n      \
    \      if (fill < score) best = v, score = fill;\n        }\n        while (choices)\
    \ {\n            int v = best == -1 ? std::countr_zero(choices) : best;\n    \
    \        best = -1;\n            choices ^= bit(v);\n            auto next = g;\n\
    \            for (Mask h = g[v]; h; h &= h-1) {\n                int w = std::countr_zero(h);\n\
    \                next[w] = (g[w] | g[v]) & ~bit(w) & ~bit(v);\n            }\n\
    \            path.push_back(v);\n            Status result = solve(next,live ^\
    \ bit(v));\n            if (result != Status::impossible) return result;\n   \
    \         path.pop_back();\n        }\n        // For a given live set, two vertices\
    \ are adjacent iff the input\n        // has a path between them with only eliminated\
    \ internal vertices.\n        failed.insert(live);\n        return Status::impossible;\n\
    \    }\n};\n} // namespace detail\n\n// Exact for k<=2. For larger k, \"unknown\"\
    \ is not a negative certificate.\ninline Result find(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int k,\n                   std::size_t state_limit = 100000) {\n    if\
    \ (n < 0 || k < 0 || k > 63) throw std::invalid_argument(\"invalid size or width\"\
    );\n    using V = std::vector<int>;\n    std::vector<std::set<int>> adj(n);\n\
    \    for (auto [u,v] : edges) {\n        if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"vertex index\");\n        if (u == v || !adj[u].insert(v).second)\
    \ throw std::invalid_argument(\"not a simple graph\");\n        adj[v].insert(u);\n\
    \    }\n    Result answer{Status::found,{},std::vector<V>(n),V(n,-1),0};\n   \
    \ answer.order.reserve(n);\n    std::vector<unsigned char> removed(n), queued(n,1);\n\
    \    V work;\n    work.reserve(n);\n    for (int v = 0; v < n; ++v) work.push_back(v);\n\
    \n    auto eliminate = [&](int v,bool enqueue) {\n        answer.order.push_back(v);\n\
    \        auto& bag = answer.bags[v];\n        bag.reserve(1+adj[v].size());\n\
    \        bag.push_back(v);\n        for (int u : adj[v]) {\n            adj[u].erase(v);\n\
    \            for (int w : bag) if (w != v && !adj[u].contains(w)) {\n        \
    \        adj[u].insert(w);\n                adj[w].insert(u);\n            }\n\
    \            bag.push_back(u);\n            if (enqueue && !queued[u]) {\n   \
    \             queued[u] = 1;\n                work.push_back(u);\n           \
    \ }\n        }\n        adj[v].clear();\n        removed[v] = 1;\n    };\n   \
    \ auto missing = [&](int v,int omit)->std::pair<int,int> {\n        for (int a\
    \ : adj[v]) if (a != omit)\n            for (int b : adj[v]) if (b != omit &&\
    \ a < b && !adj[a].contains(b))\n                return {a,b};\n        return\
    \ {-1,-1};\n    };\n    while (!work.empty()) {\n        int v = work.back();\n\
    \        work.pop_back();\n        queued[v] = 0;\n        if (int(adj[v].size())\
    \ > k) continue;\n        if (adj[v].size() > 2) {\n            auto [x,y] = missing(v,-1);\n\
    \            if (x != -1 && detail::exception(x,y,[&](int z) {\n             \
    \       return missing(v,z).first == -1;\n                }) < 0) continue;\n\
    \        }\n        // If all missing edges meet one neighbor x, filling N(v)\
    \ and\n        // deleting v gives exactly the minor contracting v into x.\n \
    \       eliminate(v,true);\n    }\n\n    detail::Search solver(k,state_limit);\n\
    \    auto fail = [&](Status status) { return Result{status,{},{},{},solver.states};\
    \ };\n    V index(n,-1);\n    for (int start = 0; start < n; ++start) if (!removed[start])\
    \ {\n        V comp{start};\n        index[start] = 0;\n        bool candidate\
    \ = false;\n        for (std::size_t i = 0; i < comp.size(); ++i) {\n        \
    \    int v = comp[i];\n            candidate |= int(adj[v].size()) <= k;\n   \
    \         for (int u : adj[v]) if (index[u] < 0) {\n                index[u] =\
    \ int(comp.size());\n                comp.push_back(u);\n            }\n     \
    \   }\n        if (!candidate) return fail(Status::impossible);\n        if (comp.size()\
    \ > 64) return fail(Status::unknown);\n        detail::Graph g{};\n        for\
    \ (int v : comp) for (int u : adj[v]) g[index[v]] |= detail::bit(index[u]);\n\
    \        solver.failed.clear();\n        solver.path.clear();\n        detail::Mask\
    \ live = comp.size() == 64 ? ~detail::Mask(0) : detail::bit(int(comp.size()))-1;\n\
    \        auto status = solver.solve(g,live);\n        if (status != Status::found)\
    \ return fail(status);\n        for (int i : solver.path) eliminate(comp[i],false);\n\
    \    }\n    answer.states = solver.states;\n    for (int i = 0; i < n; ++i) index[answer.order[i]]\
    \ = i;\n    for (int v = 0; v < n; ++v) {\n        int p = answer.order.back();\n\
    \        for (int u : answer.bags[v]) if (u != v && index[u] < index[p]) p = u;\n\
    \        if (v != p) answer.parent[v] = p;\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::width_order\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/WidthOrder.hpp
  requiredBy:
  - tests/width_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
documentation_of: fast/graph/WidthOrder.hpp
layout: document
title: "\u6728\u5E45\u5236\u9650\u4ED8\u304D\u9802\u70B9\u6D88\u53BB\u9806\u306E\u63A2\
  \u7D22"
---

単純無向グラフに対し、幅 `k` 以下の消去順と木分解を探す。
消去では残っている隣接頂点をクリークにしてから頂点を取り除き、
幅は各消去直前の残存近傍数の最大値とする。
`k <= 2` なら常に判定できる。
`k >= 3` は探索が打ち切られる場合があり、木幅が大きいという判定とは区別する。

## API

`#include "fast/graph/WidthOrder.hpp"`、名前空間は `eez::fast::width_order`。

- `find(int n, const std::vector<std::pair<int,int>>& edges, int k, std::size_t state_limit = 100000)`:
  頂点番号は `[0,n)`、`0 <= k <= 63`。無向辺の向きは任意。
  自己ループ・重複辺（逆向きで同じ辺も含む）、負の `n`、範囲外の `k` は
  `std::invalid_argument`、頂点番号の範囲外は `std::out_of_range`。
- `Result::status`: `Status::found` は幅以内の解を得た、
  `Status::impossible` は解なしを証明した、`Status::unknown` は未判定。
  未判定は幅以内のグラフでも起こり得る。残余連結成分が 65 頂点以上で
  安全な削減だけで判定できない場合や、全成分で共有する展開予算に達した場合が該当する。
- `Result::order`: 最初に消去する頂点から並べた順列。
  入力が固定 DAG なら、その無向化から得た順列を
  [WidthDAG](https://28q.github.io/eezCPLibrary/fast/dp/WidthDAG.hpp.html) に渡せる（消去幅の定義は同じ）。
- `Result::bags[v]`: 頂点 `v` 自身と、消去時点で残っているその隣接頂点。
  `Result::parent[v]` はバッグ木での親の頂点番号。根のみ `-1`。
  独立した成分のバッグ木は最後に消去した頂点へ接続する。
- 最後の3配列は `found` 以外では空。空グラフは `found` で3配列とも空。
  `Result::states` は安全な前処理の後に展開した状態数。
  `state_limit = 0` では探索しないが、前処理だけで判定できる場合は答える。

```cpp
#include "fast/graph/WidthOrder.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::fast::width_order;
    const std::vector<std::pair<int,int>> cycle{ {0,1}, {1,2}, {2,3}, {3,0} };
    auto d = find(4,cycle,2);
    assert(d.status == Status::found && d.order.size() == 4);
    for (const auto& bag : d.bags) assert(bag.size() <= 3);
    assert(find(4,cycle,1).status == Status::impossible);
}
```

## 仕組み

次数が `k` 以下で、近傍内の全ての欠辺が同じ頂点 `x` に接する頂点を優先して消去する。
この消去は辺 `vx` の縮約と同じで、グラフのマイナーなので木幅を増やさない。
近傍が既にクリークなら単なる頂点削除である。
逆にどちらの場合も、残ったグラフに幅 `k` 以下の消去順があれば、
その前に `v` の消去を置ける。このため貪欲な前処理で可否を変えない。

処理順は決定的である。前処理では頂点番号の昇順に作業スタックへ入れ、
後入れ先出しで処理する。残余成分は頂点番号の昇順で開始し、
近傍番号の昇順で幅優先に番号を振る。ビット集合探索の同順位ではこの局所番号が小さい候補を先に試す。
辞書順最小の消去順や、幅そのものが最小の消去順を返すわけではない。

前処理の再検査は消去頂点の直接の近傍に限る。
`k >= 3` では近傍外の頂点がフィル辺によって新たに消去可能になる場合があり、
前処理だけで削減し尽くすとは限らない。
`k <= 2` なら候補条件は次数だけで、低次数頂点が残れば必ず処理される。
低次数頂点が一つもない残余グラフには幅以内で最初に消去できる頂点がない。

残余成分は高々64頂点ならビット集合で探索する。
欠辺の少ない候補を先に試すが、失敗した場合は他の候補にも進む。
候補2頂点が互いを除いて同じ近傍を持つとき、その交換は残余グラフの対称性なので
一方の分岐を省ける。
フィル後の辺の有無は「元の成分内で、既に消去した頂点だけを内部に持つ経路があるか」で
決まるため、不可能と証明できた残存頂点集合を失敗状態として再利用できる。

バッグからは、残存近傍のうち次に消去される頂点を親にする。
残存近傍はフィルでクリークになるため、子バッグの自分以外の頂点は
親バッグにも含まれる。これで各頂点を含むバッグが連結になる。

## 計算量と実測

検索を除く時間は保守的に `O((m+n(1+k^3)) log n)`、
メモリは元の辺・フィル辺・バッグを含めて `O(m+n(k+1))`。
残余成分サイズは64以下に限定する。全成分で実際に展開した状態数を `S` とすると、
固定長ビット集合上の追加時間は `O(S log S)`、
追加メモリは失敗メモを含めて `O(S)`、深さ64以下のスタックは定数。状態数が1以下なら追加時間・領域も定数。
予算を大きくしても指数的な探索を避けられるとは限らない。

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、各3回の中央値。
時間は解探索のみ、ピークRSSには入力生成と結果確認も含む。

| 入力 | 指定幅と結果 | 展開数 | 時間 |
| --- | --- | ---: | ---: |
| 20万頂点のランダムな2-tree（約40万辺、番号をシャッフル） | 2、成功 | 0 | 623 ms（約58.5 MiB） |
| 20万頂点の4-treeから一部の辺を削除（約70万辺） | 4、残余成分が大きく未判定 | 0 | 1.91 s（約88.3 MiB） |
| 36頂点109辺の partial 4-tree | 4、成功（単純な最小フィル貪欲法は幅5） | 12 | 0.046 ms |
| 8×8 格子 | 8、成功 | 1,929 | 1.21 ms |
| 6×8 格子 | 5、予算切れで未判定 | 100,000 | 75.5 ms |

Library Checker の幅2専用問題では公式生成24ケースを
ローカルの公式チェッカーで確認した（チェッカーの再帰にスタック128 MiBを確保）。
これは幅2のみの検証で、オンラインジャッジへの提出は行っていない。
