---
title: 許可数ずつ交互に減算する得点ゲームの先手最大取得数
documentation_of: ../../daily/algorithm/ScoredTakeAwayGame.hpp
---

一山から指定集合のいずれかの個数を取り、取った石を得点にする。二人が互いに自分の得点を最大化するとき、各山サイズの先手得点と最適な初手を求める。

## API

`eez::daily::scored_take_away_game(n,moves)`

0 から指定山サイズまでの得点と初手をまとめて返す。 取り方に 1 が必要。全て正。これにより必ず空で終わり総得点は初期石数。山 0 の初手は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 種の手に対し $O(M\log M+NM+N)$ 時間、$O(M+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ScoredTakeAwayGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=scored_take_away_game(5,{1,3}); assert(q.points[5]==4 && q.first[5]==3);
}
~~~

## 成立する理由

$j$ 個から $d$ 個取ると、残りの先手役は相手に変わる。相手が残りの状態で得られる最適値を $j$ から引くと自分の最終得点になる。

**関連問題：** [ABC270D](https://atcoder.jp/contests/abc270/tasks/abc270_d)
