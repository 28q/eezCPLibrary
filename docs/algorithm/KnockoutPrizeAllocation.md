---
title: 完全二分トーナメントの選手・勝利数別重みの最大総和
documentation_of: ../../daily/algorithm/KnockoutPrizeAllocation.hpp
---

葉の順序が固定された完全二分トーナメントで、各節点は左右の子の選択の一方を選ぶ。葉ごとの勝利回数別の重みが与えられるとき、全葉の重み和を最大化する。

## API

`eez::daily::knockout_prize_allocation(prizes)`

各選手を優勝させた場合の最適総額と、全体最適を返す。 選手は $P=2^R$ 人。各行は勝利数 $0,\ldots,R$ の符号付き int 賞金。1 人大会も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(P\log P)$ 時間、$O(P)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/KnockoutPrizeAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=knockout_prize_allocation({ {0,3},{0,7} }); assert(q.best==7 && q.champion[0]==3);
}
~~~

## 成立する理由

各部分表で、指定選手を勝者としてまだその選手の賞金を計上しない値を持つ。二部分表を結合する際、負ける側の勝者にはその時点の勝利数の賞金を決めて最適値を一つ取ればよい。

**関連問題：** [ABC263F](https://atcoder.jp/contests/abc263/tasks/abc263_f)
