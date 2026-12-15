---
title: 支配木 (DominatorTree)
documentation_of: ../../daily/graph/DominatorTree.hpp
---

有向グラフで、始点から頂点 v までのどの経路でも通る頂点を v の支配頂点と呼びます。
支配木は、これらの関係を到達可能な頂点の木として表します。

## API

`std::vector<int> eez::daily::dominator_tree(const std::vector<std::vector<int>>& graph, int root)`:
各頂点の直接支配頂点を返します。始点の値は自分自身、到達不能な頂点は `-1` です。
`graph[v]` には v から出る辺の行き先を入れます。
頂点番号と `root` は 0 以上 N 未満とし、自己ループや平行辺は許します。
頂点数は `INT_MAX` 未満とします。

到達可能な頂点について、u が v を支配することと、
u が支配木上で v の祖先であることは同値です（自身も含みます）。
例えば、始点からの到達に必須となる頂点を調べるのに使えます。

単純版 Lengauer–Tarjan 法を使い、頂点数 N、辺数 M について
O(N + M log(N+1)) 時間・O(N+M) 領域です。
DFS と補助木のパス圧縮は反復処理で、深い入力でも再帰を使いません。
C++20 で動作し、AVX2 は不要です。
