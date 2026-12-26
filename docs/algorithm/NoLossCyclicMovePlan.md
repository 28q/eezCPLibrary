---
title: 勝つかあいこを保ち同じ手を連続させず勝数を最大化する
documentation_of: ../../daily/algorithm/NoLossCyclicMovePlan.hpp
---

相手の三すくみの手が順に与えられる。全ての対戦で負けず、かつ自分は同じ手を続けて出さずに、勝てる回数を最大化する。

## API

`eez::daily::no_loss_cyclic_move_plan(opponent)`

最大勝数と、自分が出す手の整数列。 各手は 0,1,2。相手 $x$ に対して $(x+1)\bmod3$ が勝ち、同じ手があいこ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoLossCyclicMovePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=no_loss_cyclic_move_plan({0,0,0}); assert(p.wins==2 && p.moves==std::vector<int>({1,0,1}));
}
~~~

## 成立する理由

各日で使えるのは、あいこの手か勝ち手のちょうど二つだけ。直前の手と違うものについて一勝分と残り日程の最適値を比較する。常に少なくとも一方が選べる。

**関連問題：** [ABC365D](https://atcoder.jp/contests/abc365/tasks/abc365_d)
