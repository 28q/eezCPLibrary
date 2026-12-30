---
title: 完全二分木の節点区間への一括代入による最小変換費用
documentation_of: ../../daily/algorithm/DyadicLiteralRepaint.hpp
---

完全二分木の節点に対応する区間を任意色で塗りつぶし、指定の配色へ変える。 最安の費用・節点・塗る色。

## API

`eez::daily::dyadic_literal_repaint(p,q,price,cell_budget)`

長さ N は 2 の冪（空列も可）。価格は 2N 要素、根 1、葉 N+i、−1 は禁止。予算は既定 4,000,000 表セル。不能・不正は `std::nullopt`、予算超過は `std::length_error`。

**計算量：** 目標色数 $C$ として $O(N\log N+NC)$ 時間、$O(NC)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicLiteralRepaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4),q{2,2,3,3},c{0,10,1,1,7,7,7,7};
    auto a=dyadic_literal_repaint(p,q,c);
    assert(a && a->cost==2);
}
~~~

## 成立する理由

塗った後で祖先を塗ると子の以前の手は消える。非負費用なので祖先から子へ塗る形にしてよく、最終列に現れない色の塗りは不要。各節点で、祖先から引き継いだ色（または初期列のまま）ごとに、左右の最小費用和と、別の一色を一度塗って左右を解く費用を比較する。後者の最安色は引継色に依存せず全状態で再利用する。
