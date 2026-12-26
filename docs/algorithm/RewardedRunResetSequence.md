---
title: 点ごとの採用得点と連続長のボーナスで総得点を最大化
documentation_of: ../../daily/algorithm/RewardedRunResetSequence.hpp
---

各時刻に採用またはリセットを一つ選ぶ。採用するとその時刻の得点と現在の連続採用長へのボーナスを得る。リセットは無得点で連続長を 0 にする。最大得点を求める。

## API

`eez::daily::rewarded_run_reset_sequence(reward, bonus)`

最大総得点。ボーナスは各連長に達するたびに発生する。 `bonus[j-1]` は連長 $j$ のボーナス。未指定の長さは 0。負得点も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RewardedRunResetSequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(rewarded_run_reset_sequence({2,7,1,8,2,8},{0,10,1,0,5})==48);
}
~~~

## 成立する理由

次の得点は現在の連続採用長だけで決まり、それ以前の履歴は不要。採用は連長を一つ伸ばし、リセットは全ての長さの最大得点から連長 0 に移る。採用を長い状態から逆順に記録すれば一層のみで更新できる。

**関連問題：** [ABC261D](https://atcoder.jp/contests/abc261/tasks/abc261_d)
