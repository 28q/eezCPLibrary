---
title: 各施策を一回まで選び、複数の能力が全て目標に届く費用を最小化する
documentation_of: ../../daily/algorithm/CappedUpgradeStaffing.hpp
---

各施策には費用と非負の能力増分がある。各能力の初期値は0。全能力について指定された下限を同時に満たす。 必要な最小費用を求める（不可能なら解なし）。

## API

`capped_upgrade_staffing(targets,plans,state_limit=2000000)`。次元は1..5、それぞれの下限は0..1000。施策は `UpgradePlan{cost,gain}`。状態数 $\prod(1+t_i)$ が上限を超えれば例外。

~~~cpp
#include "daily/algorithm/CappedUpgradeStaffing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> t{2,3}; std::vector<UpgradePlan> p{ {4,{2,1}},{3,{0,2}},{9,{2,3}} }; assert(capped_upgrade_staffing(t,p)==7);
}
~~~

## 正当性と計算量

能力は目標以上の区別をなくし、目標で切り詰めたベクトルを状態にする。各施策を使わない・使う場合の小さい方へ緩和する。混合基数表現で状態番号は増える方向にしか動かず、降順更新で同一施策を再利用しない。

施策数 $N$、次元 $D$、状態数 $S$ に対して時間 $O(NDS)$、空間 $O(S+D)$。
