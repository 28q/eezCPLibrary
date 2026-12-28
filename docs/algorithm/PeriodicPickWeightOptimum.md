---
title: 周期的な取得倍率で部分列スコアを最大化する
documentation_of: ../../daily/algorithm/PeriodicPickWeightOptimum.hpp
---

整数列から一部を順に選ぶ。選んだ回数に応じて指定の重み列を周期的に掛けた総和を最大にする。

## API

`eez::daily::periodic_pick_weight_optimum(a,w)`

最大 score と選んだ indices。未選択スコア0を許す。 重み列は非空。負値も可。64ビット保証のため $N\max|w_i|\le 2^{31}$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 周期 $K$ に対し $O(NK)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPickWeightOptimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=periodic_pick_weight_optimum({1,2,3},{1,2}); assert(q.score==8);
}
~~~

## 成立する理由

各時点で次に使う重みの位相だけを状態にし、次の項を捨てるか採って位相を進める。有限の最大値を残すので、その後は劣る経路を捨ててよい。遷移を逆にたどり添字を返す。

**関連問題：** [ABC369D](https://atcoder.jp/contests/abc369/tasks/abc369_d)
