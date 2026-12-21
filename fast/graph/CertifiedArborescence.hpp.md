---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/certified_arborescence.cpp
    title: tests/certified_arborescence.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-directed-mst.test.cpp
    title: verify/verify-yosupo-graph/yosupo-directed-mst.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/CertifiedArborescence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CertifiedArborescence.hpp
  bundledCode: "#line 2 \"fast/graph/CertifiedArborescence.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/CertifiedArborescence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::arborescence\
    \ {\nusing Wide = __int128_t;\nstruct Edge { int from,to; long long cost; };\n\
    struct Result {\n    bool feasible;\n    Wide cost;\n    std::vector<int> incoming,\
    \ parent;\n    std::vector<Wide> price;\n    std::vector<int> blocked;\n};\n\n\
    namespace detail {\nstruct Heap {\n    struct Node { Wide key = 0, shift = 0;\
    \ int l = 0, r = 0, rank = 0; };\n    std::vector<Node> a;\n    explicit Heap(std::size_t\
    \ m): a(m+1) {}\n    void add(int v,Wide change) {\n        if (v) { a[v].key\
    \ += change; a[v].shift += change; }\n    }\n    void push(int v) {\n        add(a[v].l,a[v].shift);\n\
    \        add(a[v].r,a[v].shift);\n        a[v].shift = 0;\n    }\n    int meld(int\
    \ x,int y) {\n        if (!x || !y) return x ? x : y;\n        if (a[x].key >\
    \ a[y].key || (a[x].key == a[y].key && x > y))\n            std::swap(x,y);\n\
    \        push(x);\n        auto& t = a[x];\n        t.r = meld(t.r,y);\n     \
    \   if (a[t.l].rank < a[t.r].rank) std::swap(t.l,t.r);\n        t.rank = a[t.r].rank+1;\n\
    \        return x;\n    }\n    int pop(int x) {\n        push(x);\n        return\
    \ meld(a[x].l,a[x].r);\n    }\n};\n\n// Original vertices use union-by-size. A\
    \ representative records the\n// current node of the laminar contraction forest,\
    \ not its DSU index.\nstruct Components {\n    std::vector<int> p, owner, rep;\n\
    \    explicit Components(int n): p(n,-1), owner(n), rep(2*n) {\n        for (int\
    \ v = 0; v < n; ++v) owner[v] = rep[v] = v;\n    }\n    int current(int x) {\n\
    \        while (p[x] >= 0) {\n            if (p[p[x]] >= 0) p[x] = p[p[x]];\n\
    \            x = p[x];\n        }\n        return owner[x];\n    }\n    void unite(int\
    \ node,int child,bool first) {\n        int b = rep[child];\n        if (!first)\
    \ {\n            int a = rep[node];\n            if (p[b] > p[a]) std::swap(a,b);\n\
    \            p[b] += p[a];\n            p[a] = b;\n        }\n        rep[node]\
    \ = b;\n        owner[b] = node;\n    }\n};\n} // namespace detail\n\n// Out-arborescence\
    \ rooted at root. Loops and edges to root are ignored,\n// including in the dual\
    \ certificate. Internal IDs represent contracted cycles.\ninline Result solve(int\
    \ n,int root,const std::vector<Edge>& edges) {\n    if (n <= 0) throw std::invalid_argument(\"\
    empty graph\");\n    if (root < 0 || root >= n) throw std::out_of_range(\"root\"\
    );\n    if (n > std::numeric_limits<int>::max()/2 ||\n        edges.size() >=\
    \ std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    graph too large\");\n\n    detail::Heap pq(edges.size());\n    detail::Components\
    \ dsu(n);\n    std::vector<int> heap(2*n), parent(2*n,-1), pick(2*n,-1);\n   \
    \ std::vector<int> head(2*n,-1), next(2*n,-1), size(2*n), seen(2*n);\n    std::vector<Wide>\
    \ price(2*n);\n    for (int v = 0; v < n; ++v) size[v] = 1;\n    for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n        auto [u,v,w] = edges[i];\n       \
    \ if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"edge endpoint\"\
    );\n        if (u == v || v == root) continue;\n        pq.a[i+1].key = w;\n \
    \       pq.a[i+1].rank = 1;\n        heap[v] = pq.meld(heap[v],i+1);\n    }\n\n\
    \    seen[root] = -1;\n    int count = n;\n    std::vector<int> path;\n    for\
    \ (int start = 0; start < n; ++start) {\n        int v = dsu.current(start);\n\
    \        path.clear();\n        while (!seen[v]) {\n            path.push_back(v);\n\
    \            seen[v] = start+1;\n            // Each discarded arc is permanently\
    \ internal to a contraction.\n            int h = heap[v];\n            while\
    \ (h && dsu.current(edges[h-1].from) == v) h = pq.pop(h);\n            if (!h)\
    \ {\n                std::vector<int> blocked;\n                for (int x = 0;\
    \ x < n; ++x)\n                    if (dsu.current(x) == v) blocked.push_back(x);\n\
    \                return {false,0,{},{},{},std::move(blocked)};\n            }\n\
    \            pick[v] = h-1;\n            price[v] = pq.a[h].key;\n           \
    \ heap[v] = pq.pop(h);\n            pq.add(heap[v],-price[v]);\n            int\
    \ u = dsu.current(edges[h-1].from);\n            if (seen[u] != start+1) {\n \
    \               v = u;\n                continue;\n            }\n           \
    \ // The selected incoming arcs close a cycle on the path suffix.\n          \
    \  int c = count++;\n            while (true) {\n                int x = path.back();\n\
    \                path.pop_back();\n                dsu.unite(c,x,head[c] < 0);\n\
    \                parent[x] = c;\n                next[x] = head[c];\n        \
    \        head[c] = x;\n                size[c] += size[x];\n                heap[c]\
    \ = pq.meld(heap[c],heap[x]);\n                if (x == u) break;\n          \
    \  }\n            v = c;\n        }\n    }\n\n    // Number each tree's leaves\
    \ consecutively. The incoming arc of a cycle\n    // replaces precisely the selected\
    \ arc at the child containing its target.\n    std::vector<int> lo(count);\n \
    \   for (int x = count-1; x >= n; --x) {\n        int pos = lo[x];\n        for\
    \ (int y = head[x]; y >= 0; y = next[y]) {\n            lo[y] = pos;\n       \
    \     pos += size[y];\n        }\n    }\n    for (int x = count-1; x >= n; --x)\
    \ {\n        int target = lo[edges[pick[x]].to];\n        for (int y = head[x];\
    \ y >= 0; y = next[y])\n            if (lo[y] <= target && target < lo[y]+size[y])\
    \ {\n                pick[y] = pick[x];\n                break;\n            }\n\
    \    }\n    pick.resize(n);\n    parent.resize(count);\n    price.resize(count);\n\
    \    Wide cost = 0;\n    for (int id : pick) if (id >= 0) cost += edges[id].cost;\n\
    \    return {true,cost,std::move(pick),std::move(parent),std::move(price),{}};\n\
    }\n} // namespace eez::fast::arborescence\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CertifiedArborescence.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/CertifiedArborescence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::arborescence\
    \ {\nusing Wide = __int128_t;\nstruct Edge { int from,to; long long cost; };\n\
    struct Result {\n    bool feasible;\n    Wide cost;\n    std::vector<int> incoming,\
    \ parent;\n    std::vector<Wide> price;\n    std::vector<int> blocked;\n};\n\n\
    namespace detail {\nstruct Heap {\n    struct Node { Wide key = 0, shift = 0;\
    \ int l = 0, r = 0, rank = 0; };\n    std::vector<Node> a;\n    explicit Heap(std::size_t\
    \ m): a(m+1) {}\n    void add(int v,Wide change) {\n        if (v) { a[v].key\
    \ += change; a[v].shift += change; }\n    }\n    void push(int v) {\n        add(a[v].l,a[v].shift);\n\
    \        add(a[v].r,a[v].shift);\n        a[v].shift = 0;\n    }\n    int meld(int\
    \ x,int y) {\n        if (!x || !y) return x ? x : y;\n        if (a[x].key >\
    \ a[y].key || (a[x].key == a[y].key && x > y))\n            std::swap(x,y);\n\
    \        push(x);\n        auto& t = a[x];\n        t.r = meld(t.r,y);\n     \
    \   if (a[t.l].rank < a[t.r].rank) std::swap(t.l,t.r);\n        t.rank = a[t.r].rank+1;\n\
    \        return x;\n    }\n    int pop(int x) {\n        push(x);\n        return\
    \ meld(a[x].l,a[x].r);\n    }\n};\n\n// Original vertices use union-by-size. A\
    \ representative records the\n// current node of the laminar contraction forest,\
    \ not its DSU index.\nstruct Components {\n    std::vector<int> p, owner, rep;\n\
    \    explicit Components(int n): p(n,-1), owner(n), rep(2*n) {\n        for (int\
    \ v = 0; v < n; ++v) owner[v] = rep[v] = v;\n    }\n    int current(int x) {\n\
    \        while (p[x] >= 0) {\n            if (p[p[x]] >= 0) p[x] = p[p[x]];\n\
    \            x = p[x];\n        }\n        return owner[x];\n    }\n    void unite(int\
    \ node,int child,bool first) {\n        int b = rep[child];\n        if (!first)\
    \ {\n            int a = rep[node];\n            if (p[b] > p[a]) std::swap(a,b);\n\
    \            p[b] += p[a];\n            p[a] = b;\n        }\n        rep[node]\
    \ = b;\n        owner[b] = node;\n    }\n};\n} // namespace detail\n\n// Out-arborescence\
    \ rooted at root. Loops and edges to root are ignored,\n// including in the dual\
    \ certificate. Internal IDs represent contracted cycles.\ninline Result solve(int\
    \ n,int root,const std::vector<Edge>& edges) {\n    if (n <= 0) throw std::invalid_argument(\"\
    empty graph\");\n    if (root < 0 || root >= n) throw std::out_of_range(\"root\"\
    );\n    if (n > std::numeric_limits<int>::max()/2 ||\n        edges.size() >=\
    \ std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    graph too large\");\n\n    detail::Heap pq(edges.size());\n    detail::Components\
    \ dsu(n);\n    std::vector<int> heap(2*n), parent(2*n,-1), pick(2*n,-1);\n   \
    \ std::vector<int> head(2*n,-1), next(2*n,-1), size(2*n), seen(2*n);\n    std::vector<Wide>\
    \ price(2*n);\n    for (int v = 0; v < n; ++v) size[v] = 1;\n    for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n        auto [u,v,w] = edges[i];\n       \
    \ if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"edge endpoint\"\
    );\n        if (u == v || v == root) continue;\n        pq.a[i+1].key = w;\n \
    \       pq.a[i+1].rank = 1;\n        heap[v] = pq.meld(heap[v],i+1);\n    }\n\n\
    \    seen[root] = -1;\n    int count = n;\n    std::vector<int> path;\n    for\
    \ (int start = 0; start < n; ++start) {\n        int v = dsu.current(start);\n\
    \        path.clear();\n        while (!seen[v]) {\n            path.push_back(v);\n\
    \            seen[v] = start+1;\n            // Each discarded arc is permanently\
    \ internal to a contraction.\n            int h = heap[v];\n            while\
    \ (h && dsu.current(edges[h-1].from) == v) h = pq.pop(h);\n            if (!h)\
    \ {\n                std::vector<int> blocked;\n                for (int x = 0;\
    \ x < n; ++x)\n                    if (dsu.current(x) == v) blocked.push_back(x);\n\
    \                return {false,0,{},{},{},std::move(blocked)};\n            }\n\
    \            pick[v] = h-1;\n            price[v] = pq.a[h].key;\n           \
    \ heap[v] = pq.pop(h);\n            pq.add(heap[v],-price[v]);\n            int\
    \ u = dsu.current(edges[h-1].from);\n            if (seen[u] != start+1) {\n \
    \               v = u;\n                continue;\n            }\n           \
    \ // The selected incoming arcs close a cycle on the path suffix.\n          \
    \  int c = count++;\n            while (true) {\n                int x = path.back();\n\
    \                path.pop_back();\n                dsu.unite(c,x,head[c] < 0);\n\
    \                parent[x] = c;\n                next[x] = head[c];\n        \
    \        head[c] = x;\n                size[c] += size[x];\n                heap[c]\
    \ = pq.meld(heap[c],heap[x]);\n                if (x == u) break;\n          \
    \  }\n            v = c;\n        }\n    }\n\n    // Number each tree's leaves\
    \ consecutively. The incoming arc of a cycle\n    // replaces precisely the selected\
    \ arc at the child containing its target.\n    std::vector<int> lo(count);\n \
    \   for (int x = count-1; x >= n; --x) {\n        int pos = lo[x];\n        for\
    \ (int y = head[x]; y >= 0; y = next[y]) {\n            lo[y] = pos;\n       \
    \     pos += size[y];\n        }\n    }\n    for (int x = count-1; x >= n; --x)\
    \ {\n        int target = lo[edges[pick[x]].to];\n        for (int y = head[x];\
    \ y >= 0; y = next[y])\n            if (lo[y] <= target && target < lo[y]+size[y])\
    \ {\n                pick[y] = pick[x];\n                break;\n            }\n\
    \    }\n    pick.resize(n);\n    parent.resize(count);\n    price.resize(count);\n\
    \    Wide cost = 0;\n    for (int id : pick) if (id >= 0) cost += edges[id].cost;\n\
    \    return {true,cost,std::move(pick),std::move(parent),std::move(price),{}};\n\
    }\n} // namespace eez::fast::arborescence\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/CertifiedArborescence.hpp
  requiredBy:
  - tests/certified_arborescence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-directed-mst.test.cpp
