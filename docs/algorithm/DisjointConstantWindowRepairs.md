---
title: 指定幅の非交差区間をそれぞれ一定値にする最少変更量を求める
documentation_of: ../../daily/algorithm/DisjointConstantWindowRepairs.hpp
---

整数列から長さ $W$ の交わらない区間を $K$ 本選ぶ。それぞれを一定値にするための単位加減算の回数を最小化する。

## API

`eez::daily::disjoint_constant_window_repairs(a,width,k)`

最少 cost と、各選択の (start,value) を返す。不可能な本数なら nullopt。 区間ごとに異なる値を選べる。点の再使用は不可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 座標64ビット固定で $O(N+NK)$ 時間、復元込みで $O(N+NK)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DisjointConstantWindowRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=disjoint_constant_window_repairs({1,4,4,9},2,1); assert(q && q->cost==0 && q->start_value.front().first==1);
}
~~~

## 成立する理由

固定窓内の最適修正値は中央値。既存の重み付き順位木を窓に合わせて動かし費用を得る。本数別DPでは末尾の位置を使わない場合と、直前 W 個を1本にする場合を比較する。

**関連問題：** [LC3505](https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/)
