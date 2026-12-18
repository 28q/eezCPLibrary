---
title: 登録済み長方形の加算と格子点のオンライン総和
documentation_of: ../../daily/data-structure/RegisteredRectangleAddSum.hpp
---

更新に使う長方形の集合が与えられる。更新はその長方形内の全格子点への加算で、照会は任意の長方形内の格子点の値の総和を求める。

## API

- `RegisteredRectangleAddSum<T>(rectangles)`：更新に使う半開長方形を前登録。初期値は全て $0$。
- `add(rect,value)`：登録長方形の各格子点に値を加算。未登録なら変更なしで `false`。
- `sum(rect)`：照会領域の総和。`prefix(x,y)`：境界未満の格子点の総和。照会境界の登録は不要。
- `Rectangle{left,bottom,right,top}`：$[left,right)\times[bottom,top)$。空領域の更新は何もしない。

座標型は `long long`。$T$ は座標から変換できる可換環で、全中間値がその型で表せること。剰余型も使える。
疎な既存点だけでなく、範囲内の全格子点に加算される。
更新・照会の並べ替えは不要。更新には四つの境界が登録済みの長方形と一致するものだけを使う。

## 計算量

登録長方形数 $P$。前計算・領域 $O(P\log P)$、更新と照会 $O(\log^2 P)$（各対数は最低 $1$）。
