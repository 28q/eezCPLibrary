---
title: 距離に出発点または到着点の値を掛けた前進得点を最大化する
documentation_of: ../../daily/algorithm/ForwardJumpEndpointScores.hpp
---

列の先頭から末尾まで添字を狭義増加に選び、各ジャンプの距離に出発点の値を掛ける。最大合計と、そのジャンプ列を求める。到着点基準も選べる。

## API

`eez::daily::forward_jump_endpoint_scores(a,charge_landing=false)`

score と0始まりの positions を返す。空列は得点0・空経路。 符号付き int の値を許す。フラグは全ジャンプで共通。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、経路を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ForwardJumpEndpointScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(forward_jump_endpoint_scores({1,3,1,5}).score==7);
}
~~~

## 成立する理由

各単位区間の出発価値はこれまでの最大値以下。最大値が更新される全地点を訪れると上界を同時達成する。到着点課金は配列を逆から読めば同じ。

**関連問題：** [LC3282](https://leetcode.com/problems/reach-end-of-array-with-max-score/)
