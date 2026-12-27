---
title: 面ごとの連続上限を満たす出目列を数える
documentation_of: ../../daily/algorithm/FaceRunCappedRollCounts.hpp
---

各面 $j$ に連続して現れてよい最大回数 $R_j$ が与えられる。長さ $N$ の出目列の数と、最後の面別の内訳を求める。

## API

`eez::daily::face_run_capped_roll_counts(n,cap)`

total と ending[j] を $10^9+7$ で割った非負剰余として返す。 上限 0 の面は使えない。長さ 0 の列は 1 通りで最後の面はない。負の長さ・上限は invalid_argument。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NS+N+S)$ 時間・空間（$S$ は面数、どちらも正なら $O(NS)$）。

## 使用例

~~~cpp
#include "daily/algorithm/FaceRunCappedRollCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=face_run_capped_roll_counts(3,{1,1}); assert(q.total==2 && q.ending[0]==1);
}
~~~

## 成立する理由

最後に面 $j$ を付けるとき、不正になるのは直前の末尾に既にその面が $R_j$ 回並ぶ場合。そこから末尾を除いた列は空または別の面で終わる。この数だけを、長さ $N-1$ の全候補から引く。

**関連問題：** [LC1223](https://leetcode.com/problems/dice-roll-simulation/)
