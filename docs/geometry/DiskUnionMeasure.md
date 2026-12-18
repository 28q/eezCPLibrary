---
title: 円板の和集合の面積と全境界長
documentation_of: ../../daily/geometry/DiskUnionMeasure.hpp
---

複数の円板に対して、少なくとも1枚の円板に覆われる領域の面積と境界長を求める。

## API

- `disk_union_measure(circles)`：`area, perimeter` を `long double` で返す。境界長は外周と穴の境界を含む。
- `Circle{center,radius}` は `CircleIntersection.hpp` の型。有限な中心座標の絶対値と非負半径は $10^{12}$ 以下。半径0の円板は無視する。同じ円板の重複は一枚分だけ。

各円周から他円板が覆う弧を除き、残る弧の Green の公式への寄与を集計する。
円板数 $N$ に対して時間 $O(N^2\log(N+1))$、領域 $O(N)$。丸め誤差を含み、ほぼ接する円板や極端な半径差を厳密には扱わない。

## 適用例

「複数の基地局の円形サービス範囲を合わせた面積と、空白地帯も含む境界の長さを求める」。
