---
title: ラベル K の個数上限と隣接ラベル制約付き木彩色数
documentation_of: ../../daily/algorithm/LimitedSpecialStationTypeCount.hpp
---

## 問題

木の各駅に 1 から M の種別を付ける。種別 K の駅は高々 X 個で、その隣の種別は全て K 未満であるときの全割当数を求める。

## API

`limited_special_station_type_count(parent,m,k,x,mod)`。種別は $1,\dots,m$、特別種別 $1\le k\le m$、利用上限 $x\ge0$、法は正の 32 bit。

## 計算量

$H=\min(X,N)$ として時間 $O(N(H+1)^2)$、空間 $O(N(H+1))$。

## なぜ正しいか

駅の種別を「$k$ 未満・$k$・$k$ 超過」の三群に集約し、部分木の特別駅数ごとに数える。親子に特別駅があれば、相手は必ず未満群。各子の許される組を畳み込み、特別駅数が上限を超える項を捨てる。根の三群・全許容個数の和が答え。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LimitedSpecialStationTypeCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(limited_special_station_type_count({-1,0},3,2,2,100)==6);
}
~~~
{% endraw %}
