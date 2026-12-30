---
title: 閉歩道の頂点利得和から歩数二乗費用を引いた最大値
documentation_of: ../../daily/algorithm/QuadraticDayReturnEarnings.hpp
---

## 問題

有向道路を一日ごとに進み訪問都市で収入を得る。始点に戻る日数Tに対する二乗費用を引いた最大利益と最短の最適日数。

## API

`quadratic_day_return(reward,arcs,start,c,day_limit)`。都市への再訪でも同じ報酬、出発時は報酬なし。初期状態で終了可能。$c>0$。必要日数の理論上限が `day_limit`（既定 1,000,000）を超えれば `length_error`。

## 計算量

$T=\lfloor\max_v R_v/c\rfloor$ として時間 $O((T+1)(N+M))$、空間 $O(N)$。

## なぜ正しいか

$t$ 日後の収益は最大でも $t\max R_v$。$ct^2$ がこれを越えた日以降は 0 日の答えに勝てない。上限まで各都市にちょうど $t$ 日で着く最大の累積収益を更新して始点へ帰った候補だけを比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/QuadraticDayReturnEarnings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> r{3,9};std::vector<std::pair<int,int>>e{{0,1},{1,0}};
    assert(quadratic_day_return(r,e,0,1).first==8);
}
~~~
{% endraw %}
