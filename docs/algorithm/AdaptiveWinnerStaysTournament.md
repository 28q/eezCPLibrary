---
title: 勝者居残りの試合で次の挑戦者を適応的に選び、指定選手の優勝確率を最大化する
documentation_of: ../../daily/algorithm/AdaptiveWinnerStaysTournament.hpp
---

選手間の対戦勝率が既知。初戦の二人を選び、以降は結果を見て未出場者を一人ずつ勝者に対戦させる。 全員が出場した時点で指定選手が優勝する確率の最大を返す。

## API

`adaptive_winner_stays_tournament(win,target)`。1〜18人、両方向の勝率和は誤差 $10^{-9}$ 以内で1。

~~~cpp
#include "daily/algorithm/AdaptiveWinnerStaysTournament.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<double>>p{ {0,0.75},{0.25,0} };assert(adaptive_winner_stays_tournament(p,1)==0.25);
}
~~~

## 正当性と計算量

未出場集合と現勝者を状態とする。指名した選手との勝敗で残集合は確実に一人減るので、二つの次状態の期待値を比べ最も高い相手を選べばよい。初戦の片方を仮の勝者に選べば先発設定も含む。

時間 $O(N^2 2^N)$、空間 $O(N2^N)$。doubleで計算する。
