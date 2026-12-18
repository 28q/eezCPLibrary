---
title: 3次元の累積重み
documentation_of: ../../daily/algorithm/OfflineDominance3D.hpp
---

重み付き点と照会点に対して、各座標が対応する照会座標以下である点の重みの和を求める。

## API

- `offline_dominance_3d(points,queries)`：重み付き点を `{ {x,y,z}, weight }`、照会を `{x,y,z}` で指定する。
- 照会 $(X,Y,Z)$ には $x\leq X,\ y\leq Y,\ z\leq Z$ をすべて満たす点の重みを合計する。同じ座標に複数の点を置ける。負の重みも扱う。
- 元の照会順で回答を返す。

## 制約（適用条件）

- 座標は符号付き64ビット。任意の点の部分集合の重みの和は符号付き64ビットに収まるとする。
- 点と照会の合計数 $T\geq2$ で時間 $O(T\log^2 T)$、空間 $O(T)$。
