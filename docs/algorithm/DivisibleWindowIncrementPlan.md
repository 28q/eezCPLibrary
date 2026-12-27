---
title: 全固定長窓の和を法の倍数にする最少加算を求める
documentation_of: ../../daily/algorithm/DivisibleWindowIncrementPlan.hpp
---

整数列の任意の要素を 1 ずつ増やす。長さ $L$ の全連続区間の和が $M$ の倍数となる最少加算回数を求める。

## API

`eez::daily::divisible_window_increment_plan(values,l,m)`

最少回数と、添字を $L$ で割った各余りに対応する完成値の剰余を返す。 $1\le L\le N$、$M>0$。入力は負でもよく、加算のみ。全要素を同値にする問題ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM+LM^2)$ 時間、$O(LM)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DivisibleWindowIncrementPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=divisible_window_increment_plan({1,2,1},2,3); assert(q.moves==0);
}
~~~

## 成立する理由

隣り合う窓和の差から、添字が $L$ 離れた値の剰余は一致する必要がある。各添字類で最終剰余ごとの加算数を求め、その代表剰余の和が 0 になるように DP する。この二条件は十分でもある。

**関連問題：** [ABC419E](https://atcoder.jp/contests/abc419/tasks/abc419_e)
