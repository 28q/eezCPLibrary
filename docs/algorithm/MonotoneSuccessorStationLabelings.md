---
title: 後継駅で値を下げない全駅への段階割当数
documentation_of: ../../daily/algorithm/MonotoneSuccessorStationLabelings.hpp
---

## 問題

各駅の後継駅と段階数 M がある。各駅の段階が後継駅の段階以下となるよう 1 から M を割り振る方法の個数を求める。

## API

`MonotoneSuccessorStationLabelings::count(next, levels, mod)`。各駅の後継は 0 始まり、自己参照可。各ラベルは 1 以上 `levels` 以下。正の32 bit法。空グラフには空の割当一通り。

## 計算量

$N$ 駅、$M$ 段階で時間・空間 $O(NM)$（0 段階は $O(N)$ 時間）。

## なぜ正しいか

一周すると不等号が元に戻るので、同じ閉路内の値は等しい。木の節点では、上限 $j$ のときに子に許される割当数を累積和で集計し、独立した子の分を積にする。最後に閉路全駅に同じ値 $j$ を置いて掛け合わせ、$j$ で足す。弱成分同士は独立。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneSuccessorStationLabelings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(MonotoneSuccessorStationLabelings::count(std::vector<int>{1,0,0},3)==6);
}
~~~
{% endraw %}