documentation_of: fast/graph/CertifiedArborescence.hpp
layout: document
title: "\u6700\u9069\u6027\u8A3C\u660E\u4ED8\u304D\u6709\u5411\u6700\u5C0F\u5168\u57DF\
  \u6728"
---

指定した根から全頂点へ到達する外向き有向全域木のうち、
辺コストの和が最小のものを求める。同時に最適性を示す双対証明、
解がなければ根から入れない頂点集合を返す。
辺は負のコスト・平行辺を許す。

## API

`#include "fast/graph/CertifiedArborescence.hpp"`、
名前空間は `eez::fast::arborescence`。

- `solve(int n, int root, const std::vector<Edge>& edges)`:
  `Edge{from,to,cost}` は向き付き辺で、コストは符号付き64ビット。
  頂点は0始まり、辺のIDは入力順。自己ループと根に入る辺は無視し、
  双対制約の対象にも含めない。
- `Result::feasible` が真なら、`cost` は最適値（`Wide = __int128_t`）、
  `incoming[v]` は選ばれた入辺ID（根だけ `-1`）。
  同値の別解の中で辞書順最小とは限らない。
- `parent, price` は同じ長さの縮約森と双対価格。
  最初の `n` ノードは各頂点の単集合で、それ以降は縮約した集合。
  `parent[x]` は親ノード番号、森の根は `-1`。
  親番号は子より大きい。集合は元頂点の子孫の集合で表す。
