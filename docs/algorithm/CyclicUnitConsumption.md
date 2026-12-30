---
title: 円環上の正の要素を順に単位減算する K 回後の列
documentation_of: ../../daily/algorithm/CyclicUnitConsumption.hpp
---

非負整数列を位置0から円環順に走査する。正の要素からだけ1ずつ減算し、計 K 回減算した後の列を求める。

## API

`eez::daily::cyclic_unit_consumption(a, k)`

元の順序の残量列。在庫が $K$ に満たなければ全て 0。 在庫が負なら `invalid_argument`。$K$ は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 最大在庫 $U$ として時間 $O(N\log(U+2))$、出力以外の領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicUnitConsumption.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(cyclic_unit_consumption({2,1,4},5)==std::vector<int>({0,0,2}));
}
~~~

## 成立する理由

全ての点を $h$ 周処理すると点 $i$ から $\min(a_i,h)$ 個取れる。これを合計した単調関数で、予算内の最大の完全周数を二分探索する。残りは一巡未満なので、まだ正の点だけを左から一個ずつ消費すればよい。

**関連問題：** [ABC270E](https://atcoder.jp/contests/abc270/tasks/abc270_e)
