---
title: 両端削除順による指定重み付き取得値の総和最大化
documentation_of: ../../daily/algorithm/TimedMultipliersEndPicks.hpp
---

整数列の左右いずれかの端を一つずつ取り除く。第 $i$ 手に取る値と指定倍率 $W_i$ の積を得点とし、全倍率を使う最大得点を求める。

## API

`eez::daily::timed_multipliers_end_picks(a, weights)`

最大得点。端のどちらを選ぶかは各時刻に変えられる。 倍率数が列長を超える場合は `invalid_argument`。各手の得点と全候補の途中得点が `int64_t` に収まらない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 個の倍率に対して時間 $O(M^2)$、領域 $O(M)$。

## 使用例

~~~cpp
#include "daily/algorithm/TimedMultipliersEndPicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(timed_multipliers_end_picks({1,2,3},{3,2,1})==14);
}
~~~

## 成立する理由

処理時刻と、ここまでに左端から取った個数を決めると、右端から取った個数も残る左右端も決まる。最後からこの二選択を比較すればよく、一層の配列を左から上書きできる。

**関連問題：** [LC1770](https://leetcode.com/problems/maximum-score-from-performing-multiplication-operations/)
