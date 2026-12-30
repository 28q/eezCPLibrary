---
title: 各位置の指定幅の整数倍で狭義増加列を作る最小加減算回数
documentation_of: ../../daily/algorithm/StrictlySortedMultiples.hpp
---

位置 $i$ は 0 から始まり、一手でその値を $a_i$ だけ増減できる。狭義増加列を作る最小総手数と各位置の符号付き手数を求める。

## API

`eez::daily::strictly_sorted_multiples(steps)`

最小総手数と倍数係数列。係数が負なら減算。 各一歩幅は正の int。非正なら `invalid_argument`。最小手数が `int64_t` に収まらない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/StrictlySortedMultiples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=strictly_sorted_multiples({3,1,2}); assert(p.steps==2 && p.multiplier.size()==3);
}
~~~

## 成立する理由

最適解には 0 を含むものがある。含まないなら符号の境目の最も 0 に近い側の値を 0 にしても狭義順序を保ち手数が減る。0 の位置を固定すれば左右は独立で、外側へ一つ増やすごとに条件を満たす最小絶対値の倍数を選ぶのが最善。

**関連問題：** [CF1667A](https://codeforces.com/problemset/problem/1667/A)
