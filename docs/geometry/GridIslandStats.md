---
title: グリッドの島ラベル・面積・周長・外接枠
documentation_of: ../../daily/geometry/GridIslandStats.hpp
---

真偽グリッドに対して、上下左右で連結した真の成分を識別し、それぞれの面積・周長・外接枠を求める。

## API

- `grid_island_stats(occupied)`：`labels` はマスごとの成分番号。偽のマスは `GridIslandStats::none`。成分番号は最初に現れるマスの行・列の辞書順。
- `islands[id]` は `area, perimeter, top, bottom, left, right`。面積はマス数、周長は行列外または偽のマスに面する辺の数で、穴も含む。外接枠は半開区間。

入力は長方形の `vector<vector<bool>>`。時間・領域は $O(H+HW)$。

## 適用例

「海と陸の二値地図から島に番号を振り、どの島の海岸線が最も長いかを調べる」。
