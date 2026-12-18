---
title: 支配木 (DominatorTree)
documentation_of: ../../daily/graph/DominatorTree.hpp
---

有向グラフと始点に対して、各到達可能な頂点へのすべての経路が通る頂点を、支配木として求める。

## API

`std::vector<int> eez::daily::dominator_tree(const std::vector<std::vector<int>>& graph, int root)`:
各頂点の直接支配頂点を返します。始点の値は自分自身、到達不能な頂点は `-1` です。
`graph[v]` には v から出る辺の行き先を入れます。
頂点番号と `root` は 0 以上 N 未満とし、自己ループや平行辺は許します。
頂点数は `INT_MAX` 未満。有効な始点が必要なので空グラフは対象外です。
不正な始点・端点を例外で検査する API ではありません。

到達可能な頂点について、u が v を支配することと、
u が支配木上で v の祖先であることは同値です（自身も含みます）。
例えば、始点からの到達に必須となる頂点を調べるのに使えます。

## 計算量

単純版 Lengauer–Tarjan 法を使い、頂点数 $N$、辺数 $M$ について
時間 $O(N+M\log(N+1))$、領域 $O(N+M)$。
DFS と補助木のパス圧縮は反復処理で、深い入力でも再帰を使いません。
C++20 で動作し、AVX2 は不要です。