- 解がない場合、`blocked` は空でなく、指定根を含まず、
  補集合からその中へ入る辺が存在しない。このとき `cost=0`、
  `incoming,parent,price` は空。解があるときは `blocked` が空。

`n <= 0` は `std::invalid_argument`、根・辺端点の範囲外は
`std::out_of_range`、`n > INT_MAX/2` または辺数が `INT_MAX` 以上なら
`std::length_error`。

```cpp
#include "fast/graph/CertifiedArborescence.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::fast::arborescence;
    std::vector<Edge> e{ {0,1,5}, {0,2,7}, {1,2,1}, {2,1,2} };
    auto d = solve(3,0,e);
    assert(d.feasible && d.cost == 6);
    assert(d.incoming[1] == 0 && d.incoming[2] == 2);
    auto bad = solve(3,0,std::vector<Edge>{ {1,2,-1}, {2,1,-1} });
    assert(!bad.feasible && !bad.blocked.empty());
}
```

## 仕組みと証明

Edmonds のサイクル縮約を行う。各現成分について外から入る辺の
最小残余コストをその成分の価格とし、その値だけ全入辺を調整する。
選択した入辺をたどって閉路ができたら、閉路の現成分を一つに縮約し、
入辺ヒープを併合する。縮約済みの成分内に留まる辺は不要になった時点で捨てる。
見つからない場合、保持する元頂点集合が `blocked` となる。
それ以前に選択してヒープから抜いた辺はこの集合に縮約された閉路の内側にあり、
補集合からの入辺を失っているわけではない。

