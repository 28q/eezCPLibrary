---
title: 指定区間に含まれる全ての連続部分列の和を合計する
documentation_of: ../../daily/algorithm/ContainedSubarrayTotal.hpp
---

静的な整数列と添字の半開区間が与えられる。指定区間に丸ごと含まれる各非空連続部分列の要素和をすべて足す。

## API

`eez::daily::ContainedSubarrayTotal(a)`

total(l,r) は区間内の総和を int64 で返す。空区間では0。 全出力が符号付き64ビットに収まる十分条件 $\max|a_i|\binom{N+2}{3}\le 2^{63}-1$ を検査。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、各照会 $O(1)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedSubarrayTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ContainedSubarrayTotal t({2,-1,3}); assert(t.total(0,3)==11 && t.total(1,1)==0);
}
~~~

## 成立する理由

位置 i は (i−l+1)(r−i) 回数えられる。この係数を i の二次式に展開し、重み 1, i, i² の三つの接頭和で計算する。中間値は符号なし64ビットの剰余で扱い、最終値は保証された符号付き値に戻す。

**関連問題：** [ABC423E](https://atcoder.jp/contests/abc423/tasks/abc423_e)
