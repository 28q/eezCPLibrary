---
title: 重み合計を三チームで揃える最少移籍数
documentation_of: ../../daily/algorithm/BalancedThreeTeamTransfers.hpp
---

各人の元チームと非負整数の強さが与えられる。一人を他チームへ動かす費用を 1 として、三チームの強さの総和を等しくする最少移籍人数を求める。

## API

`eez::daily::balanced_three_team_transfers(roster)`

最少移籍人数。不可能なら nullopt。 元チームは 0,1,2。実装する目標の一チーム合計は 2000 以下。上限超過は不可能とは区別し length_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1)^2)$ 時間、$O((S+1)^2)$ 空間。$S$ は目標チーム和。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedThreeTeamTransfers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(balanced_three_team_transfers({ {0,1},{0,1},{1,1} })==1);
}
~~~

## 成立する理由

全強さが 3 で割れなければ不可能。最初の二チームの途中合計を状態にすれば、三番目は処理済み総和との差で一意に決まる。各人を三通りに配属し、元と異なるときだけ費用を足す。

**関連問題：** [ABC375E](https://atcoder.jp/contests/abc375/tasks/abc375_e)
