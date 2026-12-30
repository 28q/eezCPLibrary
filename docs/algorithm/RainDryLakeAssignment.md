---
title: 同値の連続出現間への空き位置の重複なし割当
documentation_of: ../../daily/algorithm/RainDryLakeAssignment.hpp
---

非負整数列 $A$ に対し、各正整数値の連続する二出現位置の間に、$A_i=0$ の未使用位置を一つずつ割り当てられるか判定し、割当を復元する。同じ零位置は二つの要求に使えない。

関連する一般版: [初期・最終状態指定付きの割当](LakeDrainCompletion.hpp.html)。 一般版で初期状態を全て 0、最終状態を各正整数値の出現の有無にすれば同じ可否になる。各値の最後の出現後の割当を省いてよいため。

## API

`eez::daily::rain_dry_lake_assignment(weather)`

実現する添字ごとの割当。正整数の出現位置は `-1`、未使用の零位置は `0`、使用する零位置は割当先の正整数値。不能なら `nullopt`。 列中の負数は `invalid_argument`。同じ正整数値が複数回出現してよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RainDryLakeAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rain_dry_lake_assignment({1,2,0,0,2,1}); assert(p && (*p)[2]==2 && (*p)[3]==1);
}
~~~

## 成立する理由

同値の連続出現対を区間とみなす。右端の昇順に処理し、区間内の未使用零位置のうち最小の位置を割り当てる。より後の位置を使う解との差し替えで、以後の要求に残る候補は不利にならない。

**関連問題：** [LC1488](https://leetcode.com/problems/avoid-flood-in-the-city/)
