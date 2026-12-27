---
title: 所要時間と締切が異なる仕事から期限内報酬を最大化する
documentation_of: ../../daily/algorithm/SingleMachineDeadlineReward.hpp
---

各仕事の所要時間、締切、完了報酬が与えられる。一台で同時に一件まで、時刻 0 から中断なしで処理するとき、締切内で終わる仕事の報酬の和を最大化する。

## API

`eez::daily::single_machine_deadline_reward(jobs)`

最大報酬と最も早い完了時刻、そのときの仕事番号順（0 始まり）を返す。 各仕事は {duration,deadline,reward}、所要時間は正、締切は非負。報酬の小さい仕事は選ばなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NH)$ 時間、$O(NH+N)$ 空間。$H$ は実行可能な正報酬の仕事の最大締切と所要時間総和の小さい方。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMachineDeadlineReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=single_machine_deadline_reward({ {2,2,3},{1,2,5},{1,3,8} }); assert(q.reward==13 && q.finish==2);
}
~~~

## 成立する理由

選んだ集合は締切の昇順で実行しても間に合う。隣接する締切の逆転を入れ替えても二件のうち遅い締切を超えないためである。この順に、正確な終了時刻ごとの最良報酬を 0–1 DP し、採用した時刻から逆に復元する。

**関連問題：** [典型90 011](https://atcoder.jp/contests/typical90/tasks/typical90_k)
