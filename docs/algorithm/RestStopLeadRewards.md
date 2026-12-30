---
title: 一次元位置ごとの累積時間予算付き線形利得配分最大化
documentation_of: ../../daily/algorithm/RestStopLeadRewards.hpp
---

## 問題

数直線を先行する人は1単位進むごとに一定の時間差を稼ぎ、休憩所でその時間を消費して単位時間あたりの報酬を得る。後続者より遅れない休憩列で最大報酬を求める。

## API

`rest_stop_lead_rewards(stops,lead_per_unit)` は `{reward, rests}`。原点からの位置と単価はいずれも非負32ビット、位置は狭義増加。`rests` の各組は `(休憩所ID, 時間)`。64ビットの最大報酬を超える場合は `overflow_error`。

## 計算量

$N$ 箇所について $O(N)$ 時間、$O(N)$ 領域。

## なぜ正しいか

その先により高単価の休憩所がある地点で時間を使うより、後まで持ち越した方が良い。右から見た最大単価の更新点だけを採用し、時刻順に、前の採用地点からのリードをそこで全て使えば各区間の時間を可能な最高単価に割り当てられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RestStopLeadRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>> s{{2,3},{4,5},{5,1}};
    auto p=rest_stop_lead_rewards(s,2);assert(p.reward==42);
}
~~~
{% endraw %}
