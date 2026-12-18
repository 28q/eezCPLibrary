---
title: 動的点集合の近傍列挙
documentation_of: ../../daily/geometry/GridNeighborhood.hpp
---

追加・削除される整数点集合に対して、問い合わせ点から指定半径以内の入力IDを求める。

## API

- `GridNeighborhood(width)`：幅 $W\in[1,2\times10^9]$ の正方セルへ分割する。
- `insert(id,p)`：整数点 $p$ を登録する。既存IDなら `false` で変更なし。同じ座標を異なるIDで登録できる。
- `erase(id)`：削除。存在しなければ `false`。 `size()` は登録点数。
- `within_radius(p,r)`：ユークリッド距離が $r$ 以下のIDを順不同で返す。 $0\le r\le W$。座標と距離を整数で比較する。

各座標は $[-10^9,10^9]$。追加・削除は平均償却 $O(1)$。問い合わせは最大9セルを見て、その候補点数を $K$ とすると平均 $O(K+1)$。候補が一つのセルに集中すると線形時間。保存領域は $O(N)$。
