---
title: 複数の走者で数直線上の地点をすべて巡る
documentation_of: ../../daily/algorithm/LineSweepAgents.hpp
---

## 問題

数直線上の走者の初期位置と対象地点が与えられる。全走者が速さ1で同時に動き、誰かが各地点を訪れるまでの最小時間を求める。

## API

`line_sweep_agents(agents,targets)` は最小時間・走者ごとの訪問順を表す2つの端点を返す。

座標は int32_t、重複可。走者0人かつ対象ありは nullopt。各 trip は入力走者の0始まり番号と、現在地から順に訪れる2端点。出発点に戻る必要はない。

## 計算量

$A$ は走者数、$B$ は対象数、$W$ は全座標の幅。 時間 $O(A\log A+B\log B+(A+B)\log(W+2))$、補助領域 $O(A+B)$。

## なぜ正しいか

時間を固定して、走者を左から順に使う。残りの最左地点を含む区間を担当するとき、左端を先に踏む場合と右端を先に踏む場合のうち、遠くまで届く方を採用する。交差した担当は重なる境界で入れ替えられるため、後続の走者に残す接尾辞を最小にする貪欲で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineSweepAgents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> runners{0,10}, points{-2,1,9};
    auto s=line_sweep_agents(runners,points);
    assert(s && s->time==4);
}
~~~
{% endraw %}
