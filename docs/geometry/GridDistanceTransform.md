---
title: グリッドのユークリッド距離変換
documentation_of: ../../daily/geometry/GridDistanceTransform.hpp
---

印付きのマスを含む長方形グリッドに対して、各マスから最も近い印付きマスと平方ユークリッド距離を求める。

## API

- `grid_euclidean_distance_transform(feature)`：同じ大きさの二次元配列。
  各要素は `{distance_squared, row, column}`、同距離なら行・列の辞書順で最小の座標。
  印が一つもなければ三つの値が全て `-1`。

`feature` は `vector<vector<bool>>` で、`true` が印。各辺は $10^9$ 以下。座標と距離は符号付き64ビット整数。

時間 $O(H+HW)$、出力を除く追加領域は $O(H)$。
各行で水平最近点を計算し、各列で二次関数の下包絡線を構築して垂直方向を加える。
