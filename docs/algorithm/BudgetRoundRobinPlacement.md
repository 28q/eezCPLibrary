---
title: 相手間の勝敗は番号順で決まる総当たり戦で、練習予算内の最高順位を求める
documentation_of: ../../daily/algorithm/BudgetRoundRobinPlacement.hpp
---

番号が大きい相手は小さい相手に必ず勝つ。自分は相手ごとの費用を払えばその試合に勝ち、払わなければ負ける。順位は勝数が自分より多い人数+1。 予算で達成できる最良順位と、勝つ相手の添字を返す。

## API

`budget_round_robin_placement(costs,budget)`。番号は0始まり、各費用は非負32ビット、相手100万以下。

~~~cpp
#include "daily/algorithm/BudgetRoundRobinPlacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{4,3,1};auto z=budget_round_robin_placement(a,4);assert(z.rank==1 && z.victories.size()==2);
}
~~~

## 正当性と計算量

最安順に勝てる最大試合数 $w$ を求める。自分に勝っても負けても、番号 $i>w$ の相手は上位、$i<w$ は上位にならない。境界の番号 $w$ も同勝数に下げるにはその相手を $w$ 人に含める必要があり、最大費用の一人との入替で判定できる。勝数を減らしてもこれより上の順位にはならない。

時間 $O(N\log N)$、空間 $O(N)$。
