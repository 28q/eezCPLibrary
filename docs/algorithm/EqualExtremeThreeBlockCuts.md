---
title: 左右の最大値と中央の最小値が揃う三分割を列挙する
documentation_of: ../../daily/algorithm/EqualExtremeThreeBlockCuts.hpp
---

整数列を空でない三つの連続区間に切る。左と右の最大値が中央の最小値と等しくなる全ての切り方を、圧縮して求める。

## API

`eez::daily::equal_extreme_three_block_cuts(a)`

各候補は一つ目の切断端 $l$ と、二つ目の切断端の半開範囲 $[r_0,r_1)$。切り方の総数も返す。 切断位置は 0 始まりの半開区間の境界。空の範囲は返さない。値は任意の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualExtremeThreeBlockCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=equal_extreme_three_block_cuts({2,2,2,2}); assert(p.count==3 && p.ranges.size()==2);
}
~~~

## 成立する理由

左の切断を固定し、その最大値を $p$ とする。中央が初めて $p$ 以下を含む点と、初めて $p$ 未満を含む点を区間最小木で求めれば、中央最小が $p$ の切断範囲が定まる。右区間最大が $p$ になる連続範囲と交差させる。

**関連問題：** [CF1454F](https://codeforces.com/problemset/problem/1454/F)
