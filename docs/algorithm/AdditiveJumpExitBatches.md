---
title: 問い合わせごとに全跳躍幅へ定数を足し列外に出るまでを求める
documentation_of: ../../daily/algorithm/AdditiveJumpExitBatches.hpp
---

正の歩幅を持つ列で、問い合わせごとに開始点と非負の補正 $k$ を受け取る。位置 $i$ から $i+A_i+k$ へ繰り返し飛び、列外へ出るまでの回数を求める。

## API

`eez::daily::additive_jump_exit_batches(a,queries)`

各問い合わせの回数と最後に踏む列内の位置。 開始点は0始まり。問い合わせ以外では列を変更しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\sqrt N)$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveJumpExitBatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=additive_jump_exit_batches({1,2,1,1},{ {0,0},{0,2} }); assert(q[0].count==3 && q[1].last==3);
}
~~~

## 成立する理由

補正が平方根以上なら回数そのものが平方根以下。同じ小補正をまとめ、右から全位置の遷移結果を一度だけ計算する。同じ作業領域を補正ごとに再利用する。

**関連問題：** [CF797E](https://codeforces.com/contest/797/problem/E)
