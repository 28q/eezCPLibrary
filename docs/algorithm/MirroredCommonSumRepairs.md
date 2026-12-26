---
title: 鏡位置の全ペアを共通和に揃える最少書換えを復元する
documentation_of: ../../daily/algorithm/MirroredCommonSumRepairs.hpp
---

偶数長列の各値は $1\ldots K$。値を同範囲の別の整数へ書き換えて、全ての鏡位置ペアの和を一致させる最少手数を求める。

## API

`eez::daily::mirrored_common_sum_repairs(a,k)`

共通の和、最少変更数、完成列。 $K$ は正の int。値域全体を列挙しない。空入力なら共通和を二とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirroredCommonSumRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mirrored_common_sum_repairs({1,2,4,3},4); assert(p.edits==1);
}
~~~

## 成立する理由

一組の目標和について二変更が常に可能。一変更で届く整数帯では費用が一減り、元の和ならさらに一減る。帯両端と一点の差分を重ね合わせ、費用最小の位置を選んで各ペアを作り直す。

**関連問題：** [CF1343D](https://codeforces.com/contest/1343/problem/D)
