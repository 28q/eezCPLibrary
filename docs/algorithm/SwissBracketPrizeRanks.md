---
title: 同じ勝敗履歴どうしが対戦する大会で、入賞が確実・可能な最弱順位を求める
documentation_of: ../../daily/algorithm/SwissBracketPrizeRanks.hpp
---

強さに全順序がある $2^R$ チームが同じ勝敗履歴の相手と対戦し、強い方が必ず勝つ。対戦表の初期順序は自由。勝敗列を勝ち優先の辞書順に並べ上位 $P$ チームが入賞する。 任意初期順で必ず入賞する最弱チームと、ある初期順なら入賞できる最弱チームの強さ順位（最強を0）を返す。

## API

`swiss_bracket_prize_ranks(rounds,prizes)`。0〜62ラウンド、賞品1以上チーム数以下。

~~~cpp
#include "daily/algorithm/SwissBracketPrizeRanks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto [a,b]=swiss_bracket_prize_ranks(3,5); assert(a==2 && b==6);
}
~~~

## 正当性と計算量

同じ履歴の集団で自分より強いチームが $s>0$ 個あれば、最悪の結果はまず負ける場合。相手一人を除いた残りの強者を強者どうしで組ませると、自分と同じ負け側にまだ $\lfloor(s-1)/2\rfloor$ 強者を残せる。これは最大で、その後の対戦順も対応する組の配置で実現できる。最良順位は強弱・勝敗を反転した最悪順位の対称。各順位は強さ順に単調なので二分探索する。

時間 $O(R^2)$、空間 $O(1)$。
