---
title: 人口差が指定範囲の国境を開き連結成分ごとに均す
documentation_of: ../../daily/algorithm/PopulationBorderAveraging.hpp
---

非負の人口盤と整数 L,R に対し、隣接セルの人口差の絶対値が L 以上 R 以下の国境をすべて開く。できた各連結成分を平均の床に同時更新する。国境が一つも開かなくなるまでの日数と最終盤を求める。

## API

`population_border_averaging(a,l,r)`。$1\le L\le R$。その日の成分を調べるときは前日の値のみを使う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PopulationBorderAveraging.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=population_border_averaging({{50,30},{20,40}},20,50);
    assert(p.days==1&&(p.board==Matrix{{35,35},{35,35}}));
}
~~~
{% endraw %}

## 正当性

同日の開放辺は更新前の値だけで決まる。一日の全成分で和と大きさを先に決めれば同時更新を再現する。Lが正なので非自明な成分には異なる整数があり、非負整数の平方和は平均化と切り捨てで厳密に下がる。したがって有限回で安定する。

## 計算量・制約

セル数 $N$、実際の更新日数 $D$ に対し時間 $O(N+DN)$、領域 $O(N)$。
