---
title: 独立な離散一様分布の部分集合和が指定値になる確率
documentation_of: ../../daily/algorithm/DiceSubsetTargetProbability.hpp
---

面数の異なる公平なサイコロを独立に振る。出目の部分集合で指定した総和を作れる確率を求める。作り方が複数でもその出目列は一度だけ数える。

## API

`eez::daily::dice_subset_target_probability(faces,target)`

確率を 998244353 上で返す。空部分集合を許すので目標 0 の確率は 1。 面数は正の int で法の倍数でない。目標は 0 以上 18 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(T+1)2^T)$ 時間、$O(2^T)$ 空間（$T$ は目標）。

## 使用例

~~~cpp
#include "daily/algorithm/DiceSubsetTargetProbability.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dice_subset_target_probability({2,2},2)==1);
}
~~~

## 成立する理由

目標以下で実現できる正の総和を一つのビット集合にまとめる。次の出目ごとに集合を更新して確率を合流させるので、同じ出目列で複数の作り方があっても重複計上しない。目標を超える面は同じ遷移にまとめる。

**関連問題：** [ABC310F](https://atcoder.jp/contests/abc310/tasks/abc310_f)
