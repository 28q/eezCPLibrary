---
title: 円板の和集合の面積と全境界長
documentation_of: ../../daily/geometry/DiskUnionMeasure.hpp
---

複数の円板に対して、少なくとも1枚の円板に覆われる領域の面積と境界長を求める。

## API

- `eez::daily::disk_union_measure(circles)`：`std::span<const Circle>` を受け取り、面積 `area` と全境界長 `perimeter` を `long double` で返す。境界長は外周と穴の境界を含む。
- `Circle{center,radius}` は `CircleIntersection.hpp` の型。中心の各座標成分は絶対値 $10^{12}$ 以下、半径は $[0,10^{12}]$。非有限値や範囲違反は `std::invalid_argument`。半径0でも入力を検査した後で無視し、正半径の入力がなければ面積・境界長とも0。同一の円板も一枚分だけを計上する。

各円周から他円板が覆う弧を除き、残る弧の Green の公式への寄与を集計する。
入力円板数 $N$ の検査に $O(N)$、正半径の円板数 $P\ge2$ で残りは $O(P^2\log P)$ 時間と $O(P)$ 領域。正半径の入力が符号付き32ビットの最大値を超えると `std::length_error`。ほぼ接する円板や極端な半径差では、丸めにより境界の分類や値がずれることがある。

## 適用例

「複数の基地局の円形サービス範囲を合わせた面積と、空白地帯も含む境界の長さを求める」。
