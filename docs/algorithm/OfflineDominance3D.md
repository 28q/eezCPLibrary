---
title: 3次元の累積重み
documentation_of: ../../daily/algorithm/OfflineDominance3D.hpp
---

重み付き点と照会点に対して、各座標が対応する照会座標以下である点の重みの和を求める。

## API

- `offline_dominance_3d(points,queries)`：点は `vector<WeightedPoint3D>`、照会は `vector<Point3D>`。
  各点を `{ {x,y,z}, weight }`、照会を `{x,y,z}` で指定します。
- 照会 $(X,Y,Z)$ には $x\leq X,\ y\leq Y,\ z\leq Z$ をすべて満たす点の重みを合計する。同じ座標に複数の点を置ける。負の重みも扱う。
- 回答は `vector<long long>` で元の照会順。どの点も条件を満たさなければ $0$。
  半開の直方体照会が必要な場合は、端点の差し引きを呼び出し側で組み立てます。この関数自体は各軸の上端を含みます。

## 制約（適用条件）

座標は `int64_t`。重み和の途中計算は `long long` で、あふれを検査しません。
安全に使うには任意の点の部分集合の重み和がこの型に収まることが必要です。

## 計算量

点と照会の合計数 $T\ge2$ で時間 $O(T\log^2 T)$、空間 $O(T)$。
