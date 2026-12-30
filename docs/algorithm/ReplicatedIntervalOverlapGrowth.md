---
title: 同じ区間対を N 組用意し共通区間長の和を増やす最小端点移動費用
documentation_of: ../../daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp
---

同じ二つの区間を $N$ 組用意する。単位費用で選んだ一区間の片端を一だけ外へ伸ばし、対応ペアごとの共通長の合計を $K$ 以上にする最少費用を求める。

## API

`eez::daily::replicated_interval_overlap_growth(copies,l1,r1,l2,r2,k)`

必要な最少費用。長さは幾何学的な差で、共通端点だけの長さは零。 複製数は正の int、端点は int、$K$ は非負 int64_t。答えが int64_t に入らなければ overflow_error。

**計算量：** $O(1)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(replicated_interval_overlap_growth(2,0,1,3,4,2)==4);
}
~~~

## 成立する理由

未接触の組には接触までの距離を最初に払う。接触後は二つの外端の間を使い切るまで共通長の単価一、それを越すと二。使用組数を決めた総費用は折れ線になるため、一組・全組と単価一の供給が需要に届く境界を調べればよい。

**関連問題：** [CF1389D](https://codeforces.com/contest/1389/problem/D)
