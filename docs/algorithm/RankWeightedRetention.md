---
title: 順序を保ってK個を残し採用順の重みで得点を最大化
documentation_of: ../../daily/algorithm/RankWeightedRetention.hpp
---

整数列から順序を保ってちょうど $K$ 個を残す。残した第 $j$ 要素に係数 $j$ を掛けた総和の最大値を求める。

## API

`eez::daily::rank_weighted_retention(a, k)`

得られる最大総和。$K>N$ の場合は `nullopt`。 先頭の係数は 1。負の個数は `invalid_argument`、途中の候補が 64-bit 範囲外なら `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RankWeightedRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rank_weighted_retention({5,4,-1,8},2)==21);
}
~~~

## 成立する理由

先頭から見た採用数 $j$ ごとに最大得点を持つ。新しい要素を飛ばすか、$j$ 番目に残して係数 $j$ で加算するかの二択を比較する。採用数を降順に処理することで同じ要素を二度使わない。

**関連問題：** [ABC267D](https://atcoder.jp/contests/abc267/tasks/abc267_d)