縮約集合は互いに包含または非交差で、森をなす。
縮約した集合に入った最終辺が到着する子の入辺だけを差し替え、
他の子には縮約前に選んだ入辺を残す。逆順に展開すれば根付き全域木を復元できる。

辺 `u->v` の双対使用量は、`v` を含み `u` を含まない縮約森の
ノード価格の和。この和は、無視する辺を除き元の辺コスト以下で、
選ばれた辺では等しい。単集合の価格は負でもよく、根の価格は0。
縮約でできた非単集合の価格は非負になる。
根付き全域木は各非根単集合にちょうど1回入り、根を含まない
縮約集合にも最低1回は入る。従って全価格の和はどの全域木の
コスト以下。返した木は全価格の和に一致するので最適である。
検証するときは、縮約森で両端の最小共通祖先までの価格接頭和を
比較すれば辺ごとの制約を調べられる。

## 計算量と数値範囲

頂点数 `n`、辺数 `m` として時間 `O((n+m)log m)`、
領域 `O(n+m)`。縮約候補は高々 `2n-1`、
各辺はヒープから高々1回取り出す。左偏木ヒープの併合で対数時間、
縮約の頂点管理は Union-Find。深い縮約森の復元は反復で行う。

総コストは高々 `n-1` 個の符号付き64ビット値の和。
単集合の価格は64ビット入力の範囲内で、最初の調整で残った
外部入辺の残余コストは非負かつ `2^64` 未満。
非負の縮約価格を引く調整はこの上界を増やさない。
遅延差分や価格の中間和を含め、各辺・ノードに高々 `O(n)` 回の
調整しかないので符号付き128ビットに余裕を持って収まる。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、各3シード中央値。
比較側は各縮約で全辺を走査し直す Edmonds。
以下の時間は検証を除き、本実装は双対証明と証人の構築を含む。

| 入力 | 回数 | 本実装 | 全辺再走査 |
| --- | ---: | ---: | ---: |
| 2,000頂点、DAG、7,999辺 | 80 | 11.4 ms | 3.82 ms |
| 2,500頂点、ランダム、9,999辺 | 8 | 6.65 ms | 61.2 ms |
| 4,500頂点、縮約が深く入れ子、8,997辺 | 3 | 4.31 ms | 288 ms |
| 20万頂点、入れ子、399,997辺 | 1 | 0.168 s（約47.3 MiB） | 未計測 |
| 20万頂点、DAG、799,999辺 | 1 | 0.133 s（約71.0 MiB） | 未計測 |
| 20万頂点、根が孤立、799,998辺 | 1 | 0.982 s | 未計測 |

DAGでは縮約がなく単純法が速い。ランダム例も縮約回数に依存し、
全辺再走査が速いシードもあった。入れ子の例は4,499回の再走査を
強制する。大規模例は独立に全辺の双対不等式または入辺なしの
実行不能証明を確認した。

Library Checker の `directedmst` の公式生成12ケースを
ローカルで公式チェッカーに照合した。双対価格と実行不能集合は
別途独立に検証した。オンライン提出は行っていない。
